#pragma once

#include <cstdint>

namespace gamescope
{
struct SDLRefreshChoice
{
    int32_t refresh = 0;
    bool configured = false;
};

// SDL reports the desktop mode again when its window is shown, moved or resized. Keep an
// explicit -r as the rate exposed by nested Gamescope; discover the desktop rate only when the
// caller did not configure one.
inline constexpr SDLRefreshChoice ChooseSDLRefresh( int32_t configuredRefresh, int32_t desktopRefresh )
{
    return configuredRefresh > 0
        ? SDLRefreshChoice{ configuredRefresh, true }
        : SDLRefreshChoice{ desktopRefresh, false };
}
}
