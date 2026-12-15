// made by MOD/agents/sub/fn_tools/strip/mkstrip.py: empty bodies for the producer's log, statistics, checks and debug displays (47 functions). Goes into guest64/clean/own.
// Switches: strip.ini (lines for replace.ini), all 0. Each body: result in eax, pops the return address and its arguments.
#include "../replace/clean.h"
namespace{using namespace x32;
template<int N,u32 V> void none(Cpu& c){ c.eax=V; c.esp+=4+N; }
// changed by hand: the destructor 757EA0 frees +0x10 at a normal exit, and the exe's constructor leaves it unset
void metrics_init(Cpu& c){ m32(c.ecx+0x10)=0; c.esp+=4; }
Rep rows[]={
 {0x00427190,"strip_checks","AutoTest_Step",none<4,0>},
 {0x004166E0,"strip_debugui","AvoidZoneDebug_DrawSelectedSegments",none<4,0>},
 {0x00416840,"strip_debugui","AvoidZoneDebug_DrawZoneScreenOutline",none<4,0>},
 {0x004169A0,"strip_debugui","AvoidZoneDebug_DrawZoneArrows",none<4,0>},
 {0x004178B0,"strip_debugui","AvoidZoneGroupDebug_DrawArrows",none<4,0>},
 {0x00417990,"strip_debugui","AvoidZoneGroupDebug_DrawScreenOutline",none<4,0>},
 {0x006FB030,"strip_debugui","ConvexHull_DebugDrawEdges",none<4,0>},
 {0x00724A20,"strip_debugui","GeomMesh_DebugDrawWireframe",none<8,0>},
 {0x00725550,"strip_debugui","GeomMeshComponent_DebugDraw",none<0,0>},
 {0x007906E0,"strip_debugui","Camera_DebugDrawOrbitSector",none<24,0>},
 {0x007A01F0,"strip_debugui","MovCam_DebugDrawVehicleCameras",none<0,0>},
 {0x007B7290,"strip_debugui","BotTaskRocket_DebugDraw",none<0,0>},
 {0x008605C0,"strip_debugui","DebugDraw_AabbWireframe",none<0,0>},
 {0x009A9E10,"strip_debugui","BotTaskDogfight_DebugDraw",none<0,0>},
 {0x009CC8F0,"strip_debugui","BotTaskStrafe_DebugDraw",none<0,0>},
 {0x009D7260,"strip_debugui","ShipAiDebug_DrawBoxLines",none<0,0>},
 {0x009DAA60,"strip_debugui","ShipAiState_DebugDrawNoOp",none<8,0>},
 {0x00A12540,"strip_debugui","AiCommand_MoveTo_DebugDrawStripped",none<0,0>},
 {0x00A12A50,"strip_debugui","AiCommand_RegroupingMove_DebugDrawStripped",none<0,0>},
 {0x00A12CD0,"strip_debugui","AiCommand_MoveToAttack_DebugDrawStripped",none<0,0>},
 {0x00A12EA0,"strip_debugui","AiCommand_CloseAttack_DebugDrawStripped",none<0,0>},
 {0x00A12F90,"strip_debugui","AiCommand_PatrolTo_DebugDrawStripped",none<0,0>},
 {0x00AD72A0,"strip_debugui","FoliageSystem_DebugDraw_Provisional",none<0,0>},
 {0x004C7070,"strip_log","DiagnosticPrintf",none<0,0>},
 {0x00BDE9C0,"strip_log","VFS_LogOpenedResource",none<12,0>},
 {0x00BDEB40,"strip_log","VFS_BuildSuccessfulSearchDiagnostic",none<8,0>},
 {0x00BE3FD0,"strip_log","AllocationStats_LogStartupReport",none<0,0>},
 {0x007524D0,"strip_metrics","MetricsSystem_Init",metrics_init},
 {0x00753570,"strip_metrics","MetricsSystem_SendHardware",none<4,0>},
 {0x00753810,"strip_metrics","MetricsSystem_ReportMissionStart",none<8,0>},
 {0x007556A0,"strip_metrics","MetricsSystem_ReportMissionEnd",none<0,0>},
 {0x00757CE0,"strip_metrics","MetricsSystem_UploadTick",none<4,0>},
 {0x0053C510,"strip_stats","FrameStats_Accumulate",none<0,0>},
 {0x00787AA0,"strip_stats","NetworkPacketStatistics_RecordReceived",none<12,0>},
 {0x00787B00,"strip_stats","NetworkPacketStatistics_RecordSent",none<12,0>},
 {0x0078A430,"strip_stats","NetworkPacketStatistics_FrameUpdate",none<0,0>},
 {0x00B0CCB0,"strip_stats","RenderFrameCounters_PublishAndClear",none<0,0>},
 {0x00B13030,"strip_stats","RenderDiagnostics_SetCommandLabel",none<4,0>},
 {0x00B13510,"strip_stats","RenderDiagnostics_ResetCommandLabel",none<0,0>},
 {0x00B151E0,"strip_stats","SceneRenderer_DrawStatsOverlay",none<0,0>},
 {0x00B16F80,"strip_stats","MaterialDiagnostics_RecordDraw",none<24,0>},
 {0x00B1D910,"strip_stats","RenderCommand_SetDiagnosticName",none<4,0>},
 {0x00BE34D0,"strip_stats","Profiler_EndFrame",none<0,0>},
 {0x00BE3640,"strip_stats","Profiler_BeginCounter",none<4,0>},
 {0x00BE3660,"strip_stats","Profiler_EndCounter",none<4,0>},
 {0x00BE3BF0,"strip_stats","Profiler_DrawOverlay",none<0,0>},
 {0x00C321B0,"strip_stats","Dyn_Profiler_ResetCounterTree",none<0,0>},
};
const bool put=[]{ for(Rep& r:rows) rep_own(&r); return true; }();
}
