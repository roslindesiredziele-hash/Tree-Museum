#ifndef TIMER_COMPAT_H
#define TIMER_COMPAT_H

#include <chrono>

struct LARGE_INTEGER
{
    long long QuadPart = 0;
};

inline bool QueryPerformanceFrequency(LARGE_INTEGER* frequency)
{
    frequency->QuadPart = 1'000'000'000LL;
    return true;
}

inline bool QueryPerformanceCounter(LARGE_INTEGER* counter)
{
    counter->QuadPart = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
    return true;
}

#endif
