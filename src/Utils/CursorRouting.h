#pragma once

namespace gamescope
{
    constexpr bool CursorShouldBeComposited( int cursorCompositeMode, bool forceRelativeMouse,
                                             bool hasFocus, bool hasNestedHints, bool nestedPaintsCursor )
    {
        if ( cursorCompositeMode == 2 )
            return true;
        if ( cursorCompositeMode == 0 )
            return false;
        if ( forceRelativeMouse )
            return true;
        if ( !hasFocus )
            return false;
        return !hasNestedHints || nestedPaintsCursor;
    }

    constexpr bool CursorShouldUseHostFallback( bool warpWithoutKeyboardFocus, bool pointerLocked,
                                                bool keyboardEntered, bool hasDefaultCursor )
    {
        if ( warpWithoutKeyboardFocus )
            return pointerLocked && !keyboardEntered && hasDefaultCursor;
        return !keyboardEntered && hasDefaultCursor;
    }

    constexpr bool CursorShouldBeForwardedToHost( int cursorCompositeMode, bool useHostCursorFallback )
    {
        return cursorCompositeMode != 2;
    }

    constexpr bool CursorImageShouldBePainted( bool imageEmpty, bool cursorHidden )
    {
        return !imageEmpty && !cursorHidden;
    }
}
