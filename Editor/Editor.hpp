#pragma once

#include "Singletons/Singleton.hpp"


namespace bae
{
    class Editor final : public Singleton<Editor>
    {
        friend class Singleton;

    public:
        void Init();
        void Destroy();

        [[nodiscard]] bool IsInitialized() const;

        void BeginFrame();
        void EndFrame();

    private:
        bool m_bIsInitialized{};
    };
}
