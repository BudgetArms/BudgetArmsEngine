#pragma once

#include <functional>
#include <string>

#include "Singletons/Singleton.hpp"


namespace bae
{
    class Editor final : public Singleton<Editor>
    {
        friend class Singleton;

    public:
        void Init();
        void Destroy();

        void BeginFrame();
        void EndFrame();

        void AddWindow(const std::string& windowName, const std::function<void()>& function);

        [[nodiscard]] bool IsInitialized() const;

    private:
        void DrawWindows();


        bool m_bIsInitialized{};

        std::vector<std::pair<std::string, std::function<void()>>> m_Windows{};
    };
}
