// live_engine.cpp - the 64-bit mixer of BSP.exe, unchanged: audio/au_engine.cpp = BSP_Source src/audio64/fmod/host/au_engine.cpp after its build step patch_engine.py
// (FMOD's measured pan law, deferred 3D setters). audio/ holds copies only; to update, copy again and run that script.
#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4244 4267 4305 4996)
#include "../audio/au_engine.cpp"
