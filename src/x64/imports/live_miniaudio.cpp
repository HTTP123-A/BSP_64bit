// live_miniaudio.cpp - miniaudio 0.11 (public domain / MIT-0) and its reverb node, compiled once. Used by the mixer (live_engine.cpp); nothing starts without boot\live.ini sound=.
#ifdef _WIN32
#include <windows.h>
#include <objbase.h>
#endif
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#pragma warning(disable : 4244 4267 4305 4996)
#include "audio/miniaudio.h"
extern "C" {
#include "audio/miniaudio_impl.c"
}
