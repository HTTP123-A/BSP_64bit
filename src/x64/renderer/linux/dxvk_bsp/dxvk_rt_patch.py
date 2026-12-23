#!/usr/bin/env python3
# (copy of rt_vk src/x64/renderer/rt_vk/dxvk_rt_patch.py, 22.12, adopted by the Linux build: dxvk_bsp_build.sh applies it)
# dxvk_rt_patch.py SRC_DIR : patch a DXVK 3.2.1 source tree so that its VkDevice can ALSO enable the Vulkan ray-query extensions
# (VK_KHR_acceleration_structure + VK_KHR_ray_query + VK_KHR_deferred_host_operations), which BSP's RT side path (rt_vk.cpp) records
# commands with on DXVK's own device/queue (IDXGIVkInteropDevice). D3D11 itself never uses them.
#   Gate: the extensions are only enabled when the environment has DXVK_BSP_RT=1 (the game sets it before creating the device when the
#   menu option rt != off). Without it the patched DXVK creates exactly the device stock DXVK creates (rt=off byte-identical check).
# Idempotent: a tree that is already patched is left alone.
import sys, pathlib
src = pathlib.Path(sys.argv[1]) / "src" / "dxvk"
h, c = src / "dxvk_device_info.h", src / "dxvk_device_info.cpp"
H, C = h.read_text(), c.read_text()
if "khrAccelerationStructure" in H:
    print("already patched"); sys.exit(0)

def sub(text, old, new, what):
    assert text.count(old) == 1, f"anchor not unique/missing: {what}"
    return text.replace(old, new)

# features struct: next to khrPipelineLibrary (a VkBool32 member, same mechanism for khrDeferredHostOperations)
H = sub(H, "    VkBool32                                                  khrPipelineLibrary              = VK_FALSE;\n",
        "    VkPhysicalDeviceAccelerationStructureFeaturesKHR          khrAccelerationStructure        = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR };\n"
        "    VkBool32                                                  khrDeferredHostOperations       = VK_FALSE;\n"
        "    VkBool32                                                  khrPipelineLibrary              = VK_FALSE;\n"
        "    VkPhysicalDeviceRayQueryFeaturesKHR                       khrRayQuery                     = { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR };\n", "features")
H = sub(H, "    VkExtensionProperties khrPipelineLibrary                = vk::makeExtension(VK_KHR_PIPELINE_LIBRARY_EXTENSION_NAME);\n",
        "    VkExtensionProperties khrAccelerationStructure          = vk::makeExtension(VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME);\n"
        "    VkExtensionProperties khrDeferredHostOperations         = vk::makeExtension(VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME);\n"
        "    VkExtensionProperties khrPipelineLibrary                = vk::makeExtension(VK_KHR_PIPELINE_LIBRARY_EXTENSION_NAME);\n"
        "    VkExtensionProperties khrRayQuery                       = vk::makeExtension(VK_KHR_RAY_QUERY_EXTENSION_NAME);\n", "extensions")
C = sub(C, "    HANDLE_EXT(khrPipelineLibrary);                \\\n",
        "    HANDLE_EXT(khrAccelerationStructure);          \\\n"
        "    HANDLE_EXT(khrDeferredHostOperations);         \\\n"
        "    HANDLE_EXT(khrPipelineLibrary);                \\\n"
        "    HANDLE_EXT(khrRayQuery);                       \\\n", "handle list")
C = sub(C, "      ENABLE_EXT(khrPipelineLibrary, false),\n",
        "      ENABLE_EXT(khrPipelineLibrary, false),\n\n"
        "      /* BSP: ray queries for the RT side path (IDXGIVkInteropDevice), only with DXVK_BSP_RT=1 */\n"
        "      ENABLE_EXT(khrDeferredHostOperations, false),\n"
        "      ENABLE_EXT_FEATURE(khrAccelerationStructure, accelerationStructure, false),\n"
        "      ENABLE_EXT_FEATURE(khrRayQuery, rayQuery, false),\n", "enable list")
C = sub(C, "    // Disable debug extensions if hang debugging is disabled\n",
        "    // BSP: the ray-query extensions only when the game asks for them (DXVK_BSP_RT=1), all three or none\n"
        "    { const char* rt = std::getenv(\"DXVK_BSP_RT\");\n"
        "      bool want = rt && rt[0] == '1';\n"
        "      bool all = m_featuresSupported.khrAccelerationStructure.accelerationStructure && m_featuresSupported.khrRayQuery.rayQuery\n"
        "              && m_featuresSupported.khrDeferredHostOperations;\n"
        "      if (!want || !all) {\n"
        "        m_featuresSupported.khrAccelerationStructure.accelerationStructure = VK_FALSE;\n"
        "        m_featuresSupported.khrRayQuery.rayQuery = VK_FALSE;\n"
        "        m_featuresSupported.khrDeferredHostOperations = VK_FALSE;\n"
        "      }\n"
        "      // never the optional sub-features (capture/replay, indirect build, host commands)\n"
        "      m_featuresSupported.khrAccelerationStructure.accelerationStructureCaptureReplay = VK_FALSE;\n"
        "      m_featuresSupported.khrAccelerationStructure.accelerationStructureIndirectBuild = VK_FALSE;\n"
        "      m_featuresSupported.khrAccelerationStructure.accelerationStructureHostCommands = VK_FALSE;\n"
        "      m_featuresSupported.khrAccelerationStructure.descriptorBindingAccelerationStructureUpdateAfterBind = VK_FALSE;\n"
        "      if (want) Logger::info(str::format(\"BSP RT: ray query extensions \", all ? \"enabled\" : \"NOT supported\"));\n"
        "      if (want && all) setenv(\"DXVK_BSP_RT_ON\", \"1\", 1);   // rt_vk.cpp's availability check reads this marker\n"
        "    }\n\n"
        "    // Disable debug extensions if hang debugging is disabled\n", "gate")
if "#include <cstdlib>" not in C:
    C = "#include <cstdlib>\n" + C
h.write_text(H); c.write_text(C)
print("patched", h, c)
