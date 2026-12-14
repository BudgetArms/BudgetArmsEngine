#pragma once

#include <chrono>
#include <string>

#include "Core/TimeZone.hpp"


namespace bae::Time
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

    /*
     * The TimeZone or TimePoint cannot print to the log file, the log file uses the TimePoint/TimeZone to get 
     * the current time, it will take use the classes to get the current time; This creates a recursive loop.
     *
     * This can be avoided by having a boolean (bUseTimestampsInLogFile) in Logger to disable/enable timestamps.
     * Results: Every log inside both classes is still being printed to the log file, but without the timestamps.
    */
    class TimePoint
    {
    public:
        using Clock    = std::chrono::system_clock;
        using Duration = std::chrono::system_clock::duration;

        #if HAS_TIME_ZONE
        using InternalTime = std::chrono::zoned_time<Duration>;
        #else
        /*
         * Stand-in for std::chrono::zoned_time on platforms without a time zone database (see BAE_HAS_TZDB).
         * Only UTC exists there, so the local time is the same as the sys time.
         * The member names intentionally mirror zoned_time so TimePoint.cpp is the same for both.
         */
        class InternalTime
        {
        public:
            InternalTime(const TimeZone::TimeZoneType* /*timeZone*/,
                         const std::chrono::sys_time<Duration>& time) noexcept :
                m_SysTime{ time }
            {
            }

            [[nodiscard]] std::chrono::sys_time<Duration> get_sys_time() const noexcept
            {
                return m_SysTime;
            }

            [[nodiscard]] std::chrono::local_time<Duration> get_local_time() const noexcept
            {
                return std::chrono::local_time<Duration>{ m_SysTime.time_since_epoch() };
            }

        private:
            std::chrono::sys_time<Duration> m_SysTime;
        };
        #endif


        explicit TimePoint(TimeZone timeZone, Clock::time_point time);


        void ChangeTimeZone(const TimeZone& timeZone);

        [[nodiscard]] static TimePoint GetUTCTime();
        [[nodiscard]] static TimePoint GetLocalTime();

        [[nodiscard]] static bool IsSameUTCDay(const TimePoint& timePointA, const TimePoint& timePointB);
        [[nodiscard]] static bool IsSameLocalDay(const TimePoint& timePointA, const TimePoint& timePointB);


        [[nodiscard]] TimeZone GetTimeZone() const;

        [[nodiscard]] TimeFormat GetUTCTimeFormat() const;
        [[nodiscard]] TimeFormat GetLocalTimeFormat() const;

        [[nodiscard]] TimePoint ConvertToUTCTimePoint() const;
        [[nodiscard]] TimePoint ConvertToLocalTimePoint() const;

        [[nodiscard]] bool IsUTCTimeZone() const;

        [[nodiscard]] std::string ToString() const;

    private:
        template<typename TimeType>
        [[nodiscard]] static TimeFormat ConvertTimeToTimeFormat(const TimeType& time)
        {
            const auto days = std::chrono::floor<std::chrono::days>(time);
            const std::chrono::year_month_day date{ days };
            const std::chrono::hh_mm_ss timeOfDay{ std::chrono::floor<std::chrono::seconds>(time - days) };

            return TimeFormat
            {
                .Year   = static_cast<int>(date.year()),
                .Month  = static_cast<int>(static_cast<unsigned>(date.month())),
                .Day    = static_cast<int>(static_cast<unsigned>(date.day())),
                .Hour   = static_cast<int>(timeOfDay.hours().count()),
                .Minute = static_cast<int>(timeOfDay.minutes().count()),
                .Second = static_cast<int>(timeOfDay.seconds().count())
            };
        }


        TimeZone m_TimeZone;
        InternalTime m_Time;
    };
}
