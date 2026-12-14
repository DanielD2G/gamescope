#pragma once

#include <cstdint>

namespace gamescope
{
    constexpr int32_t WaylandPositionToLogical( int32_t nValue, uint32_t uFactor )
    {
        const int64_t nScaled = int64_t( nValue ) * 120;
        return int32_t( nScaled / uFactor + ( nScaled % uFactor > 0 ) );
    }
}
