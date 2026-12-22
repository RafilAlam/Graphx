#include <core/include/app.hpp>
#include <core/include/input.hpp>
#include <physics/include/components2d.hpp>

App app({
    .WindowWidth = 500,
    .WindowHeight = 500,
    .WindowTitle = "TransformDemo"
}, "project");

auto& scheduler = app.GetEventScheduler();
auto& activescene = app.GetProject().GetActiveScene();
auto& camera = activescene.cameras[activescene.activecamera];
auto& rigidbodies = activescene.world.rigidbodies;

int main() {
    auto handle = Input::Subscribe([](Key key, KeyAction action, KeyModifier mod) {
        RigidBody2D& bodyA = rigidbodies[1];
        if (key == Key::F && action == KeyAction::Press) {
            Debug::Print("TransformDemo", "F Pressed!");
        }
        else if (key == Key::F && action == KeyAction::Release) {
            Debug::Print("TransformDemo", "F Released!");
            bodyA.linearvelocity.x += 1;
        }
        
        if (key == Key::W && action == KeyAction::Press) {
            CameraInputState::moveforward = true;
        }
        if (key == Key::W && action == KeyAction::Release) {
            CameraInputState::moveforward = false;
        }

        if (key == Key::A && action == KeyAction::Press) {
            CameraInputState::moveleft = true;
        }
        if (key == Key::A && action == KeyAction::Release) {
            CameraInputState::moveleft = false;
        }

        if (key == Key::S && action == KeyAction::Press) {
            CameraInputState::movebackward = true;
        }
        if (key == Key::S && action == KeyAction::Release) {
            CameraInputState::movebackward = false;
        }

        if (key == Key::D && action == KeyAction::Press) {
            CameraInputState::moveright = true;
        }
        if (key == Key::D && action == KeyAction::Release) {
            CameraInputState::moveright = false;
        }
    });

    app.Run();
}