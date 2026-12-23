r"""Island life (J8 of docs/proposals/visual_realism_1222.md, 22/12): foliage sway in the wind and colour per palm, in the stock foliage shaders.
  instanced0F3/0T3 .vso   the 3D palms of the foliage (foliagetypes.lua "3D Coconut", terrain/instanced.shfx, one draw for all copies):
                          sway of the copy's vertex round its foot (instanceData.xyz) + the copy's colour (t4, read by the PS)
  instanced0F3/0T3 .pso   the colour of the copy on the albedo (before light and fog)
  instanced6F3/6T3 .vso   their shadow: the same sway (the shadow moves with the palm)
  bush0F3/0T3 .vso        the billboard bushes (bush.shfx): the corners sway round the bush's foot (no colour: the bushes have their own)
  bush6F3/6T3 .vso        their shadow
The functions are sway.hlsli (pasted in: the host compiles each shader as one text); the wind and the clock come in cbFix.g_life, which the host
writes from the island life packet (renderer/src/host_dx11/bsp_r4host_birds.inl). Calm or no packet: g_life = 0, the picture is the stock one.
Input: the stock files of assets\shaders\shaders_sm5; output: this folder, which tools/build/pack_player.py lays over the package's shaders_sm5.
python -B patch_island_life.py [stock shaders_sm5 folder]   (default: "shaders" of local.json + \shaders_sm5)"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..', '..'))
CBFIX = "cbuffer cbFix : register(b1) { float4 g_fix; float4 g_clip[6]; };\n"
CBFIX_LIFE = "cbuffer cbFix : register(b1) { float4 g_fix; float4 g_clip[6]; float4 g_life; };   // island life: g_life (host, bsp_r4host_birds.inl)\n"
# name -> [(anchor line, text after it)]; every anchor must be there exactly once
SWAY = {
    'instanced0': [("    r1.xyzw = v3.xyzx * def4.xxxy + r1.xyzw;\n", "    r1.xyz = il_sway(r1.xyz, v3.xyz, g_life);   // island life: the palm in the wind\n")],
    'instanced6': [("    r0.xyzw = v1.xyzx * def1.xxxy + r0.xyzw;\n", "    r0.xyz = il_sway(r0.xyz, v1.xyz, g_life);   // island life: its shadow moves with it\n")],
    'bush0': [("    r4.xyz = (r0.xxxx * r0.yzww + v0.xyzw).xyz;\n", "    r4.xyz = il_sway(r4.xyz, v0.xyz, g_life);   // island life: the bush in the wind\n")],
    'bush6': [("    r1.xyz = (r0.wwww * r0.xyzw + v0.xyzw).xyz;\n", "    r1.xyz = il_sway(r1.xyz, v0.xyz, g_life);   // island life: its shadow moves with it\n")],
}
TINT_VS = ("    return OUT;\n}", "    OUT.t4 = float4(il_tint(v3.xyz, g_life), 0.0);   // island life: the colour of this palm (the PS reads t4)\n    return OUT;\n}")
TINT_PS = ("    r1.z = exp2((r0.zzzz).x);\n", "    r1.xyz = r1.xyz * (1.0 + IN.t4.xyz);   // island life: the colour of this palm (VS t4; 0 = as painted)\n")

def sub(s, a, b, p, after=True):
    assert s.count(a) == 1, (p, a)
    return s.replace(a, a + b if after else b)

def patch(path, sway):
    name = os.path.basename(path)
    s = open(path, newline='').read(); nl = '\r\n' if '\r\n' in s else '\n'; s = s.replace('\r\n', '\n')
    family = name[:-len('F3.vso.hlsl')]
    if name.endswith('.vso.hlsl'):
        s = sub(s, CBFIX, CBFIX_LIFE + sway, name, after=False)
        for a, b in SWAY[family]: s = sub(s, a, b, name)
        if family == 'instanced0': s = sub(s, TINT_VS[0], TINT_VS[1], name, after=False)
    else:
        s = sub(s, TINT_PS[0], TINT_PS[1], name)
        first = s.index(TINT_PS[1])
        assert s.count(TINT_PS[0]) == 1 and first > 0, name
    out = os.path.join(HERE, name)
    open(out, 'w', newline='').write(s.replace('\n', nl))
    return out

def main():
    stock = sys.argv[1] if len(sys.argv) > 1 else os.path.join(json.load(open(os.path.join(REPO, 'local.json')))['shaders'], 'shaders_sm5')
    sway = open(os.path.join(HERE, 'sway.hlsli'), encoding='utf-8').read().replace('\r\n', '\n')
    sway = ''.join(l for l in sway.splitlines(True) if not l.startswith('//'))   # the code only (its comment is in sway.hlsli)
    sway = "// ---- island life (renderer/shaders/island_life/sway.hlsli)\n" + sway + "// ----\n"
    names = [f + v + '.vso.hlsl' for f in ('instanced0', 'instanced6', 'bush0', 'bush6') for v in ('F3', 'T3')] + ['instanced0F3.pso.hlsl', 'instanced0T3.pso.hlsl']
    for n in names: print('patched', patch(os.path.join(stock, n), sway))

if __name__ == '__main__':
    main()
