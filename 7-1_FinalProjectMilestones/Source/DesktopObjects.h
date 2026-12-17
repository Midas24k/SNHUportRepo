#pragma once
#include "SceneManager.h"
#include <cmath>

// Reusable solid-color primitive rendering for the desktop accessories.
class DesktopObjects
{
    enum class Shape { Box, Cylinder, Cone, Sphere, Torus, Pot };
    static void Draw(SceneManager& s, Shape shape, glm::vec3 size,
                     glm::vec3 position, glm::vec3 color, const char* material,
                     float rx = 0, float ry = 0, float rz = 0)
    {
        s.SetTransformations(size, rx, ry, rz, position);
        s.SetShaderColor(color.r, color.g, color.b, 1.0f);
        s.SetShaderMaterial(material);
        s.SetTextureUVScale(1, 1);
        switch (shape) {
        case Shape::Box: s.m_basicMeshes->DrawBoxMesh(); break;
        case Shape::Cylinder: s.m_basicMeshes->DrawCylinderMesh(); break;
        case Shape::Cone: s.m_basicMeshes->DrawConeMesh(); break;
        case Shape::Sphere: s.m_basicMeshes->DrawSphereMesh(); break;
        case Shape::Torus: s.m_basicMeshes->DrawTorusMesh(); break;
        case Shape::Pot: s.m_basicMeshes->DrawTaperedCylinderMesh(); break;
        }
    }
public:
    static void RenderBooks(SceneManager& s)
    {
        const glm::vec3 covers[] = {{0.65f,0.48f,0.28f},{0.55f,0.09f,0.06f},{0.06f,0.20f,0.40f}};
        for (int i = 0; i < 3; ++i) {
            const float y = 0.36f * i;
            const float x = -0.55f + 0.08f * i;
            const float w = 2.6f - 0.12f * i;
            const float z = 1.35f;
            Draw(s, Shape::Box, {w,0.06f,1.65f}, {x,y+0.03f,z}, covers[i], "paper");
            Draw(s, Shape::Box, {w-0.12f,0.24f,1.52f}, {x,y+0.18f,z}, {0.88f,0.80f,0.64f}, "paper");
            Draw(s, Shape::Box, {w,0.06f,1.65f}, {x,y+0.33f,z}, covers[i], "paper");
            Draw(s, Shape::Box, {0.09f,0.30f,1.65f}, {x-w/2+0.045f,y+0.18f,z}, covers[i], "paper");
        }
    }
    static void RenderMug(SceneManager& s)
    {
        const glm::vec3 ceramic(0.93f,0.90f,0.83f);
        Draw(s, Shape::Cylinder, {0.62f,1.15f,0.62f}, {1.65f,0,2.0f}, ceramic, "ceramic");
        Draw(s, Shape::Cylinder, {0.52f,0.025f,0.52f}, {1.65f,1.15f,2.0f}, {0.28f,0.13f,0.055f}, "paper");
        Draw(s, Shape::Torus, {0.62f,0.62f,0.16f}, {1.65f,1.17f,2.0f}, ceramic, "ceramic", 90);
        Draw(s, Shape::Torus, {0.45f,0.48f,0.19f}, {2.30f,0.60f,2.0f}, ceramic, "ceramic");
    }
    static void RenderPlant(SceneManager& s)
    {
        Draw(s, Shape::Pot, {0.85f,1.25f,0.85f}, {3.25f,0,-1.5f}, {0.45f,0.40f,0.34f}, "ceramic");
        Draw(s, Shape::Cylinder, {0.39f,0.025f,0.39f}, {3.25f,1.23f,-1.5f}, {0.16f,0.09f,0.04f}, "paper");
        // Stagger foliage in height and azimuth for a natural silhouette.
        for (int i=0; i<9; ++i) {
            const float a = i * 2.399963f;
            const float x = std::cos(a), z = std::sin(a);
            const float h = 0.65f + 0.24f*(i%4);
            Draw(s, Shape::Cylinder, {0.035f,h,0.035f}, {3.25f,1.29f,-1.5f}, {0.18f,0.35f,0.09f}, "leaf", 20*z,0,-20*x);
            Draw(s, Shape::Sphere, {0.28f,0.53f,0.15f}, {3.25f+0.32f*h*x,1.25f+0.90f*h,-1.5f+0.32f*h*z}, {0.16f+0.035f*(i%3),0.40f+0.04f*(i%3),0.10f}, "leaf", 35*z, i*137.5f,-48*x);
        }
    }
};
