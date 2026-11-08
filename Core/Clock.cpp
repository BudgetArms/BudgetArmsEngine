#include "Clock.hpp"

#include <chrono>

#include "Achievement.hpp"


using namespace bae;


Clock::TimeFormat Clock::GetUTCTimeFormat()
{
    const auto utcTime = std::chrono::system_clock::now();
    const auto today   = std::chrono::floor<std::chrono::days>(utcTime);

    const std::chrono::year_month_day date{ today };
    const std::chrono::hh_mm_ss time{ utcTime - today };

    return TimeFormat
    {
        .Year   = static_cast<int>(date.year()),
        .Month  = static_cast<int>(static_cast<unsigned int>(date.month())),
        .Day    = static_cast<int>(static_cast<unsigned int>(date.day())),
        .Hour   = time.hours().count(),
        .Minute = time.minutes().count(),
        .Second = static_cast<int>(time.seconds().count())
    };
}

Clock::TimeFormat Clock::GetLocalTimeFormat()
{
    const auto utcTime   = std::chrono::system_clock::now();
    const auto localTime = std::chrono::current_zone()->to_local(utcTime);

    const auto today = std::chrono::floor<std::chrono::days>(localTime);

    const std::chrono::year_month_day date{ today };
    const std::chrono::hh_mm_ss time{ localTime - today };

    return TimeFormat
    {
        .Year   = static_cast<int>(date.year()),
        .Month  = static_cast<int>(static_cast<unsigned int>(date.month())),
        .Day    = static_cast<int>(static_cast<unsigned int>(date.day())),
        .Hour   = time.hours().count(),
        .Minute = time.minutes().count(),
        .Second = static_cast<int>(time.seconds().count())
    };
}

Clock::TimeZone Clock::GetUTCTime()
{
    return TimeZone
    {
        "UTC",
        std::chrono::system_clock::now()
    };
}

Clock::TimeZone Clock::GetLocalTime()
{
    return TimeZone
    {
        std::chrono::current_zone(),
        std::chrono::system_clock::now()
    };
}
