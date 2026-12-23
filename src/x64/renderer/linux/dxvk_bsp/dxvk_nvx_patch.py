#!/usr/bin/env python3
# dxvk_nvx_patch.py SRC_DIR : patch a DXVK 3.2.1 source tree so that DXVK-native keeps VK_NVX_binary_import + VK_NVX_image_view_handle when the
# environment has DXVK_NATIVE_NVX=1 (NVIDIA NGX / DLSS through the D3D11-Vulkan interop needs them; stock DXVK-native drops them outside Wine).
# The change of taa 549a58bb2 (lane ~/bsp_ci/agents/taa/dxvk_nvx). Without the variable the device is the one stock DXVK makes. Idempotent.
import sys, pathlib
c = pathlib.Path(sys.argv[1]) / "src" / "dxvk" / "dxvk_device_info.cpp"
C = c.read_text()
if "DXVK_NATIVE_NVX" in C:
    print("already patched"); sys.exit(0)
old = "    if (env::is32BitHostPlatform() || !env::isWineVulkan() || safeMode || !instance.options().enableNvCudaInterop) {\n"
assert C.count(old) == 1, "anchor not unique/missing: the NVX gate"
C = C.replace(old, "    if (env::is32BitHostPlatform() || (!env::isWineVulkan() && env::getEnvVar(\"DXVK_NATIVE_NVX\") != \"1\") || safeMode || !instance.options().enableNvCudaInterop) {"
              "   // BSP: DXVK-native keeps VK_NVX_binary_import / image_view_handle with DXVK_NATIVE_NVX=1 (NGX DLSS through the interop)\n")
c.write_text(C); print("patched", c)
