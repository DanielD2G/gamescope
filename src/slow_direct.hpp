#pragma once

#include <cstdint>

namespace gamescope
{
    class SlowDirect
    {
    public:
        bool Update( bool eligible, int refreshMilliHz, uint64_t now )
        {
            if ( !eligible || refreshMilliHz <= 0 )
            {
                *this = {};
                return false;
            }

            const uint64_t elapsed = now - last;
            last = now;
            if ( refreshMilliHz != refresh || !elapsed || elapsed > 150'000'000 )
            {
                refresh = refreshMilliHz;
                samples = 0;
                total = 0;
                direct = false;
                return false;
            }

            // Three buffers held through scanout can limit throughput to 2/3 refresh.
            // Enter below 1/2 refresh and retreat before reaching the limit.
            const uint64_t period = 1'000'000'000'000ULL / refresh;
            total += elapsed < 4 * period ? elapsed : 4 * period;
            if ( ++samples == 8 )
            {
                direct = total >= period * ( direct ? 14 : 16 );
                total = 0;
                samples = 0;
            }
            return direct;
        }

    private:
        int refresh = 0;
        unsigned samples = 0;
        uint64_t last = 0;
        uint64_t total = 0;
        bool direct = false;
    };
}
