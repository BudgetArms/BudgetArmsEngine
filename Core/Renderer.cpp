#include "Renderer.hpp"

// used for std::terminate
#include <exception>
#include <string>

#include <glm/glm.hpp>

#include "Core/HelperFunctions.hpp"
#include "Core/Logger.hpp"
#include "Core/Utils.hpp"
#include "Editor/Editor.hpp"
#include "Managers/SceneManager.hpp"
#include "Wrappers/Texture2D.hpp"


namespace bu = bae::Utils;


void bae::Renderer::Init(SDL_Window* window)
{
    if(m_bIsInitialized)
    {
        Logger::LogError("Renderer is already initialized");
        return;
    }

    m_bIsInitialized = true;

    SDL_SetHint(SDL_HINT_RENDER_VSYNC, "1");

    m_Renderer = SDL_CreateRenderer(window, nullptr);
    m_Window   = window;

    if(!m_Renderer)
    {
        Logger::LogFatal("Failed to create SDL Renderer, Error: " + std::string(SDL_GetError()));
        std::terminate();
    }
}

void bae::Renderer::Render() const
{
    if(!m_bIsInitialized)
    {
        return;
    }

    const SDL_Color& clearColor = m_ClearColor.GetSDLColor();
    SDL_SetRenderDrawColor(m_Renderer, clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    SDL_RenderClear(m_Renderer);

    SceneManager::GetInstance().Render();

    Editor& editor = Editor::GetInstance();
    if(editor.IsInitialized())
    {
        editor.BeginFrame();

        editor.Draw();
        SceneManager::GetInstance().RenderGUI();

        editor.EndFrame();
    }

    SDL_RenderPresent(m_Renderer);
}

void bae::Renderer::Destroy()
{
    if(!m_Renderer)
    {
        SDL_DestroyRenderer(m_Renderer);
        m_Renderer = nullptr;
    }
}

bool bae::Renderer::IsInitialized() const
{
    return m_bIsInitialized;
}

void bae::Renderer::RenderTexture(const Texture2D& texture, const bool bIsCenteredAtPosition, const glm::vec2& position,
                                  const float angle, const glm::vec2& scale) const
{
    if(!m_bIsInitialized)
    {
        return;
    }

    SDL_FRect dst{};
    dst.x = position.x;
    dst.y = position.y;

    SDL_GetTextureSize(texture.GetSDLTexture(), &dst.w, &dst.h);

    dst.w = std::abs(scale.x) * dst.w;
    dst.h = std::abs(scale.y) * dst.h;

    if(bIsCenteredAtPosition)
    {
        dst.x -= dst.w / 2.f;
        dst.y -= dst.h / 2.f;
    }


    SDL_FlipMode flip = SDL_FLIP_NONE;

    if(scale.x < 0.0f && scale.y < 0.0f)
    {
        flip = static_cast<SDL_FlipMode>(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL);
    }
    else if(scale.y < 0.0f)
    {
        flip = SDL_FLIP_HORIZONTAL;
    }
    else if(scale.y < 0.0f)
    {
        flip = SDL_FLIP_VERTICAL;
    }


    SDL_RenderTextureRotated(GetSDLRenderer(), texture.GetSDLTexture(), nullptr, &dst, angle, nullptr, flip);


    if(m_bRenderPosition)
    {
        Utils::FillCircle(position, m_RenderPositionRadius, m_RenderPositionColor);
    }

    if(m_bRenderDstRect)
    {
        Utils::DrawRect(dst, m_RenderDstRectColor);
    }
}

void bae::Renderer::RenderTexture(const Texture2D& texture, const bool bIsCenteredAtPosition, const glm::vec2& position,
                                  const float width, const float height) const
{
    if(!m_bIsInitialized)
    {
        return;
    }

    SDL_FRect dst
    {
        .x = position.x,
        .y = position.y,
        .w = width,
        .h = height
    };

    if(bIsCenteredAtPosition)
    {
        dst.x -= dst.w / 2.f;
        dst.y -= dst.h / 2.f;
    }

    SDL_RenderTexture(GetSDLRenderer(), texture.GetSDLTexture(), nullptr, &dst);


    if(m_bRenderPosition)
    {
        Utils::FillCircle(position, m_RenderPositionRadius, m_RenderPositionColor);
    }

    if(m_bRenderDstRect)
    {
        Utils::DrawRect(dst, m_RenderDstRectColor);
    }
}


void bae::Renderer::RenderTexture(const Texture2D& texture, const bool bIsCenteredAtPosition, const SDL_FRect& src,
                                  const SDL_FRect& dst, const float angle, const glm::vec2& scale) const
{
    if(!m_bIsInitialized)
    {
        return;
    }

    SDL_FRect dstScaled = dst;
    dstScaled.w         = std::abs(scale.x) * dstScaled.w;
    dstScaled.h         = std::abs(scale.y) * dstScaled.h;

    if(bIsCenteredAtPosition)
    {
        dstScaled.x -= dstScaled.w / 2.f;
        dstScaled.y -= dstScaled.h / 2.f;
    }


    SDL_FlipMode flip = SDL_FLIP_NONE;

    if(scale.x < 0.0f && scale.y < 0.0f)
    {
        flip = static_cast<SDL_FlipMode>(SDL_FLIP_HORIZONTAL | SDL_FLIP_VERTICAL);
    }
    else if(scale.x < 0.0f)
    {
        flip = SDL_FLIP_HORIZONTAL;
    }
    else if(scale.y < 0.0f)
    {
        flip = SDL_FLIP_VERTICAL;
    }

    SDL_RenderTextureRotated(GetSDLRenderer(), texture.GetSDLTexture(), &src, &dstScaled, angle, nullptr, flip);


    if(m_bRenderPosition)
    {
        bu::FillCircle({ dst.x, dst.y }, m_RenderPositionRadius, m_RenderPositionColor);
    }

    if(m_bRenderDstRect)
    {
        bu::DrawRect(dstScaled, m_RenderDstRectColor);
    }
}

bae::WindowSize bae::Renderer::GetSDLWindowSize() const
{
    int width{};
    int height{};
    SDL_GetWindowSize(m_Window, &width, &height);

    return WindowSize
    {
        .Width  = width,
        .Height = height
    };
}
