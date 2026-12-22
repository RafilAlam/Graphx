#include <core/include/app.hpp>
#include <graphics/include/rendering/debugdrawbuffer.hpp>

PhysicsLayer::PhysicsLayer(App& app): app(app) {}

void PhysicsLayer::OnAttach() {
    app.lastFrame = app.GetTime();
    app.currentFrame;
}
void PhysicsLayer::OnDetach() {}

// Simulates Physics & Updates Positions
void PhysicsLayer::OnUpdate() {
    app.currentFrame = app.GetTime();
    app.lastFrame = app.currentFrame;
    for (auto& scene : app.GetProject().scenes) {
        scene.world.Simulate(scene.physicstimestep);
        for (size_t i=0; i<scene.world.rigidbodies.dense.size(); ++i) {
            RigidBody2D& rigidbody = scene.world.rigidbodies.dense[i];
            Collider2D& collider = scene.world.colliders.dense[i];
            Transform& transform = scene.transforms[rigidbody.handle.id];
            transform.position = glm::vec3{rigidbody.position, transform.position.z};
            transform.SetRotation(glm::vec3(0.0f, 0.0f, 1.0f), rigidbody.rotation);
            collider.UpdateTransform(rigidbody.position, rigidbody.rotation);
        }
    }
}

RenderingLayer::RenderingLayer(App& app): app(app) {}
void RenderingLayer::OnAttach() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
}
void RenderingLayer::OnDetach() {}
void RenderingLayer::OnUpdate() {
    glClear(GL_COLOR_BUFFER_BIT);
    if (app.GetProject().GetActiveScene().rendering) {
        Renderer& renderer = app.GetRenderer();
        Scene& activescene = app.GetProject().GetActiveScene();

        float movefactor = 0.01f;
        activescene.transforms[activescene.activecamera].position.y += CameraInputState::moveforward * movefactor;
        activescene.transforms[activescene.activecamera].position.y += CameraInputState::movebackward * -movefactor;
        activescene.transforms[activescene.activecamera].position.x += CameraInputState::moveright * movefactor;
        activescene.transforms[activescene.activecamera].position.x += CameraInputState::moveleft * -movefactor;

        activescene.cameras[activescene.activecamera].lookat.y += CameraInputState::moveforward * movefactor;
        activescene.cameras[activescene.activecamera].lookat.y += CameraInputState::movebackward * -movefactor;
        activescene.cameras[activescene.activecamera].lookat.x += CameraInputState::moveright * movefactor;
        activescene.cameras[activescene.activecamera].lookat.x += CameraInputState::moveleft * -movefactor;

        renderer.Draw(app.GetProject().GetActiveScene(), app.GetAssetManager());
        renderer.DrawDebug();
        app.GetWindow().SwapBuffers();
    }
    
    glfwPollEvents();
    app.shouldclose = app.GetWindow().ShouldClose();
}

LayerStack::LayerStack(size_t numLayers) {
    m_layers.reserve(numLayers);
}

void LayerStack::Clear() {
    for (auto& layer : m_layers)
        layer->OnDetach();
}

void LayerStack::Update() {
    for (auto& layer : m_layers)
        layer->OnUpdate();
}

App::App(AppConfig config, std::string projectname)
 : m_window(Window(config.WindowWidth, config.WindowHeight, config.WindowTitle)),
   m_startTime(std::chrono::steady_clock::now()),
   m_project(&m_assetmanager, projectname),
   m_layerstack(1)
{
    Input::RegisterWindow(m_window.GetHandle());
    DebugDrawBuffer::init();
    m_layerstack.PushLayer<PhysicsLayer>(*this);
    m_layerstack.PushLayer<RenderingLayer>(*this);
}

App::App(AppConfig config)
 : m_window(Window(config.WindowWidth, config.WindowHeight, config.WindowTitle)),
   m_startTime(std::chrono::steady_clock::now()),
   m_project(&m_assetmanager),
   m_layerstack(1)
{
    Input::RegisterWindow(m_window.GetHandle());
    DebugDrawBuffer::init();
    m_layerstack.PushLayer<PhysicsLayer>(*this);
    m_layerstack.PushLayer<RenderingLayer>(*this);
}

void App::Shutdown() {
    Debug::Print("App", "Closing...");
    m_layerstack.Clear();
    Debug::Print("App", "Closed.");
}

void App::Run() {
    Debug::Print("App", "Running!");
    while(!shouldclose)
        m_layerstack.Update();
    Shutdown();
}

int App::GetInput(int keycode) {
    return glfwGetKey(m_window.GetHandle(), keycode);
}

Project& App::LoadProject(std::string projectname) {
    m_project = Project{&m_assetmanager, projectname};
    return m_project;
}

Project& App::GetProject() {
    return m_project;
}

Renderer& App::GetRenderer() {
    return m_renderer;
}

AssetManager& App::GetAssetManager() {
    return m_assetmanager;
}

Window& App::GetWindow() {
    return m_window;
}

float App::GetTime() {
    using namespace std::chrono;
    return duration<float>(steady_clock::now() - m_startTime).count();
}