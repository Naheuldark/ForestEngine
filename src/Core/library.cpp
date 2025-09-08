#include "ForestEngine/Core/library.h"

#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <imgui.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <box2d/box2d.h>
#include <entt/entt.hpp>
#include <ImGuizmo.h>
#include <yaml-cpp/yaml.h>


void hello() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glfwCreateWindow(120, 120, "Hello World", nullptr, nullptr);
    glm::mat4 m;
    ImVec2 col;
    stbi__cleanup_jpeg(nullptr);
    b2TreeNode *root = nullptr;
    entt::registry *registry = nullptr;
    ImGuizmo::COLOR color;
    std::cout << "Hello, World!" << std::endl;
}
