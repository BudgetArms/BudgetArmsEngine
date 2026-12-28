#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Singletons/Singleton.hpp"


namespace bae
{
    class Scene;

    class SceneManager final : public Singleton<SceneManager>
    {
        friend class Singleton;

        ~SceneManager() override;

    public:
        void Update() const;
        void FixedUpdate() const;
        void LateUpdate();
        void Render() const;
        void RenderGUI() const;

        void Destroy();

        Scene& CreateScene(const std::string& sceneName);

        [[nodiscard]] Scene* GetScene(const std::string& sceneName);
        [[nodiscard]] const std::vector<std::shared_ptr<Scene>>& GetScenes() const;

        [[nodiscard]] bool IsDestroyed() const;

    private:
        std::vector<std::shared_ptr<Scene>> m_Scenes{};

        bool m_bIsDestroyed{};
    };
}
