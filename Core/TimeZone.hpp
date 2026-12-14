#pragma once

#include <chrono>
#include <string_view>


namespace bae::Time
{
    #ifndef HAS_TIME_ZONE
    #if defined(__EMSCRIPTEN__)
    #define HAS_TIME_ZONE 0
    #else
    #define HAS_TIME_ZONE 1
    #endif
    #endif


    /*
     * The TimeZone or TimePoint cannot print to the log file, the log file uses the TimePoint/TimeZone to get 
     * the current time, it will take use the classes to get the current time; This creates a recursive loop.
     *
     * This can be avoided by having a boolean (bUseTimestampsInLogFile) in Logger to disable/enable timestamps.
     * Results: Every log inside both classes is still being printed to the log file, but without the timestamps.
     */
    class TimeZone
    {
    public:
        #if HAS_TIME_ZONE
        using TimeZoneType = std::chrono::time_zone;
        #else
        struct TimeZoneType {};
        #endif


        explicit TimeZone(std::string_view timeZoneString);

        TimeZone(const TimeZone&)            = default;
        TimeZone(TimeZone&&)                 = default;
        TimeZone& operator=(const TimeZone&) = default;
        TimeZone& operator=(TimeZone&&)      = default;


        [[nodiscard]] static TimeZone GetLocalTimeZone();

        [[nodiscard]] const TimeZoneType* GetTimeZone() const;
        [[nodiscard]] std::string_view GetName() const;

        [[nodiscard]] bool IsUTC() const;


        static constexpr std::string_view m_UTCTimeZoneString{ "UTC" };

    private:
        const TimeZoneType* m_TimeZone;
    };
}
