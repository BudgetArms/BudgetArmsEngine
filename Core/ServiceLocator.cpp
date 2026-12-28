#include "ServiceLocator.hpp"

#include "Sounds/MixerSoundSystem.hpp"


using namespace bae;


std::unique_ptr<SoundSystem> ServiceLocator::m_sSoundSystemInstance = std::make_unique<NullSoundSystem>();


void ServiceLocator::RegisterSoundSystem(std::unique_ptr<SoundSystem>&& soundSystem)
{
    if(!soundSystem)
    {
        m_sSoundSystemInstance = std::make_unique<NullSoundSystem>();
    }
    else
    {
        m_sSoundSystemInstance = std::move(soundSystem);
    }
}

SoundSystem& ServiceLocator::GetSoundSystem()
{
    return *m_sSoundSystemInstance;
}
