#include "Editor.hpp"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <imgui_internal.h>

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


    Renderer& renderer = Renderer::GetInstance();
    if(!renderer.IsInitialized())
    {
        Logger::LogError("Renderer should be initialized before editor");
        return;
    }

    SDL_Window* window        = renderer.GetSDLWindow();
    SDL_Renderer* sdlRenderer = renderer.GetSDLRenderer();

    std::remove("imgui.ini"); // remove after testing layout

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // Enabled docking & viewports
    ImGuiIO& io    = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;


    const bool success = ImGui_ImplSDL3_InitForSDLRenderer(window, sdlRenderer);
    if(!success)
    {
        Logger::LogError("Failed to create ImGui");
        m_bIsInitialized = false;
        return;
    }

    ImGui_ImplSDLRenderer3_Init(sdlRenderer);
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

void Editor::Draw()
{
    const ImGuiID dockSpaceId = ImGui::GetID("MainDock");
    if(!ImGui::DockBuilderGetNode(dockSpaceId))
    {
        BuildDefaultLayout(dockSpaceId);
    }

    ImGui::DockSpaceOverViewport(
        dockSpaceId,
        ImGui::GetMainViewport(),
        ImGuiDockNodeFlags_PassthruCentralNode
    );

    DrawWindows();
}

void Editor::BeginFrame()
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void Editor::EndFrame()
{
    SDL_Renderer* sdlRenderer = Renderer::GetInstance().GetSDLRenderer();

    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), sdlRenderer);
}

void Editor::AddWindow(const EditorWindow& window)
{
    m_Windows.push_back(window);
}

void Editor::AddWindow(const std::string& windowName, const DockSlot dockSlot, const std::function<void()>& function)
{
    m_Windows.push_back({ .Name = windowName, .Function = function, .Slot = dockSlot });
}

bool Editor::IsInitialized() const
{
    return m_bIsInitialized;
}

void Editor::BuildDefaultLayout(const ImGuiID dockSpaceId)
{
    ImGui::DockBuilderAddNode(dockSpaceId, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockSpaceId, ImGui::GetMainViewport()->WorkSize);

    ImGuiID center         = dockSpaceId;
    const auto AddDockSlot = [&](const DockSlot dockSlot, const ImGuiDir direction, const float ratio)
    {
        ImGuiID node{};
        for(const EditorWindow& window : m_Windows)
        {
            if(window.Slot != dockSlot)
            {
                continue;
            }

            if(node == 0)
            {
                node = ImGui::DockBuilderSplitNode(center, direction, ratio, nullptr, &center);
            }

            ImGui::DockBuilderDockWindow(window.Name.c_str(), node);
        }
    };

    constexpr float dockRatio = 0.20f;
    AddDockSlot(DockSlot::Left, ImGuiDir_Left, dockRatio);
    AddDockSlot(DockSlot::Right, ImGuiDir_Right, dockRatio);
    AddDockSlot(DockSlot::Down, ImGuiDir_Down, dockRatio);
    AddDockSlot(DockSlot::Up, ImGuiDir_Up, dockRatio);

    ImGui::DockBuilderFinish(dockSpaceId);
}

void Editor::DrawWindows()
{
    for(size_t i{}; i < m_Windows.size(); ++i)
    {
        const EditorWindow& window = m_Windows[i];
        ImGui::Begin(window.Name.c_str(), nullptr, ImGuiWindowFlags_NoCollapse);

        window.Function();

        ImGui::End();
    }
}
