# bsp_r4host.exe (x64): draws the game with Direct3D 11. The DLL sends the draw calls through shared memory.
bsp_plain_flags()
set(gen "${CMAKE_CURRENT_BINARY_DIR}/gen/ocean_v5")
file(MAKE_DIRECTORY "${gen}")
find_program(FXC fxc REQUIRED)   # shader compiler of the Windows SDK
add_custom_command(OUTPUT "${gen}/v5_ocean_ps.h" "${gen}/v5_ocean_cs.h"
  COMMAND ${FXC} /nologo /T ps_5_0 /O3 /E PS_OceanV5 /Vn g_psOceanV5 /Fh "${gen}/v5_ocean_ps.h" "${CMAKE_CURRENT_SOURCE_DIR}/ocean_v5/ocean_v5_game.hlsl"
  COMMAND ${FXC} /nologo /T cs_5_0 /O3 /E CS_SurfaceV5 /Vn g_csSurfaceV5 /Fh "${gen}/v5_ocean_cs.h" "${CMAKE_CURRENT_SOURCE_DIR}/ocean_v5/ocean_v5_game.hlsl"
  DEPENDS ocean_v5/ocean_v5_game.hlsl VERBATIM)
set(flags /nologo /Brepro /O2 /EHsc /std:c++17 /W3 /utf-8)
set(inc "${BSP_SRC}" "${BSP_SRC}/modules/ocean/include" "${CMAKE_CURRENT_BINARY_DIR}/gen")
set(defs)
if(BSP_DEV_ANALYSIS)
  file(TO_NATIVE_PATH "${BSP_DEV_ANALYSIS}" dev)
  string(REPLACE "\\" "\\\\" dev "${dev}")
  set(defs "BSP_DEV_ANALYSIS=L\"${dev}\"")
endif()

add_executable(bsp_r4host bsp_r4host.cpp "${gen}/v5_ocean_ps.h" "${gen}/v5_ocean_cs.h")
target_include_directories(bsp_r4host PRIVATE ${inc})
target_compile_options(bsp_r4host PRIVATE ${flags})
target_compile_definitions(bsp_r4host PRIVATE ${defs})
add_dependencies(bsp_r4host bspocean)
target_link_options(bsp_r4host PRIVATE /Brepro /DELAYLOAD:d3d11.dll /DELAYLOAD:D3DCOMPILER_47.dll "/LIBPATH:$<TARGET_FILE_DIR:bspocean>")

# the same program as a library: BSP.exe runs it on a thread (mode s2). Who links it: bspocean_s.lib folder + the two /DELAYLOAD
add_library(bsp_r4ring STATIC bsp_r4host.cpp "${gen}/v5_ocean_ps.h" "${gen}/v5_ocean_cs.h")
target_include_directories(bsp_r4ring PRIVATE ${inc})
target_compile_options(bsp_r4ring PRIVATE ${flags} /MT)
target_compile_definitions(bsp_r4ring PRIVATE BSP_R4_RINGLIB ${defs})
set_target_properties(bsp_r4ring PROPERTIES STATIC_LIBRARY_OPTIONS "/nologo;/Brepro")
add_dependencies(bsp_r4ring bspocean)
target_link_options(bsp_r4ring INTERFACE /DELAYLOAD:d3d11.dll /DELAYLOAD:D3DCOMPILER_47.dll "/LIBPATH:$<TARGET_FILE_DIR:bspocean>")

# lib/bsp_r4lib.h: the same renderer inside one 64-bit program (guest64 builds it with BSP_R4_LIB)
