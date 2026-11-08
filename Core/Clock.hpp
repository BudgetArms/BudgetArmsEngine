#pragma once

#include <chrono>
#include <string_view>


namespace bae::Clock
{
    struct TimeFormat
    {
        int Year{};
        int Month{};
        int Day{};
        int Hour{};
        int Minute{};
        int Second{};
    };

    // TODO: make own class for time, this is a bad design
    using TimeZone = std::chrono::zoned_time<std::chrono::system_clock::duration>;

    [[nodiscard]] TimeFormat GetUTCTimeFormat();
    [[nodiscard]] TimeFormat GetLocalTimeFormat();

    [[nodiscard]] TimeZone GetUTCTime();
    [[nodiscard]] TimeZone GetLocalTime();
    //
    // [[nodiscard]] TimeZone ConvertToUTCTimePoint(TimeZone time);
    // [[nodiscard]] TimeZone ConvertToLocalTimePoint(TimeZone time);
    //
    // [[nodiscard]] bool IsSameUTCDay(TimeZone timePointA, TimeZone timePointB);
    // [[nodiscard]] bool IsSameLocalDay(TimeZone timePointA, TimeZone timePointB);
}
