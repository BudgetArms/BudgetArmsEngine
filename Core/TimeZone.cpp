#include "TimeZone.hpp"

#include <chrono>
#include <exception>
#include <string>

#include "Core/Logger.hpp"


using namespace bae;


#if HAS_TIME_ZONE

Time::TimeZone::TimeZone(const std::string_view timeZoneString)
{
    try
    {
        m_TimeZone = std::chrono::locate_zone(std::string(timeZoneString));
        Logger::LogVeryVerbose("Set Timezone with TimeZoneString: " + std::string(timeZoneString), false);
    }
    catch(const std::exception&)
    {
        if(timeZoneString == m_UTCTimeZoneString)
        {
            Logger::LogFatal("Failed to Set TimeZone UTC", false);
            std::terminate();
        }

        Logger::LogError("Failed to get TimeZone from string: " + std::string(timeZoneString), false);
        Logger::LogError("Trying to get UTC timezone instead", false);

        try
        {
            m_TimeZone = std::chrono::locate_zone(std::string(m_UTCTimeZoneString));
            Logger::LogSuccess("Successfully Recovered And Timezone to UTC", false);
        }
        catch(const std::exception&)
        {
            Logger::LogFatal("Failed to get UTC TimeZone", false);
            std::terminate();
        }
    }
}

Time::TimeZone Time::TimeZone::GetLocalTimeZone()
{
    return TimeZone{ std::chrono::current_zone()->name() };
}

const Time::TimeZone::TimeZoneType* Time::TimeZone::GetTimeZone() const
{
    return m_TimeZone;
}

std::string_view Time::TimeZone::GetName() const
{
    return m_TimeZone->name();
}

bool Time::TimeZone::IsUTC() const
{
    return m_TimeZone->name() == m_UTCTimeZoneString;
}


#else


namespace
{
    constexpr Time::TimeZone::TimeZoneType g_UTCZone{};
}

Time::TimeZone::TimeZone(const std::string_view timeZoneString) :
    m_TimeZone{ &g_UTCZone }
{
    if(timeZoneString == m_UTCTimeZoneString)
    {
        Logger::LogVeryVerbose("Set Timezone with TimeZoneString: " + std::string(timeZoneString), false);
        return;
    }

    Logger::LogError("Failed to get TimeZone from string: " + std::string(timeZoneString), false);
    Logger::LogError("Trying to get UTC timezone instead", false);
    Logger::LogSuccess("Successfully Recovered And Timezone to UTC", false);
}

Time::TimeZone Time::TimeZone::GetLocalTimeZone()
{
    // Without a time zone database the machine's time zone can't be determined, so local time is UTC
    return TimeZone{ m_UTCTimeZoneString };
}

const Time::TimeZone::TimeZoneType* Time::TimeZone::GetTimeZone() const
{
    return m_TimeZone;
}

std::string_view Time::TimeZone::GetName() const
{
    return m_UTCTimeZoneString;
}

bool Time::TimeZone::IsUTC() const
{
    return true;
}


#endif
