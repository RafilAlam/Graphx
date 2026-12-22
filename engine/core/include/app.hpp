#pragma once

#include <core/include/window.hpp>
#include <core/include/input.hpp>
#include <core/include/debug.hpp>
#include <graphics/include/project/project.hpp>
#include <graphics/include/project/entity.hpp>
#include <graphics/include/rendering/assetmanager.hpp>
#include <graphics/include/rendering/renderer.hpp>
#include <graphics/include/rendering/shader.hpp>
#include <graphics/include/rendering/mesh.hpp>
#include <filesystem>
#include <functional>
#include <vector>
#include <memory>
#include <chrono>

class App;

class Layer {
public:
    virtual ~Layer() = default;
    virtual void OnAttach() = 0;
    virtual void OnDetach() = 0;
    virtual void OnUpdate() = 0;
};

struct CameraInputState {
    inline static bool moveforward{false};
    inline static bool moveleft{false};
    inline static bool moveright{false};
    inline static bool movebackward{false};
};

using EventCallback = std::function<void()>;

class EventScheduler {
    std::vector<EventCallback> onrender;
    std::vector<EventCallback> onphysics;
public:
    void OnRender(EventCallback);
    void OnPhysics(EventCallback);
    void Step(App& app);
};

struct AppConfig {
    int WindowWidth = 100;
    int WindowHeight = 100;
    std::string WindowTitle = "GraphX";
};

class App {
    Window m_window;
    Renderer m_renderer;
    AssetManager m_assetmanager;
    EventScheduler m_scheduler;
    Project m_project;
    std::chrono::steady_clock::time_point m_startTime;
public:
    App() = delete;
    App(AppConfig config, std::string projectname);
    App(AppConfig config);
    void Shutdown();
    void Run();
    int GetInput(int keycode);
    Project& LoadProject(std::string filepath);
    Project& GetProject();
    Renderer& GetRenderer();
    AssetManager& GetAssetManager();
    EventScheduler& GetEventScheduler();
    Window& GetWindow();
    float GetTime();
    float lastFrame{0.0f};
    float currentFrame{0.0f};
    float dt{0.0f};
    bool shouldclose{false};
};