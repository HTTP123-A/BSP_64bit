AMD FidelityFX Super Resolution 2.2.1 (ffx-fsr2-api), MIT licence (LICENSE.txt), copied unchanged from the SDK release
(GPUOpen-Effects/FidelityFX-FSR2 v2.2.1) for the renderer's own D3D11 backend (host_dx11/temporal/fsr2_dx11.inl).
Only the API core and its HLSL are here; the GLSL / DX12 / Vulkan backends, samples and media are left out.
The passes are compiled by renderer/build.py with fxc cs_5_0 (FFX_HALF 0, SPD without wave operations): see temporal/fsr2_gen.py.
