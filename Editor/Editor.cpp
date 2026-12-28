#include "Editor.hpp"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include "Core/Logger.hpp"
#include "Core/Renderer.hpp"


using namespace bae;


void Editor::Init()
{
    if(m_bIsInitialized)
    {
        Logger::LogError("Editor is already initialized");
        return;
    }

    m_bIsInitialized = true;

    // Yes
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    SDL_Window* window     = Renderer::GetInstance().GetSDLWindow();
    SDL_Renderer* renderer = Renderer::GetInstance().GetSDLRenderer();

    const bool success = ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
    if(!success)
    {
        Logger::LogFatal("Failed to create ImGui");
        m_bIsInitialized = false;
        return;
    }
}

void Editor::Destroy()
{
    if(!m_bIsInitialized)
    {
        return;
    }

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

bool Editor::IsInitialized() const
{
    return m_bIsInitialized;
}

void Editor::BeginFrame()
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void Editor::EndFrame()
{
    SDL_Renderer* renderer = Renderer::GetInstance().GetSDLRenderer();

    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
}
