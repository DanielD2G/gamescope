#pragma once
#include <cstdint>
#include <poll.h>

namespace gamescope
{
struct OutputImagePick
{
    uint32_t image;
    bool scanoutPending;
};

template <typename Held, typename Busy>
inline OutputImagePick PickOutputImage( uint32_t count, uint32_t first, uint32_t last, uint32_t deferred,
    Held &&held, Busy &&busy )
{
    for ( int pass = 0; pass < 2; pass++ )
    {
        for ( uint32_t i = 0; i < count; i++ )
        {
            const uint32_t image = ( first + i ) % count;
            if ( count > 3 && ( image == last || image == deferred ) )
                continue;
            if ( held( image ) )
                continue;
            const bool pending = busy( image );
            if ( pass == 0 && pending )
                continue;
            return { image, pending };
        }
    }
    return { first, busy( first ) };
}

inline bool DmabufScanoutPending( int fd )
{
    if ( fd < 0 )
        return false;
    pollfd p = { .fd = fd, .events = POLLOUT, .revents = 0 };
    return poll( &p, 1, 0 ) == 0;
}

inline void WaitDmabufScanout( int fd, int timeoutMs )
{
    if ( fd < 0 )
        return;
    pollfd p = { .fd = fd, .events = POLLOUT, .revents = 0 };
    poll( &p, 1, timeoutMs );
}
}
