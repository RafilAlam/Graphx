#include <graphics/include/project/project.hpp>

namespace fs = std::filesystem;

Scene::Scene(AssetManager* assetmanager): assetmanager(assetmanager) {}

Scene::Scene(AssetManager* assetmanager, std::string filepath): assetmanager(assetmanager) {
    yyjson_doc* doc = yyjson_read_file(filepath.c_str(), 0, nullptr, nullptr);
    yyjson_val* root = yyjson_doc_get_root(doc);
    activescene = yyjson_get_bool(yyjson_obj_get(root, "activescene"));

    yyjson_val* entities = yyjson_obj_get(root, "entities");

    size_t numentities = yyjson_arr_size(entities);

    size_t ide, maxe;
    yyjson_val* entity;
    yyjson_arr_foreach(entities, ide, maxe, entity) {
        yyjson_val* components = yyjson_obj_get(entity, "components");

        size_t idc, maxc;
        yyjson_val* component;
        yyjson_arr_foreach(components, idc, maxc, component) {
            std::string_view type = yyjson_get_str(yyjson_obj_get(component, "type"));
            if (type == "transform") {
                yyjson_val* position = yyjson_obj_get(component, "position");
                yyjson_val* rotation = yyjson_obj_get(component, "rotation");
                yyjson_val* half_extents = yyjson_obj_get(component, "half_extents");
                transforms.emplace_back(ide, ide, position, rotation, half_extents);
                Debug::Print("Scene: Entity[" + std::to_string(ide+1) + '/' + std::to_string(maxe) + ']', "Transform Added (" + std::to_string(idc+1) + '/' + std::to_string(maxc) + ')');
            } else if (type == "meshrenderer") {
                AssetHandle meshhandle = assetmanager->GetMesh(yyjson_get_str(yyjson_obj_get(component, "mesh")));
                AssetHandle materialhandle = assetmanager->GetMaterial(yyjson_get_str(yyjson_obj_get(component, "material")));
                meshrenderers.emplace_back(ide, meshhandle, materialhandle);
                Debug::Print("Scene: Entity[" + std::to_string(ide+1) + '/' + std::to_string(maxe) + ']', "MeshRenderer Added (" + std::to_string(idc+1) + '/' + std::to_string(maxc) + ')');
            } else if (type == "camera") {
                yyjson_val* look_at = yyjson_obj_get(component, "lookat");
                glm::vec3 lookat{
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(look_at, "x"))),
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(look_at, "y"))),
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(look_at, "z")))
                };
                float zoom = static_cast<float>(yyjson_get_num(yyjson_obj_get(component, "zoom")));
                cameras.emplace_back(ide, lookat, zoom);
            } else if (type == "rigidbody") {
                float mass = static_cast<float>(yyjson_get_num(yyjson_obj_get(component, "mass")));
                float friction = static_cast<float>(yyjson_get_num(yyjson_obj_get(component, "friction")));
                float restitution = static_cast<float>(yyjson_get_num(yyjson_obj_get(component, "restitution")));
                yyjson_val* half_extents = yyjson_obj_get(component, "half_extents");
                glm::vec2 sizevec{
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(half_extents, "x"))),
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(half_extents, "y")))
                };
                PhysicalProperties properties{mass, sizevec, friction, restitution};
                world.rigidbodies.emplace_back(ide, ide, transforms[ide].position, properties);
                Debug::Print("World: Entity[" + std::to_string(ide+1) + '/' + std::to_string(maxe) + ']', "RigidBody Added (" + std::to_string(idc+1) + '/' + std::to_string(maxc) + ')');
            } else if (type == "collider") {
                Mesh* mesh = assetmanager->GetMesh(assetmanager->GetMesh(yyjson_get_str(yyjson_obj_get(component, "mesh"))));
                yyjson_val* half_extents = yyjson_obj_get(component, "half_extents");
                glm::vec2 sizevec{
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(half_extents, "x"))),
                    static_cast<float>(yyjson_get_num(yyjson_obj_get(half_extents, "y")))
                };
                world.colliders.emplace_back(ide, ide, *mesh, sizevec);
                Debug::Print("World: Entity[" + std::to_string(ide+1) + '/' + std::to_string(maxe) + ']', "Collider Added (" + std::to_string(idc+1) + '/' + std::to_string(maxc) + ')');
            }
        }
    }
}

void Scene::Update(float deltaTime) {}

Project::Project(AssetManager* assetmanager, std::string projectname): assetmanager(assetmanager) {
    LoadProject(projectname);
}

Project::Project(AssetManager* assetmanager): assetmanager(assetmanager) {}

Scene& Project::GetActiveScene() {
    return scenes.at(activescene);
}

void Project::LoadProject(std::string projectname) {
    Debug::Print("Project", "Loading Project: " + projectname);
    fs::path projectpath = fs::current_path() / "projects" / projectname;
    if (fs::exists(projectpath) && fs::is_directory(projectpath)) {
        for (const auto& entry : fs::directory_iterator(projectpath)) {
            if (fs::is_regular_file(entry.path())) {
                AddScene(entry.path().string());
            }
        }
    }
    Debug::Print("Project", "Loaded");
}

void Project::AddScene(std::string filepath) {
    Debug::Print("Project", "Scene added: " + filepath);
    Scene& scene = scenes.emplace_back(assetmanager, filepath);
    if (scene.activescene) {
        activescene = scenes.size() - 1;
        Debug::Print("Project", "Active Scene set to " + filepath);
    }
}

void Project::AddScene(Scene& scene) {
    scenes.emplace_back(std::move(scene));
}