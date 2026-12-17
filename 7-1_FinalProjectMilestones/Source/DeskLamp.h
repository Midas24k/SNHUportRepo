#pragma once
#include "SceneManager.h"
#include <cmath>

// Encapsulates the lamp geometry and its component material assignments.
class DeskLamp
{
public:
    static void Render(SceneManager& scene)
    {
        DrawBase(scene);
        DrawLowerCollar(scene);
        DrawStem(scene);
        DrawUpperCollar(scene);
        DrawShadeTrim(scene);
        DrawShade(scene);
        DrawFinial(scene);
        DrawShadeInterior(scene);
        DrawSwitchPlate(scene);
        DrawSwitchKnob(scene);
    }
private:
    // Rotate all shade components around the same mounting point.
    static void SetShadeTransform(SceneManager& scene, const glm::vec3& size,
                                  const glm::vec3& local)
    {
        const float angle = 24.0f;
        const float radians = glm::radians(angle);
        const float c = std::cos(radians), s = std::sin(radians);
        const glm::vec3 pivot(-3.2f, 3.25f, -1.5f);
        const glm::vec3 rotated(c * local.x - s * local.y,
                                s * local.x + c * local.y, local.z);
        scene.SetTransformations(size, 0.0f, 0.0f, angle, pivot + rotated);
    }
    static void DrawBase(SceneManager& scene)
    {
        const glm::vec3 size(1.55f, 0.16f, 1.55f);
        const glm::vec3 position(0.0f, 0.0f, 0.0f);
        scene.SetTransformations(size, 0.0f, 0.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.16f, 0.20f, 0.25f, 1.0f);
        scene.SetShaderMaterial("dark");
        scene.SetShaderTexture("dark");
        scene.SetTextureUVScale(2.0f, 2.0f);
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawLowerCollar(SceneManager& scene)
    {
        const glm::vec3 size(0.43f, 0.18f, 0.43f);
        const glm::vec3 position(0.0f, 0.16f, 0.0f);
        scene.SetTransformations(size, 0.0f, 0.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.72f, 0.56f, 0.31f, 1.0f);
        scene.SetShaderMaterial("brass");
        scene.SetShaderTexture("brass");
        scene.SetTextureUVScale(2.0f, 1.0f);
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawStem(SceneManager& scene)
    {
        const glm::vec3 size(0.23f, 3.10f, 0.23f);
        const glm::vec3 position(0.0f, 0.28f, 0.0f);
        scene.SetTransformations(size, 0.0f, 0.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.30f, 0.35f, 0.39f, 1.0f);
        scene.SetShaderMaterial("dark");
        scene.SetShaderTexture("dark");
        scene.SetTextureUVScale(1.0f, 4.0f);
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawUpperCollar(SceneManager& scene)
    {
        const glm::vec3 size(0.32f, 0.22f, 0.32f);
        const glm::vec3 position(0.0f, 2.95f, 0.0f);
        scene.SetTransformations(size, 0.0f, 0.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.72f, 0.56f, 0.31f, 1.0f);
        scene.SetShaderMaterial("brass");
        scene.SetShaderTexture("brass");
        scene.SetTextureUVScale(2.0f, 1.0f);
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawShadeTrim(SceneManager& scene)
    {
        const glm::vec3 size(1.52f, 0.09f, 1.52f);
        SetShadeTransform(scene, size, {0.0f, 0.0f, 0.0f});
        scene.SetShaderColor(0.72f, 0.59f, 0.40f, 1.0f);
        scene.SetShaderMaterial("brass");
        scene.SetShaderTexture("brass");
        scene.SetTextureUVScale(4.0f, 1.0f);
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawShade(SceneManager& scene)
    {
        const glm::vec3 size(1.48f, 1.45f, 1.48f);
        SetShadeTransform(scene, size, {0.0f, 0.05f, 0.0f});
        scene.SetShaderColor(0.18f, 0.20f, 0.22f, 1.0f);
        scene.SetShaderMaterial("dark");
        scene.SetShaderTexture("dark");
        scene.SetTextureUVScale(6.0f, 3.0f);
        scene.m_basicMeshes->DrawConeMesh();
    }
    static void DrawFinial(SceneManager& scene)
    {
        const glm::vec3 size(0.19f, 0.19f, 0.19f);
        SetShadeTransform(scene, size, {0.0f, 1.50f, 0.0f});
        scene.SetShaderColor(0.76f, 0.58f, 0.30f, 1.0f);
        scene.SetShaderMaterial("brass");
        scene.SetShaderTexture("brass");
        scene.SetTextureUVScale(1.0f, 1.0f);
        scene.m_basicMeshes->DrawSphereMesh();
    }
    // Warm inset disk suggests the illuminated shade opening.
    static void DrawShadeInterior(SceneManager& scene)
    {
        SetShadeTransform(scene, {1.34f, 0.035f, 1.34f}, {0.0f, -0.025f, 0.0f});
        scene.SetShaderColor(1.0f, 0.88f, 0.58f, 1.0f);
        scene.SetShaderMaterial("fabric");
        scene.m_basicMeshes->DrawCylinderMesh();
    }
    static void DrawSwitchPlate(SceneManager& scene)
    {
        const glm::vec3 size(0.38f, 0.28f, 0.12f);
        const glm::vec3 position(0.0f, 1.50f, 0.25f);
        scene.SetTransformations(size, 0.0f, 25.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.72f, 0.56f, 0.31f, 1.0f);
        scene.SetShaderMaterial("brass");
        scene.SetShaderTexture("brass");
        scene.SetTextureUVScale(1.0f, 1.0f);
        scene.m_basicMeshes->DrawBoxMesh();
    }
    static void DrawSwitchKnob(SceneManager& scene)
    {
        const glm::vec3 size(0.11f, 0.11f, 0.11f);
        const glm::vec3 position(0.0f, 1.50f, 0.37f);
        scene.SetTransformations(size, 0.0f, 0.0f, 0.0f, position + glm::vec3(-3.2f, 0.0f, -1.5f));
        scene.SetShaderColor(0.20f, 0.22f, 0.24f, 1.0f);
        scene.SetShaderMaterial("rubber");
        scene.SetShaderTexture("rubber");
        scene.SetTextureUVScale(1.0f, 1.0f);
        scene.m_basicMeshes->DrawSphereMesh();
    }
};
