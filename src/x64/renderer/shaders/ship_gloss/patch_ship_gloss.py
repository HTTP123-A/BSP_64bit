r"""Ship gloss (owner approved 16/12, "Duyet sua shader tau"; prototype stock_ships_1612/shader_proto, findings SHADER_FINDINGS.md).
For the main lit pass of the stock ship shaders: shipvcindexed0F3/0T3 (hull, superstructure) and ship0F3/0T3 (static parts).
- spec power from SpecularMap.G (8..180, exp2(lerp(3, 7.5, G))), energy-normalised; spec added AFTER the albedo multiply (the stock one was tinted by albedo)
- fresnel horizon reflection (fog/horizon colour c37) scaled by spec intensity and gloss
- energy (B10.28, washed-out white mod ships): spec x lerp(0.3, 1, G) so broad lobes stay dim; the added light x (1 - 0.6 albedo luminance)
Input: the stock files from assets\shaders\shaders_sm5; output: this folder, which tools/build/pack_player.py lays over the package's shaders_sm5.
python -B patch_ship_gloss.py <stock .pso.hlsl> [...] (writes the patched file into this folder)"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
def gloss(n, h, view, si):    # the new terms; n = normal, h = half vector, view = the view-vector register, si = spec intensity (specmap.R^2.2)
    return ("    // ship gloss: own specular, added after the albedo multiply\n"
            "    float4 gsm_ = T3.Sample(S3, (v0.xyzw).xy); float gl_ = gsm_.y; float pw_ = exp2(lerp(3.0, 7.5, gl_));\n"
            f"    float nh_ = saturate(dot(({n}).xyz, ({h}).xyz)); float3 vd_ = -dx9_nrm(({view}).xyz); float nv_ = saturate(dot(({n}).xyz, vd_));\n"
            f"    float nl_ = saturate(dot(({n}).xyz, (C[52].xyzw).xyz));\n"
            f"    float3 gspec_ = C[45].xyz * {si} * pow(nh_, pw_) * ((pw_ + 8.0) / 50.0) * saturate(nl_ * 4.0);\n"
            "    gspec_ *= lerp(0.3, 1.0, gl_);   // a broad lobe (low G) carries less light at every point\n"
            "    float fr_ = 0.04 + 0.96 * pow(1.0 - nv_, 5.0);\n"
            f"    float3 genv_ = C[37].xyz * fr_ * {si} * gl_ * 0.6;\n")
def sub(s, a, b, p):
    assert s.count(a) == 1, (p, a); return s.replace(a, b)
for p in sys.argv[1:]:
    s = open(p, newline='').read(); nl = '\r\n' if '\r\n' in s else '\n'; s = s.replace('\r\n', '\n')
    if os.path.basename(p).startswith('shipvcindexed'):     # normal r6, half vector r5, view v3.yzww, spec intensity r2.x, shadow r4.x, light map r1.w
        a = "    r0.w = (r2.xxxx * r3.xxxx).w;\n"; s = sub(s, a, a + gloss('r6.xyzw', 'r5.xyzw', 'v3.yzww', 'r2.x'), p)
        s = sub(s, "    r1.xyz = (r3.xyzw * r4.xxxx + r1.xyzw).xyz;\n", "    // ship gloss: stock spec (tinted by albedo) removed here\n", p)
        a = "    r1.w = (saturate(r0.wwww)).w;\n"; s = sub(s, a, a + "    float glm_ = r1.w;\n", p)
        a = "    r0.xyz = (r0.xyzw * r1.xyzw).xyz;\n"; s = sub(s, a, "    float galb_ = 1.0 - 0.6 * saturate(dot((r0.xyzw).xyz, float3(0.299, 0.587, 0.114)));   // bright paint: less added light (no wash-out)\n" + a + "    r0.xyz += (gspec_ * r4.x + genv_ * (0.35 + 0.65 * glm_)) * galb_;\n", p)
    else:                                                    # ship: normal r4, half vector r6, view v2.yzww, spec intensity r0.x, shadow r1.x, light map r0.y
        a = "    r0.x = (r0.xxxx * r2.wwww).x;\n"; s = sub(s, a, gloss('r4.xyzw', 'r6.xyzw', 'v2.yzww', 'r0.x') + a, p)
        s = sub(s, "    r0.xyz = (r0.xzww * r1.xxxx + r1.yzww).xyz;\n", "    float gsh_ = r1.x;\n    // ship gloss: stock spec (tinted by albedo) removed here\n    r0.xyz = (r1.yzww).xyz;\n", p)
        a = "    r0.y = (saturate(r0.wwww)).y;\n"; s = sub(s, a, a + "    float glm_ = r0.y;\n", p)
        a = "    r0.xyz = (r3.xyzw * r0.xyzw).xyz;\n"; s = sub(s, a, "    float galb_ = 1.0 - 0.6 * saturate(dot((r3.xyzw).xyz, float3(0.299, 0.587, 0.114)));   // bright paint: less added light (no wash-out)\n" + a + "    r0.xyz += (gspec_ * gsh_ + genv_ * (0.35 + 0.65 * glm_)) * galb_;\n", p)
    out = os.path.join(HERE, os.path.basename(p)); open(out, 'w', newline='').write(s.replace('\n', nl)); print('patched', out)
