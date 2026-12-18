# bsp_save: the save files, options.txt and the trainer's json files (include/save_files.h). Static library, x86 and x64.
#   add_subdirectory(src/modules/save) then target_link_libraries(<target> PRIVATE bsp_save)
# save_test32 / save_test64, save_exe32: its tests, see README.md; run by src/entry_x64/tests/save_tests.py
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
set(zlib "${CMAKE_SOURCE_DIR}/thirdparty/zlib")
set(defs WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
set(flags /nologo /W4 /permissive- /utf-8 /EHsc /O2 /Brepro)

add_library(bsp_save STATIC
  src/archive.cpp src/lua_text.cpp src/options_txt.cpp src/flat_json.cpp src/files.cpp src/slots.cpp src/profile.cpp
  "${zlib}/adler32.c" "${zlib}/compress.c" "${zlib}/crc32.c" "${zlib}/deflate.c" "${zlib}/inffast.c" "${zlib}/inflate.c"
  "${zlib}/inftrees.c" "${zlib}/trees.c" "${zlib}/uncompr.c" "${zlib}/zutil.c")
target_include_directories(bsp_save PUBLIC include PRIVATE "${zlib}")
# Z_PREFIX: every zlib name becomes z_..., so it cannot clash with another inflate in the same program
target_compile_definitions(bsp_save PRIVATE Z_PREFIX ${defs})
target_compile_options(bsp_save PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${flags}>" "$<$<COMPILE_LANGUAGE:C>:/nologo;/W3;/O2;/Brepro>")

set(bits 64)
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(bits 32)
  add_executable(save_exe32 tests/save_exe32.cpp)   # against the game's own machine code
  target_compile_options(save_exe32 PRIVATE /arch:SSE2)
  target_link_options(save_exe32 PRIVATE /BASE:0x10000000 /DYNAMICBASE:NO)
  set(exe_test save_exe32)
endif()
add_executable(save_test${bits} tests/save_test.cpp)
foreach(t save_test${bits} ${exe_test})
  target_compile_definitions(${t} PRIVATE ${defs} _CRT_SECURE_NO_WARNINGS)
  target_compile_options(${t} PRIVATE ${flags})
  target_link_options(${t} PRIVATE /Brepro)
  target_link_libraries(${t} PRIVATE bsp_save)
  set_target_properties(${t} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/out/bin/test")
endforeach()
