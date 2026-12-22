#pragma once

#include <core/include/common.hpp>
#include <graphics/include/rendering/shader.hpp>
#include <graphics/include/rendering/texture.hpp>
#include <glm/glm.hpp>

class Material  {
public:
    Material(AssetHandle shaderhandle, AssetHandle texturehandle);
    glm::vec4 basecolor = {1.0f, 1.0f, 1.0f, 1.0f};
    AssetHandle texturehandle;
    AssetHandle shaderhandle;
private:
};