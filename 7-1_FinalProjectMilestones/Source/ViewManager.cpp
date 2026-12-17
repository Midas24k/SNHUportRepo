
///////////////////////////////////////////////////////////////////////////////
// ViewManager.cpp
// ===============
// Manages camera navigation, viewport configuration, projection modes,
// and user-facing navigation instructions.
//
// ORIGINAL AUTHOR: Brian Battersby - SNHU Instructor / Computer Science
// Created for CS-330-Computational Graphics and Visualization, Nov. 1st, 2023
//
// UPDATED BY: Roderick Hughey
// CS 330 - Milestone Four
///////////////////////////////////////////////////////////////////////////////

#include "ViewManager.h"

// GLM mathematics
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Standard libraries
#include <algorithm>
#include <iostream>
#include <iomanip>

namespace
{
    // Window configuration
    constexpr int WINDOW_WIDTH = 1000;
    constexpr int WINDOW_HEIGHT = 800;

    const char* const g_ViewName = "view";
    const char* const g_ProjectionName = "projection";

    // Camera configuration
    constexpr float CAMERA_SPEED_MIN = 1.0f;
    constexpr float CAMERA_SPEED_MAX = 40.0f;
    constexpr float CAMERA_SPEED_STEP = 1.5f;
    constexpr float CAMERA_DEFAULT_SPEED = 8.0f;
    constexpr float CAMERA_DEFAULT_ZOOM = 48.0f;

    // Projection configuration
    constexpr float ORTHO_HALF_HEIGHT = 5.8f;
    constexpr float NEAR_CLIP = 0.1f;
    constexpr float FAR_CLIP = 100.0f;

    const glm::vec3 CAMERA_START_POSITION(0.0f, 4.4f, 11.5f);
    const glm::vec3 CAMERA_START_FRONT(0.0f, -0.36f, -2.0f);
    const glm::vec3 WORLD_UP(0.0f, 1.0f, 0.0f);

    // Camera instance
    Camera* g_pCamera = nullptr;

    // Mouse state
    float gLastX = WINDOW_WIDTH / 2.0f;
    float gLastY = WINDOW_HEIGHT / 2.0f;
    bool gFirstMouse = true;

    // Frame timing
    float gDeltaTime = 0.0f;
    float gLastFrame = 0.0f;

    // Projection and keyboard state
    bool bOrthographicProjection = false;
    bool gPerspectiveKeyHeld = false;
    bool gOrthographicKeyHeld = false;
    bool gHelpKeyHeld = false;

    /***********************************************************
     * PrintNavigationInstructions()
     *
     * Displays available controls and current camera settings.
     ***********************************************************/
    void PrintNavigationInstructions()
    {
        std::cout
            << "\n============================================\n"
            << " CS 330 | FINAL PROJECT\n"
            << " Desktop Still Life\n"
            << "============================================\n"
            << "\n CAMERA NAVIGATION\n"
            << "--------------------------------------------\n"
            << " W       Move forward\n"
            << " S       Move backward\n"
            << " A       Move left\n"
            << " D       Move right\n"
            << " Q       Move downward\n"
            << " E       Move upward\n"
            << " Mouse   Rotate camera\n"
            << " Scroll  Adjust movement speed\n"
            << " P       Perspective projection\n"
            << " O       Orthographic projection\n"
            << " H       Display navigation help\n"
            << " ESC     Exit application\n"
            << "--------------------------------------------\n"
            << " Both projections preserve camera orientation.\n"
            << " Navigation is available in both projections.\n"
            << "--------------------------------------------\n";

        if (g_pCamera != nullptr)
        {
            std::cout
                << " Current speed: "
                << g_pCamera->MovementSpeed
                << "\n";
        }

        std::cout
            << " Projection: "
            << (bOrthographicProjection
                ? "Orthographic" : "Perspective")
            << "\n============================================\n"
            << std::endl;
    }

    /***********************************************************
     * SetProjectionMode()
     *
     * Changes projection mode and logs actual state changes.
     * Repeated key presses do not flood the console.
     ***********************************************************/
    void SetProjectionMode(bool orthographic)
    {
        if (bOrthographicProjection == orthographic)
        {
            return;
        }

        bOrthographicProjection = orthographic;

        std::cout
            << "[CAMERA] "
            << (orthographic ? "Orthographic" : "Perspective")
            << " projection enabled."
            << std::endl;
    }

    /***********************************************************
     * ProcessProjectionControls()
     *
     * Handles projection selection and on-demand help using
     * edge-triggered input.
     ***********************************************************/
    void ProcessProjectionControls(GLFWwindow* window)
    {
        const bool pPressed =
            glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS;

        const bool oPressed =
            glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS;

        const bool hPressed =
            glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS;

        if (pPressed && !gPerspectiveKeyHeld)
        {
            SetProjectionMode(false);
        }
        else if (oPressed && !gOrthographicKeyHeld)
        {
            SetProjectionMode(true);
        }

        if (hPressed && !gHelpKeyHeld)
        {
            PrintNavigationInstructions();
        }

        gPerspectiveKeyHeld = pPressed;
        gOrthographicKeyHeld = oPressed;
        gHelpKeyHeld = hPressed;
    }
}

/***********************************************************
 * ViewManager()
 *
 * Initializes the camera and its default configuration.
 ***********************************************************/
ViewManager::ViewManager(ShaderManager* pShaderManager)
{
    m_pShaderManager = pShaderManager;
    m_pWindow = nullptr;

    g_pCamera = new Camera();

    g_pCamera->Position = CAMERA_START_POSITION;
    g_pCamera->Front = CAMERA_START_FRONT;
    g_pCamera->Up = WORLD_UP;
    g_pCamera->Zoom = CAMERA_DEFAULT_ZOOM;
    g_pCamera->MovementSpeed = CAMERA_DEFAULT_SPEED;

    bOrthographicProjection = false;
    gFirstMouse = true;

    gPerspectiveKeyHeld = false;
    gOrthographicKeyHeld = false;
    gHelpKeyHeld = false;
}

/***********************************************************
 * ~ViewManager()
 *
 * Releases allocated camera resources.
 ***********************************************************/
ViewManager::~ViewManager()
{
    m_pShaderManager = nullptr;
    m_pWindow = nullptr;

    delete g_pCamera;
    g_pCamera = nullptr;
}

/***********************************************************
 * CreateDisplayWindow()
 *
 * Creates the OpenGL window, registers input callbacks,
 * and displays navigation instructions.
 ***********************************************************/
GLFWwindow* ViewManager::CreateDisplayWindow(
    const char* windowTitle)
{
    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        windowTitle,
        nullptr,
        nullptr);

    if (window == nullptr)
    {
        std::cerr
            << "[ERROR] Failed to create GLFW window."
            << std::endl;

        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);

    // Capture mouse input for free camera navigation.
    glfwSetInputMode(
        window,
        GLFW_CURSOR,
        GLFW_CURSOR_DISABLED);

    // Register input callbacks.
    glfwSetCursorPosCallback(
        window,
        &ViewManager::Mouse_Position_Callback);

    glfwSetScrollCallback(
        window,
        &ViewManager::Mouse_Scroll_Callback);

    // Enable transparency support.
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_pWindow = window;

    // Initialize frame timing.
    gLastFrame = static_cast<float>(glfwGetTime());

    // Display available controls once at startup.
    PrintNavigationInstructions();

    std::cout
        << "[SUCCESS] Display window initialized.\n"
        << "[CAMERA] Perspective projection enabled."
        << std::endl;

    return window;
}

/***********************************************************
 * Mouse_Position_Callback()
 *
 * Converts mouse movement into camera rotation.
 ***********************************************************/
void ViewManager::Mouse_Position_Callback(
    GLFWwindow* window,
    double xMousePos,
    double yMousePos)
{
    if (g_pCamera == nullptr)
    {
        return;
    }

    const float currentX = static_cast<float>(xMousePos);
    const float currentY = static_cast<float>(yMousePos);

    // Prevent sudden camera movement on the first mouse event.
    if (gFirstMouse)
    {
        gLastX = currentX;
        gLastY = currentY;
        gFirstMouse = false;
    }

    const float xOffset = currentX - gLastX;
    const float yOffset = gLastY - currentY;

    gLastX = currentX;
    gLastY = currentY;

    g_pCamera->ProcessMouseMovement(xOffset, yOffset);
}

/***********************************************************
 * Mouse_Scroll_Callback()
 *
 * Adjusts movement speed within the supported range.
 * Logs only actual speed changes.
 ***********************************************************/
void ViewManager::Mouse_Scroll_Callback(
    GLFWwindow* window,
    double xOffset,
    double yOffset)
{
    if (g_pCamera == nullptr)
    {
        return;
    }

    const float previousSpeed = g_pCamera->MovementSpeed;

    const float requestedSpeed =
        previousSpeed +
        static_cast<float>(yOffset) * CAMERA_SPEED_STEP;

    g_pCamera->MovementSpeed = std::max(
        CAMERA_SPEED_MIN,
        std::min(CAMERA_SPEED_MAX, requestedSpeed));

    if (g_pCamera->MovementSpeed != previousSpeed)
    {
        // Preserve the console's original formatting settings.
        const auto originalFlags = std::cout.flags();
        const auto originalPrecision = std::cout.precision();

        std::cout
            << "[CAMERA] Movement speed: "
            << std::fixed
            << std::setprecision(1)
            << g_pCamera->MovementSpeed
            << " units/sec"
            << std::endl;

        std::cout.flags(originalFlags);
        std::cout.precision(originalPrecision);
    }
}

/***********************************************************
 * ProcessKeyboardEvents()
 *
 * Processes navigation, projection selection, help,
 * and application exit commands.
 ***********************************************************/
void ViewManager::ProcessKeyboardEvents()
{
    if (m_pWindow == nullptr || g_pCamera == nullptr)
    {
        return;
    }

    // Exit the application.
    if (glfwGetKey(m_pWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(m_pWindow, true);
        return;
    }

    ProcessProjectionControls(m_pWindow);


    // Forward and backward navigation.
    if (glfwGetKey(m_pWindow, GLFW_KEY_W) == GLFW_PRESS)
    {
        g_pCamera->ProcessKeyboard(FORWARD, gDeltaTime);
    }

    if (glfwGetKey(m_pWindow, GLFW_KEY_S) == GLFW_PRESS)
    {
        g_pCamera->ProcessKeyboard(BACKWARD, gDeltaTime);
    }

    // Horizontal navigation.
    if (glfwGetKey(m_pWindow, GLFW_KEY_A) == GLFW_PRESS)
    {
        g_pCamera->ProcessKeyboard(LEFT, gDeltaTime);
    }

    if (glfwGetKey(m_pWindow, GLFW_KEY_D) == GLFW_PRESS)
    {
        g_pCamera->ProcessKeyboard(RIGHT, gDeltaTime);
    }

    // Vertical navigation in world space.
    const float verticalDistance =
        g_pCamera->MovementSpeed * gDeltaTime;

    if (glfwGetKey(m_pWindow, GLFW_KEY_Q) == GLFW_PRESS)
    {
        g_pCamera->Position.y -= verticalDistance;
    }

    if (glfwGetKey(m_pWindow, GLFW_KEY_E) == GLFW_PRESS)
    {
        g_pCamera->Position.y += verticalDistance;
    }
}

/***********************************************************
 * PrepareSceneView()
 *
 * Updates frame timing, processes input, and prepares
 * the view and projection matrices for rendering.
 ***********************************************************/
void ViewManager::PrepareSceneView()
{
    if (m_pWindow == nullptr || g_pCamera == nullptr)
    {
        return;
    }

    // Calculate frame-independent camera movement.
    const float currentFrame =
        static_cast<float>(glfwGetTime());

    gDeltaTime = currentFrame - gLastFrame;
    gLastFrame = currentFrame;

    ProcessKeyboardEvents();

    // Only the projection matrix changes when switching modes.
    const glm::mat4 view = g_pCamera->GetViewMatrix();

    // Obtain the current framebuffer dimensions.
    int framebufferWidth = WINDOW_WIDTH;
    int framebufferHeight = WINDOW_HEIGHT;

    glfwGetFramebufferSize(
        m_pWindow,
        &framebufferWidth,
        &framebufferHeight);

    framebufferWidth = std::max(1, framebufferWidth);
    framebufferHeight = std::max(1, framebufferHeight);

    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight);

    const float aspect =
        static_cast<float>(framebufferWidth) /
        static_cast<float>(framebufferHeight);

    glm::mat4 projection(1.0f);

    // Select the appropriate projection matrix.
    if (bOrthographicProjection)
    {
        projection = glm::ortho(
            -ORTHO_HALF_HEIGHT * aspect,
            ORTHO_HALF_HEIGHT * aspect,
            -ORTHO_HALF_HEIGHT,
            ORTHO_HALF_HEIGHT,
            NEAR_CLIP,
            FAR_CLIP);
    }
    else
    {
        projection = glm::perspective(
            glm::radians(g_pCamera->Zoom),
            aspect,
            NEAR_CLIP,
            FAR_CLIP);
    }

    // Transfer camera matrices and position to the shader.
    if (m_pShaderManager != nullptr)
    {
        m_pShaderManager->setMat4Value(
            g_ViewName,
            view);

        m_pShaderManager->setMat4Value(
            g_ProjectionName,
            projection);

        m_pShaderManager->setVec3Value(
            "viewPosition",
            g_pCamera->Position);
    }
}
