#pragma once

#include <memory>

#include "Sounds/NullSoundSystem.hpp"
#include "Sounds/SoundSystem.hpp"


namespace bae
{
    class ServiceLocator final
    {
        static std::unique_ptr<SoundSystem> m_sSoundSystemInstance;

    public:
        static void RegisterSoundSystem(std::unique_ptr<SoundSystem>&& soundSystem);

        static SoundSystem& GetSoundSystem();
    };
}
