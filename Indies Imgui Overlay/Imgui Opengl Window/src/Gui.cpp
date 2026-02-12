#include "includes.h"

bool ShowMenu = true;

void InitGui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(Base::Window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
}

void SetClickThrough(GLFWwindow* window, bool enable)
{
    HWND hwnd = glfwGetWin32Window(window);
    LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);

    if (enable)
    {
        exStyle |= WS_EX_TRANSPARENT | WS_EX_LAYERED;
    }
    else
    {
        exStyle &= ~WS_EX_TRANSPARENT;
    }

    SetWindowLong(hwnd, GWL_EXSTYLE, exStyle);
}

void RenderGui()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();


    if (GetAsyncKeyState(VK_INSERT) & 1)
    {
        ShowMenu = !ShowMenu;

        if (ShowMenu)
        {
            glfwShowWindow(Base::Window);
            SetClickThrough(Base::Window, false);  // allow mouse interaction
        }
        else
        {
            glfwShowWindow(Base::Window); // keep showing but let clicks pass through
            SetClickThrough(Base::Window, true);   // click-through mode
        }
    }


    if (ShowMenu)
    {
        ImGui::Begin("Window");



        ImGui::End();
    }


    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}