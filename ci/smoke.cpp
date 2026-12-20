#include <windows.h>
#include "Engine.h"
#include "UnRender.h"
#include "ddraw.h"

#ifdef PROBE225
typedef char Check225DeviceSize[sizeof(URenderDevice) == 160 ? 1 : -1];
#endif

// Force references to both import libraries without requiring game binaries.
extern "C" __declspec(dllexport) void* ProbeSDK(DDSURFACEDESC* surface) {
    return surface && GIsEditor ? (void*)&GCache : 0;
}
