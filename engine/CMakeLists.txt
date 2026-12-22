add_library(Graphx STATIC
 core/src/app.cpp core/src/window.cpp core/src/input.cpp core/src/debug.cpp core/src/utils.cpp graphics/src/stb_image.cpp
 graphics/src/project/project.cpp graphics/src/project/entity.cpp
 graphics/src/rendering/renderer.cpp graphics/src/rendering/debugdrawbuffer.cpp graphics/src/rendering/uniformbuffer.cpp graphics/src/rendering/assetmanager.cpp graphics/src/rendering/material.cpp graphics/src/rendering/texture.cpp graphics/src/rendering/shader.cpp graphics/src/rendering/mesh.cpp
 physics/src/world.cpp physics/src/components2D.cpp
)
target_include_directories(Graphx PUBLIC .)
target_link_libraries(Graphx PUBLIC OpenGL::GL stb_image glfw glad glm::glm assimp uuid_v4::uuid_v4 yyjson imgui)