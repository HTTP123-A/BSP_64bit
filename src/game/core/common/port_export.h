#pragma once

#if defined(_WIN32)
#define BSP_PORT_EXPORT __declspec(dllexport)
#define BSP_PORT_CDECL __cdecl
#else
#define BSP_PORT_EXPORT __attribute__((visibility("default")))
#define BSP_PORT_CDECL
#endif
