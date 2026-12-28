#pragma once

#include <filesystem>
#include <map>
#include <memory>
#include <string>

#include "Singletons/Singleton.hpp"


namespace bae
{
    class Texture2D;
    class Font;

    class ResourceManager final : public Singleton<ResourceManager>
    {
        friend class Singleton;

    public:
        void Init(const std::filesystem::path& dataPath);
        void Destroy();

        std::shared_ptr<Texture2D> LoadTexture(const std::string& file);
        std::shared_ptr<Font> LoadFont(const std::string& file, uint8_t size);

        [[nodiscard]] std::filesystem::path GetResourcesPath() const { return m_ResourcesPath; }

    private:
        void UnloadUnusedResources();


        std::filesystem::path m_ResourcesPath;

        std::map<unsigned int, std::shared_ptr<Texture2D>> m_LoadedTextures;
        std::map<std::pair<unsigned int, uint8_t>, std::shared_ptr<Font>> m_LoadedFonts;
    };
}
