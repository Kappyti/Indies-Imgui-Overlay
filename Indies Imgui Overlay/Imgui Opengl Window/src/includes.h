#pragma once

#define GLFW_EXPOSE_NATIVE_WIN32
#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <string>
#include <vector>

#include <Windows.h>
#include <shlobj.h>
#include <fstream>
#include <filesystem>
#include <ostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_opengl3_loader.h>

#include "Gui.h"


namespace Base 
{
    extern GLFWwindow* Window;  // Only declare here
}