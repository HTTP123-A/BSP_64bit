// import_jumps.cpp - the exe's one-instruction jumps to a function of another library (jmp dword ptr [slot of the import table]).
// The library function gets every register and the stack as the caller left them, and returns to the caller by itself; so there is one body for
// all of them. bind_imports() has put our own library functions (src/x64/imports) into the slots.
// lanec_shared/import_thunks.cpp holds the 94 jumps written earlier. tools/checks/import_jumps.py holds every row against the bytes of the exe.
#include "own/shared/game.h"
#include "own/exe/addresses.h"

namespace import_jumps {
namespace {
namespace library = ::game::exe::var::import;

template <x32::u32 SLOT> void jump(x32::Cpu& c) { x32::call(c, x32::m32(SLOT)); }

x32::Rep rows[] = {
    // xlive
    {0xA4D404, "import_jumps", "xlive_ordinal_5281", jump<library::xlive_ordinal_5281>},
    {0xA4D40A, "import_jumps", "xlive_ordinal_5286", jump<library::xlive_ordinal_5286>},
    {0xA4D410, "import_jumps", "xlive_ordinal_5284", jump<library::xlive_ordinal_5284>},
    {0xA4D548, "import_jumps", "xlive_ordinal_18", jump<library::xlive_ordinal_18>},
    // kernel32
    {0xC1B87C, "import_jumps", "kernel32_GetCurrentProcessId", jump<library::kernel32_GetCurrentProcessId>},
    // powrprof
    {0xC2DDD0, "import_jumps", "powrprof_SetActivePwrScheme", jump<library::powrprof_SetActivePwrScheme>},
    {0xC2DDD6, "import_jumps", "powrprof_ReadPwrScheme", jump<library::powrprof_ReadPwrScheme>},
    {0xC2DDDC, "import_jumps", "powrprof_GetActivePwrScheme", jump<library::powrprof_GetActivePwrScheme>},
    // fmodex
    {0xC2DDE8, "import_jumps", "fmodex_Channel_isPlaying", jump<library::fmodex_Channel_isPlaying>},
    {0xC2DDEE, "import_jumps", "fmodex_FMOD_Memory_GetStats", jump<library::fmodex_FMOD_Memory_GetStats>},
    {0xC2DDF4, "import_jumps", "fmodex_Channel_setSpeakerMix", jump<library::fmodex_Channel_setSpeakerMix>},
    {0xC2DDFA, "import_jumps", "fmodex_Channel_setLoopCount", jump<library::fmodex_Channel_setLoopCount>},
    {0xC2DE00, "import_jumps", "fmodex_System_playSound", jump<library::fmodex_System_playSound>},
    {0xC2DE06, "import_jumps", "fmodex_Channel_setLoopPoints", jump<library::fmodex_Channel_setLoopPoints>},
    {0xC2DE0C, "import_jumps", "fmodex_Channel_stop", jump<library::fmodex_Channel_stop>},
    {0xC2DE12, "import_jumps", "fmodex_Channel_isVirtual", jump<library::fmodex_Channel_isVirtual>},
    {0xC2DE18, "import_jumps", "fmodex_Channel_getPosition", jump<library::fmodex_Channel_getPosition>},
    {0xC2DE1E, "import_jumps", "fmodex_Channel_getAudibility", jump<library::fmodex_Channel_getAudibility>},
    {0xC2DE24, "import_jumps", "fmodex_ChannelGroup_release", jump<library::fmodex_ChannelGroup_release>},
    {0xC2DE2A, "import_jumps", "fmodex_DSP_release", jump<library::fmodex_DSP_release>},
    {0xC2DE30, "import_jumps", "fmodex_DSP_remove", jump<library::fmodex_DSP_remove>},
    {0xC2DE36, "import_jumps", "fmodex_Channel_setPaused", jump<library::fmodex_Channel_setPaused>},
    {0xC2DE3C, "import_jumps", "fmodex_Channel_set3DPanLevel", jump<library::fmodex_Channel_set3DPanLevel>},
    {0xC2DE42, "import_jumps", "fmodex_Channel_setVolume", jump<library::fmodex_Channel_setVolume>},
    {0xC2DE48, "import_jumps", "fmodex_Channel_setFrequency", jump<library::fmodex_Channel_setFrequency>},
    {0xC2DE4E, "import_jumps", "fmodex_DSP_setParameter", jump<library::fmodex_DSP_setParameter>},
    {0xC2DE54, "import_jumps", "fmodex_System_createDSPByType", jump<library::fmodex_System_createDSPByType>},
    {0xC2DE5A, "import_jumps", "fmodex_ChannelGroup_addDSP", jump<library::fmodex_ChannelGroup_addDSP>},
    {0xC2DE60, "import_jumps", "fmodex_ChannelGroup_setPitch", jump<library::fmodex_ChannelGroup_setPitch>},
    {0xC2DE66, "import_jumps", "fmodex_ChannelGroup_setVolume", jump<library::fmodex_ChannelGroup_setVolume>},
    {0xC2DE6C, "import_jumps", "fmodex_System_createChannelGroup", jump<library::fmodex_System_createChannelGroup>},
    {0xC2DE72, "import_jumps", "fmodex_System_addDSP", jump<library::fmodex_System_addDSP>},
    {0xC2DE78, "import_jumps", "fmodex_System_setAdvancedSettings", jump<library::fmodex_System_setAdvancedSettings>},
    {0xC2DE7E, "import_jumps", "fmodex_System_getAdvancedSettings", jump<library::fmodex_System_getAdvancedSettings>},
    {0xC2DE84, "import_jumps", "fmodex_System_getMasterChannelGroup", jump<library::fmodex_System_getMasterChannelGroup>},
    {0xC2DE8A, "import_jumps", "fmodex_Sound_setMode", jump<library::fmodex_Sound_setMode>},
    {0xC2DE90, "import_jumps", "fmodex_Sound_setLoopPoints", jump<library::fmodex_Sound_setLoopPoints>},
    {0xC2DE96, "import_jumps", "fmodex_Sound_setVariations", jump<library::fmodex_Sound_setVariations>},
    {0xC2DE9C, "import_jumps", "fmodex_Sound_set3DMinMaxDistance", jump<library::fmodex_Sound_set3DMinMaxDistance>},
    {0xC2DEA2, "import_jumps", "fmodex_Sound_getDefaults", jump<library::fmodex_Sound_getDefaults>},
    {0xC2DEA8, "import_jumps", "fmodex_Sound_getMode", jump<library::fmodex_Sound_getMode>},
    {0xC2DEAE, "import_jumps", "fmodex_Sound_getSubSound", jump<library::fmodex_Sound_getSubSound>},
    {0xC2DEB4, "import_jumps", "fmodex_Sound_getNumSubSounds", jump<library::fmodex_Sound_getNumSubSounds>},
    {0xC2DEBA, "import_jumps", "fmodex_Sound_getLength", jump<library::fmodex_Sound_getLength>},
    {0xC2DEC0, "import_jumps", "fmodex_System_createSound", jump<library::fmodex_System_createSound>},
    {0xC2DEC6, "import_jumps", "fmodex_Sound_release", jump<library::fmodex_Sound_release>},
    {0xC2DECC, "import_jumps", "fmodex_Channel_setSpeakerLevels", jump<library::fmodex_Channel_setSpeakerLevels>},
    {0xC2DED2, "import_jumps", "fmodex_System_createStream", jump<library::fmodex_System_createStream>},
    {0xC2DED8, "import_jumps", "fmodex_Sound_getOpenState", jump<library::fmodex_Sound_getOpenState>},
    {0xC2DEDE, "import_jumps", "fmodex_Channel_setPosition", jump<library::fmodex_Channel_setPosition>},
    {0xC2DEE4, "import_jumps", "fmodex_Sound_getFormat", jump<library::fmodex_Sound_getFormat>},
    {0xC2DEEA, "import_jumps", "fmodex_Channel_setPriority", jump<library::fmodex_Channel_setPriority>},
    {0xC2DEF0, "import_jumps", "fmodex_System_getSpeakerMode", jump<library::fmodex_System_getSpeakerMode>},
    {0xC2DEF6, "import_jumps", "fmodex_System_getOutput", jump<library::fmodex_System_getOutput>},
    {0xC2DEFC, "import_jumps", "fmodex_System_getDriver", jump<library::fmodex_System_getDriver>},
    {0xC2DF02, "import_jumps", "fmodex_System_set3DSettings", jump<library::fmodex_System_set3DSettings>},
    {0xC2DF08, "import_jumps", "fmodex_System_setFileSystem", jump<library::fmodex_System_setFileSystem>},
    {0xC2DF0E, "import_jumps", "fmodex_System_setOutput", jump<library::fmodex_System_setOutput>},
    {0xC2DF14, "import_jumps", "fmodex_System_setSpeakerMode", jump<library::fmodex_System_setSpeakerMode>},
    {0xC2DF1A, "import_jumps", "fmodex_System_getDriverCaps", jump<library::fmodex_System_getDriverCaps>},
    {0xC2DF20, "import_jumps", "fmodex_System_getNumDrivers", jump<library::fmodex_System_getNumDrivers>},
    {0xC2DF26, "import_jumps", "fmodex_ChannelGroup_getChannel", jump<library::fmodex_ChannelGroup_getChannel>},
    {0xC2DF2C, "import_jumps", "fmodex_ChannelGroup_getNumChannels", jump<library::fmodex_ChannelGroup_getNumChannels>},
    {0xC2DF32, "import_jumps", "fmodex_ChannelGroup_getGroup", jump<library::fmodex_ChannelGroup_getGroup>},
    {0xC2DF38, "import_jumps", "fmodex_ChannelGroup_getNumGroups", jump<library::fmodex_ChannelGroup_getNumGroups>},
    {0xC2DF3E, "import_jumps", "fmodex_ChannelGroup_addGroup", jump<library::fmodex_ChannelGroup_addGroup>},
    {0xC2DF44, "import_jumps", "fmodex_Channel_set3DAttributes", jump<library::fmodex_Channel_set3DAttributes>},
    {0xC2DF4A, "import_jumps", "fmodex_Channel_setChannelGroup", jump<library::fmodex_Channel_setChannelGroup>},
    {0xC2DF50, "import_jumps", "fmodex_Channel_setMode", jump<library::fmodex_Channel_setMode>},
    {0xC2DF56, "import_jumps", "fmodex_Channel_getMode", jump<library::fmodex_Channel_getMode>},
    {0xC2DF5C, "import_jumps", "fmodex_Channel_set3DMinMaxDistance", jump<library::fmodex_Channel_set3DMinMaxDistance>},
    // fmod_event
    {0xC2DF68, "import_jumps", "fmod_event_EventParameter_getInfo", jump<library::fmod_event_EventParameter_getInfo>},
    {0xC2DF6E, "import_jumps", "fmod_event_EventParameter_getRange", jump<library::fmod_event_EventParameter_getRange>},
    {0xC2DF74, "import_jumps", "fmod_event_Event_getParameterByIndex", jump<library::fmod_event_Event_getParameterByIndex>},
    {0xC2DF7A, "import_jumps", "fmod_event_Event_getNumParameters", jump<library::fmod_event_Event_getNumParameters>},
    {0xC2DF80, "import_jumps", "fmod_event_FMOD_EventSystem_Create", jump<library::fmod_event_FMOD_EventSystem_Create>},
    {0xC2DF86, "import_jumps", "fmod_event_Event_stop", jump<library::fmod_event_Event_stop>},
    {0xC2DF8C, "import_jumps", "fmod_event_EventParameter_keyOff", jump<library::fmod_event_EventParameter_keyOff>},
    {0xC2DF92, "import_jumps", "fmod_event_Event_getParameter", jump<library::fmod_event_Event_getParameter>},
    {0xC2DF98, "import_jumps", "fmod_event_Event_setPaused", jump<library::fmod_event_Event_setPaused>},
    {0xC2DF9E, "import_jumps", "fmod_event_Event_getState", jump<library::fmod_event_Event_getState>},
    {0xC2DFA4, "import_jumps", "fmod_event_Event_start", jump<library::fmod_event_Event_start>},
    {0xC2DFAA, "import_jumps", "fmod_event_EventParameter_setValue", jump<library::fmod_event_EventParameter_setValue>},
    {0xC2DFB0, "import_jumps", "fmod_event_Event_setVolume", jump<library::fmod_event_Event_setVolume>},
    {0xC2DFB6, "import_jumps", "fmod_event_Event_setPitch", jump<library::fmod_event_Event_setPitch>},
    {0xC2DFBC, "import_jumps", "fmod_event_Event_set3DAttributes", jump<library::fmod_event_Event_set3DAttributes>},
    {0xC2DFC2, "import_jumps", "fmod_event_Event_getChannelGroup", jump<library::fmod_event_Event_getChannelGroup>},
    // d3dx9_40
    {0xC2DFCE, "import_jumps", "d3dx9_40_D3DXFloat32To16Array", jump<library::d3dx9_40_D3DXFloat32To16Array>},
    {0xC2DFD4, "import_jumps", "d3dx9_40_D3DXLoadSurfaceFromSurface", jump<library::d3dx9_40_D3DXLoadSurfaceFromSurface>},
    {0xC2DFDA, "import_jumps", "d3dx9_40_D3DXCreateVolumeTextureFromFileInMemory", jump<library::d3dx9_40_D3DXCreateVolumeTextureFromFileInMemory>},
    {0xC2DFE0, "import_jumps", "d3dx9_40_D3DXCreateCubeTextureFromFileInMemory", jump<library::d3dx9_40_D3DXCreateCubeTextureFromFileInMemory>},
    {0xC2DFE6, "import_jumps", "d3dx9_40_D3DXCreateTextureFromFileInMemoryEx", jump<library::d3dx9_40_D3DXCreateTextureFromFileInMemoryEx>},
    {0xC2DFEC, "import_jumps", "d3dx9_40_D3DXGetImageInfoFromFileInMemory", jump<library::d3dx9_40_D3DXGetImageInfoFromFileInMemory>},
    {0xC2DFF2, "import_jumps", "d3dx9_40_D3DXGetShaderConstantTable", jump<library::d3dx9_40_D3DXGetShaderConstantTable>},
    {0xC2DFF8, "import_jumps", "d3dx9_40_D3DXSaveSurfaceToFileA", jump<library::d3dx9_40_D3DXSaveSurfaceToFileA>},
    {0xC2DFFE, "import_jumps", "d3dx9_40_D3DXSaveTextureToFileA", jump<library::d3dx9_40_D3DXSaveTextureToFileA>},
    {0xC2E004, "import_jumps", "d3dx9_40_D3DXDisassembleShader", jump<library::d3dx9_40_D3DXDisassembleShader>},
    {0xC2E00A, "import_jumps", "d3dx9_40_D3DXCompileShader", jump<library::d3dx9_40_D3DXCompileShader>},
    // dinput8
    {0xC2E016, "import_jumps", "dinput8_DirectInput8Create", jump<library::dinput8_DirectInput8Create>},
    // xinput1_3
    {0xC2F166, "import_jumps", "xinput1_3_ordinal_2", jump<library::xinput1_3_ordinal_2>},
    {0xC2F16C, "import_jumps", "xinput1_3_ordinal_3", jump<library::xinput1_3_ordinal_3>},
    {0xC2F172, "import_jumps", "xinput1_3_ordinal_5", jump<library::xinput1_3_ordinal_5>},
    // xlive
    {0xC2F178, "import_jumps", "xlive_ordinal_5", jump<library::xlive_ordinal_5>},
    {0xC2F17E, "import_jumps", "xlive_ordinal_5335", jump<library::xlive_ordinal_5335>},
    {0xC2F19C, "import_jumps", "xlive_ordinal_12", jump<library::xlive_ordinal_12>},
    {0xC2F1A2, "import_jumps", "xlive_ordinal_65", jump<library::xlive_ordinal_65>},
    {0xC2F1A8, "import_jumps", "xlive_ordinal_66", jump<library::xlive_ordinal_66>},
    {0xC2F1AE, "import_jumps", "xlive_ordinal_68", jump<library::xlive_ordinal_68>},
    {0xC2F1B4, "import_jumps", "xlive_ordinal_67", jump<library::xlive_ordinal_67>},
    {0xC2F1BA, "import_jumps", "xlive_ordinal_58", jump<library::xlive_ordinal_58>},
    {0xC2F1C0, "import_jumps", "xlive_ordinal_5005", jump<library::xlive_ordinal_5005>},
    {0xC2F1C6, "import_jumps", "xlive_ordinal_5006", jump<library::xlive_ordinal_5006>},
    {0xC2F1CC, "import_jumps", "xlive_ordinal_5002", jump<library::xlive_ordinal_5002>},
    {0xC2F1D2, "import_jumps", "xlive_ordinal_5030", jump<library::xlive_ordinal_5030>},
    // kernel32
    {0xC2F25C, "import_jumps", "kernel32_RtlUnwind", jump<library::kernel32_RtlUnwind>},
};
const bool installed = ::game::install(rows);
}  // namespace
}  // namespace import_jumps
