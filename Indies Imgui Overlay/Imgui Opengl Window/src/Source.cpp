#include "includes.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    std::cout << "[DEBUG] Getting monitor info..." << std::endl;
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    int screenWidth = mode->width;
    int screenHeight = mode->height;

    std::cout << "[DEBUG] Creating window..." << std::endl;
    Base::Window = glfwCreateWindow(screenWidth - 1, screenHeight - 1, "Starlite Recoil", NULL, NULL);
    if (!Base::Window) {
        std::cout << "[ERROR] Failed to create GLFW window!" << std::endl;
        return -1;
    }

    glfwMakeContextCurrent(Base::Window);
    glfwSwapInterval(1); // Enable vsync

    std::cout << "[DEBUG] Loading GLAD..." << std::endl;
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "[ERROR] Failed to load GLAD!" << std::endl;
        return -1;
    }

    std::cout << "[DEBUG] Init ImGui..." << std::endl;
    InitGui();

    while (!glfwWindowShouldClose(Base::Window))
    {
        glfwPollEvents();

        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        RenderGui();

        glfwSwapBuffers(Base::Window);
    }

    std::cout << "[DEBUG] Shutting down..." << std::endl;
    glfwDestroyWindow(Base::Window);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();

    return 0;
}