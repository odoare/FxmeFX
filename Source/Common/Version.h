/*
  ==============================================================================

    Version.h

    FXMEFX_VERSION_STRING, shown on every plugin's top bar (see TopBar.h). The
    version comes from the git tag, nowhere else: cmake/FxmeVersion.cmake
    generates FxmeFXVersion.h in the build folder, and CommonAssets.cmake puts
    it on the include path. There is no number to bump here.

    A project that reuses FxmeFX's sources without FxmeFX's own CMake (Camshaft)
    gets the fallback below.

  ==============================================================================
*/

#pragma once

#if __has_include("FxmeFXVersion.h")
 #include "FxmeFXVersion.h"
#else
 #define FXMEFX_VERSION_STRING "0.0.0-dev"
#endif
