#!/bin/bash
# temporal_test_linux.sh X64_PARENT GEN DXVK_INCLUDE LIBDIR [OUT] : tests/temporal_test.cpp with g++ on DXVK-native and the machine's NVIDIA / AMD card (no game, hidden Xvfb)
#   X64_PARENT = folder that holds x64/ (this tree's src); GEN = the generated shader headers (temporal/, fsr2/; made on Windows by renderer/build.py or temporal_test.py)
#   DXVK_INCLUDE = DXVK-native's include folder; LIBDIR = folder with libdxvk_d3d11.so.0 + libdxvk_dxgi.so.0 (a package's lib/)     exit 0 = PASS
S=${1:?src}; G=${2:?gen}; I=${3:?dxvk include}; L=$(cd "${4:?lib dir}" && pwd); O=${5:-$(mktemp -d)}; R=$S/x64/renderer; mkdir -p "$O"
g++ -std=c++17 -O1 -w -include $R/linux/win_shim.h -I$R/src/host_dx11 -I$R/linux -I$I -I$R/src -I$S -I$G $R/tests/temporal_test.cpp -o $O/temporal_test $L/libdxvk_d3d11.so.0 $L/libdxvk_dxgi.so.0 \
    -l:libSDL2-2.0.so.0 -Wl,--allow-shlib-undefined -ldl -lpthread || { echo "temporal_test_linux: BUILD FAILED"; exit 1; }
ICD=$(ls /usr/share/vulkan/icd.d/nvidia_icd.json 2>/dev/null | head -1)
env -u DISPLAY LD_LIBRARY_PATH=$L ${ICD:+VK_ICD_FILENAMES=$ICD} SDL_VIDEODRIVER=x11 DXVK_WSI_DRIVER=SDL2 DXVK_LOG_LEVEL=none timeout 120 xvfb-run -a -n 200 stdbuf -o0 $O/temporal_test
