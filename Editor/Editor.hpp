#pragma once

#include <functional>
#include <string>

#include <imgui.h>

#include "Singletons/Singleton.hpp"


namespace bae
{
    enum class DockSlot
    {
        Floating,
        Left,
        Right,
        Down,
        Up
    };

    struct EditorWindow
    {
        std::string Name;
        std::function<void()> Function;
        DockSlot Slot;
    };

    class Editor final : public Singleton<Editor>
    {
        friend class Singleton;

    public:
        void Init();
        void Destroy();

        void Draw();
        void BeginFrame();
        void EndFrame();

        void AddWindow(const EditorWindow& window);
        void AddWindow(const std::string& windowName, DockSlot dockSlot, const std::function<void()>& function);

        [[nodiscard]] bool IsInitialized() const;

    private:
        void BuildDefaultLayout(ImGuiID dockSpaceId);

        void DrawWindows();


        bool m_bIsInitialized{};
        std::vector<EditorWindow> m_Windows{};
    };
}
