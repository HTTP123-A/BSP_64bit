using System;
using System.Collections.Generic;
using System.Text;

// Bullet-hole decals ("planedamage" subsets) of the stock planes, put back on the rebuilt skins.
public static class Damage {
    static Chunk Mesh(Chunk f, out int res) { return PlaneCtrl.Skin(f, out res); }
    static List<Chunk> Kids(Chunk m, string n) { var r = new List<Chunk>(); foreach (var k in m.Kids) if (k.Name == n) r.Add(k); return r; }
    public static bool IsDamage(Chunk sub) { return Encoding.GetEncoding(28591).GetString(sub.Raw).IndexOf("planedamage", StringComparison.OrdinalIgnoreCase) >= 0; }
    // LODPhases: int n, n x (float vmin, float vmax, int firstSubset, int lastSubset)
    public static List<float[]> Lods(Chunk m) { var r = m.Kid("LODPhases").Raw; int n = BitConverter.ToInt32(r, 0); var l = new List<float[]>(); for (int i = 0; i < n; i++) l.Add(new float[] { BitConverter.ToSingle(r, 4 + 16 * i), BitConverter.ToSingle(r, 8 + 16 * i), BitConverter.ToInt32(r, 12 + 16 * i), BitConverter.ToInt32(r, 16 + 16 * i) }); return l; }
    static string LodText(Chunk m) { var r = m.Kid("LODPhases").Raw; if (r.Length != 4 + 16 * BitConverter.ToInt32(r, 0)) return "LODPhases length " + r.Length + " unexpected"; var parts = new List<string>(); foreach (var q in Lods(m)) parts.Add(string.Format("{0:F3}..{1:F3} s{2}-{3}", q[0], q[1], (int)q[2], (int)q[3])); return string.Join(" | ", parts.ToArray()); }
    static int LodOf(List<float[]> l, int s) { for (int i = 0; i < l.Count; i++) if (s >= l[i][2] && s <= l[i][3]) return i; return -1; }
    // check that the stock decals still exist unchanged in the rebuilt file
    public static string Info(string stock, string cur) { var sb = new StringBuilder(); int r0, r1; var a = Mesh(Chunk.Load(stock), out r0); var b = Mesh(Chunk.Load(cur), out r1);
        sb.AppendLine(" stock LOD: " + LodText(a)); sb.AppendLine(" cur   LOD: " + LodText(b));
        var sa = Kids(a, "Subset"); var la = Lods(a); var va = Kids(a, "VertexStream"); var vb = Kids(b, "VertexStream"); var ia = a.Kid("Indices").Raw; var ib = b.Kid("Indices").Raw;
        sb.AppendFormat(" index type stock {0} cur {1}\n", BitConverter.ToInt32(ia, 4), BitConverter.ToInt32(ib, 4));
        for (int i = 0; i < sa.Count; i++) { if (!IsDamage(sa[i])) continue; var s = Compact.Parse(sa[i]); bool sameVs = s.Stream < vb.Count && Same(va[s.Stream].Raw, vb[s.Stream].Raw);
            int w = BitConverter.ToInt32(ia, 4) == 102 ? 4 : 2; bool sameIx = BitConverter.ToInt32(ia, 4) == BitConverter.ToInt32(ib, 4) && ib.Length >= 8 + w * (s.I0 + 3 * s.T); if (sameIx) for (int k = 8 + w * s.I0; k < 8 + w * (s.I0 + 3 * s.T); k++) if (ia[k] != ib[k]) { sameIx = false; break; }
            sb.AppendFormat(" stock subset {0} (LOD {1}): stream {2} V0 {3} VC {4} I0 {5} T {6} | stream same {7} indices same {8}\n", i, LodOf(la, i), s.Stream, s.V0, s.VC, s.I0, s.T, sameVs, sameIx); }
        return sb.ToString(); }
    // distance of decal vertices (cur file, cur hierarchy) to the new skin (subset 0 of cur): along the decal normal, signed (+ = outside)
    public static string Measure(string stock, string cur) { int r0, r1; var a = Mesh(Chunk.Load(stock), out r0); var f = Chunk.Load(cur); var H = f.Kid("Hierarchy").Kids; var b = Mesh(f, out r1);
        var skin = PlaneCtrl.Load(b, H, 0); var sa = Kids(a, "Subset"); var sb = new StringBuilder();
        for (int i = 0; i < sa.Count; i++) { if (!IsDamage(sa[i])) continue; var s = Compact.Parse(sa[i]); var d = PlaneCtrl.Load(b, H, 0); d = LoadStream(b, H, s.Stream);
            var dist = new List<float>(); var used = new HashSet<int>(); var ix = b.Kid("Indices").Raw; bool w32 = BitConverter.ToInt32(ix, 4) == 102; for (int k = 0; k < 3 * s.T; k++) used.Add(w32 ? BitConverter.ToInt32(ix, 8 + 4 * (s.I0 + k)) : BitConverter.ToUInt16(ix, 8 + 2 * (s.I0 + k)));
            var bones = new Dictionary<int, int>();
            foreach (int v in used) { float px = d.P[3 * v], py = d.P[3 * v + 1], pz = d.P[3 * v + 2]; if (!bones.ContainsKey(d.Bone[v])) bones[d.Bone[v]] = 0; bones[d.Bone[v]]++; float best = 1e9f, sg = 1;
                for (int t = 0; t < skin.Tri.Count; t += 3) { float dd; float sgn; Closest(skin, t, px, py, pz, out dd, out sgn); if (dd < best) { best = dd; sg = sgn; } } dist.Add(best * sg); }
            dist.Sort(); Func<double, float> pc = q => dist[(int)Math.Min(dist.Count - 1, q * dist.Count)];
            sb.AppendFormat(" subset {0}: {1} verts, signed dist p5 {2:F3} p25 {3:F3} p50 {4:F3} p75 {5:F3} p95 {6:F3} max|{7:F3}| ; bones {8}\n", i, dist.Count, pc(0.05), pc(0.25), pc(0.5), pc(0.75), pc(0.95), Math.Max(-dist[0], dist[dist.Count - 1]), BonesText(bones)); }
        return sb.ToString(); }
    static bool Same(byte[] a, byte[] b) { if (a.Length != b.Length) return false; for (int i = 0; i < a.Length; i++) if (a[i] != b[i]) return false; return true; }
    static string BonesText(Dictionary<int, int> d) { var p = new List<string>(); foreach (var kv in d) p.Add(kv.Key + "x" + kv.Value); return string.Join(",", p.ToArray()); }
    static float F(byte[] v, int o) { return BitConverter.ToSingle(v, o); }
    static void W(byte[] v, int o, float x) { Array.Copy(BitConverter.GetBytes(x), 0, v, o, 4); }
    static float[] Inv(float[] w) { var r = new float[16]; for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) r[4 * i + j] = w[4 * j + i]; for (int j = 0; j < 3; j++) r[12 + j] = -(w[12] * r[j] + w[13] * r[4 + j] + w[14] * r[8 + j]); r[15] = 1; return r; }
    // put the stock decal subsets back. A = stock LOD0 decal (new LODs 0,1), B = stock LOD1 decal (new LODs 2,3).
    // Decal vertices are snapped to the new skin of the LOD they are drawn with (+ offset along the skin normal) and bound to the skin's bone there.
    public static string Restore(string stock, string cur, string outp, float offA, float offB) {
        var sb = new StringBuilder(); int r0, r1; var a = Mesh(Chunk.Load(stock), out r0); var f = Chunk.Load(cur); var H = f.Kid("Hierarchy").Kids; var m = Mesh(f, out r1);
        var sa = Kids(a, "Subset"); var la = Lods(a); var dec = new List<Chunk>[2] { new List<Chunk>(), new List<Chunk>() };
        for (int i = 0; i < sa.Count; i++) if (IsDamage(sa[i])) { int l = LodOf(la, i); if (l < 0 || l > 1) throw new Exception("decal subset " + i + " in LOD " + l); if (sa[i].Kids != null) throw new Exception("subset has kids"); dec[l].Add(new Chunk { Name = "Subset", Raw = (byte[])sa[i].Raw.Clone(), Head = sa[i].Head == null ? null : (byte[])sa[i].Head.Clone() }); }
        if (dec[0].Count == 0) return "no decals in stock";
        var subs = Kids(m, "Subset"); foreach (var s in subs) if (IsDamage(s)) return "already has decals, kept";
        var lb = Lods(m); int skinStream = Compact.Parse(subs[0]).Stream;
        // new subset order: per LOD, its subsets; decals right after the first skin subset of the LOD
        var order = new List<Chunk>(); var nl = new List<float[]>(); var skinOfLod = new int[lb.Count]; var decalIdx = new List<int>[lb.Count];
        for (int k = 0; k < lb.Count; k++) { int first = order.Count; skinOfLod[k] = -1; decalIdx[k] = new List<int>(); var src = dec[k < 2 || dec[1].Count == 0 ? 0 : 1];
            for (int s = (int)lb[k][2]; s <= (int)lb[k][3]; s++) { order.Add(subs[s]); if (skinOfLod[k] < 0 && Compact.Parse(subs[s]).Stream == skinStream) { skinOfLod[k] = order.Count - 1; foreach (var d in src) { decalIdx[k].Add(order.Count); order.Add(d); } } }
            if (skinOfLod[k] < 0) throw new Exception("LOD " + k + " has no skin subset");
            nl.Add(new float[] { lb[k][0], lb[k][1], first, order.Count - 1 }); }
        int pos = m.Kids.IndexOf(subs[0]); foreach (var s in subs) m.Kids.Remove(s); m.Kids.InsertRange(pos, order);
        var lr = new byte[4 + 16 * nl.Count]; Array.Copy(BitConverter.GetBytes(nl.Count), lr, 4); for (int k = 0; k < nl.Count; k++) { W(lr, 4 + 16 * k, nl[k][0]); W(lr, 8 + 16 * k, nl[k][1]); Array.Copy(BitConverter.GetBytes((int)nl[k][2]), 0, lr, 12 + 16 * k, 4); Array.Copy(BitConverter.GetBytes((int)nl[k][3]), 0, lr, 16 + 16 * k, 4); } m.Kid("LODPhases").Raw = lr;
        // snap: set A to the LOD0 skin, set B to the LOD2 skin (or LOD0 if fewer LODs)
        var vsl = Kids(m, "VertexStream"); var cds = Kids(m, "CompressedVertexFormatData"); var bi = PlaneCtrl.BoneItems(m, H);
        var plan = new List<KeyValuePair<int, int>>(); plan.Add(new KeyValuePair<int, int>(decalIdx[0][0], skinOfLod[0])); if (dec[1].Count > 0 && lb.Count > 2) plan.Add(new KeyValuePair<int, int>(decalIdx[2][0], skinOfLod[2]));
        var done = new HashSet<string>();
        for (int pi = 0; pi < plan.Count; pi++) { float off = pi == 0 ? offA : offB; var dsub = Compact.Parse(m.Kids[m.Kids.IndexOf(order[plan[pi].Key])]); var skin = PlaneCtrl.Load(m, H, plan[pi].Value); var d = PlaneCtrl.Load(m, H, plan[pi].Key);
            var ix = m.Kid("Indices").Raw; var used = new SortedSet<int>(); for (int k = 0; k < 3 * dsub.T; k++) used.Add(BitConverter.ToUInt16(ix, 8 + 2 * (dsub.I0 + k)));
            var v = vsl[dsub.Stream].Raw; var cd = cds[dsub.Stream].Raw; int fo = d.Fo, st = d.Stride; var newP = new Dictionary<int, float[]>(); var newN = new Dictionary<int, float[]>(); var newB = new Dictionary<int, int>(); var dist = new List<float>();
            // grid over skin triangles for speed
            float cell = 0.5f; var grid = new Dictionary<long, List<int>>(); Func<int, int, int, long> key = (x, y, z) => ((long)(x + 1000) * 4000 + (y + 1000)) * 4000 + (z + 1000);
            for (int t = 0; t < skin.Tri.Count; t += 3) { float[] lo = { 1e9f, 1e9f, 1e9f }, hi = { -1e9f, -1e9f, -1e9f }; for (int c = 0; c < 3; c++) for (int e = 0; e < 3; e++) { float x = skin.P[3 * skin.Tri[t + c] + e]; lo[e] = Math.Min(lo[e], x); hi[e] = Math.Max(hi[e], x); }
                for (int gx = (int)Math.Floor(lo[0] / cell); gx <= (int)Math.Floor(hi[0] / cell); gx++) for (int gy = (int)Math.Floor(lo[1] / cell); gy <= (int)Math.Floor(hi[1] / cell); gy++) for (int gz = (int)Math.Floor(lo[2] / cell); gz <= (int)Math.Floor(hi[2] / cell); gz++) { long kk = key(gx, gy, gz); List<int> li; if (!grid.TryGetValue(kk, out li)) grid[kk] = li = new List<int>(); li.Add(t); } }
            foreach (int vi in used) { if (!done.Add(dsub.Stream + ":" + vi)) continue; float px = d.P[3 * vi], py = d.P[3 * vi + 1], pz = d.P[3 * vi + 2]; double best = 1e18; int bt = -1; double bqx = 0, bqy = 0, bqz = 0;
                for (int ring = 0; ring < 6 && (bt < 0 || Math.Sqrt(best) > ring * cell); ring++) { int cx = (int)Math.Floor(px / cell), cy = (int)Math.Floor(py / cell), cz = (int)Math.Floor(pz / cell);
                    for (int gx = cx - ring; gx <= cx + ring; gx++) for (int gy = cy - ring; gy <= cy + ring; gy++) for (int gz = cz - ring; gz <= cz + ring; gz++) { if (Math.Max(Math.Abs(gx - cx), Math.Max(Math.Abs(gy - cy), Math.Abs(gz - cz))) != ring) continue; List<int> li; if (!grid.TryGetValue(key(gx, gy, gz), out li)) continue;
                        foreach (int t in li) { int i0 = skin.Tri[t], i1 = skin.Tri[t + 1], i2 = skin.Tri[t + 2]; double qx, qy, qz; ClosestPt(px, py, pz, skin.P[3 * i0], skin.P[3 * i0 + 1], skin.P[3 * i0 + 2], skin.P[3 * i1], skin.P[3 * i1 + 1], skin.P[3 * i1 + 2], skin.P[3 * i2], skin.P[3 * i2 + 1], skin.P[3 * i2 + 2], out qx, out qy, out qz);
                            double dd = (px - qx) * (px - qx) + (py - qy) * (py - qy) + (pz - qz) * (pz - qz); if (dd < best) { best = dd; bt = t; bqx = qx; bqy = qy; bqz = qz; } } } }
                if (bt < 0) throw new Exception("no skin near decal vertex " + vi);
                int j0 = skin.Tri[bt], j1 = skin.Tri[bt + 1], j2 = skin.Tri[bt + 2];
                double ux = skin.P[3 * j1] - skin.P[3 * j0], uy = skin.P[3 * j1 + 1] - skin.P[3 * j0 + 1], uz = skin.P[3 * j1 + 2] - skin.P[3 * j0 + 2], wx = skin.P[3 * j2] - skin.P[3 * j0], wy = skin.P[3 * j2 + 1] - skin.P[3 * j0 + 1], wz = skin.P[3 * j2 + 2] - skin.P[3 * j0 + 2];
                double nx = uy * wz - uz * wy, ny = uz * wx - ux * wz, nz = ux * wy - uy * wx; double ax = 0, ay = 0, az = 0; foreach (int j in new[] { j0, j1, j2 }) { ax += skin.Nrm[3 * j]; ay += skin.Nrm[3 * j + 1]; az += skin.Nrm[3 * j + 2]; }
                if (nx * ax + ny * ay + nz * az < 0) { nx = -nx; ny = -ny; nz = -nz; } double nl2 = Math.Sqrt(nx * nx + ny * ny + nz * nz); if (nl2 < 1e-12) { nx = ax; ny = ay; nz = az; nl2 = Math.Sqrt(nx * nx + ny * ny + nz * nz); } nx /= nl2; ny /= nl2; nz /= nl2;
                double al = Math.Sqrt(ax * ax + ay * ay + az * az); if (al < 1e-9) { ax = nx; ay = ny; az = nz; } else { ax /= al; ay /= al; az /= al; }
                // bone: the skin vertex of the triangle nearest to the snapped point
                int nbv = j0; double bd = 1e18; foreach (int j in new[] { j0, j1, j2 }) { double dd = Math.Pow(skin.P[3 * j] - bqx, 2) + Math.Pow(skin.P[3 * j + 1] - bqy, 2) + Math.Pow(skin.P[3 * j + 2] - bqz, 2); if (dd < bd) { bd = dd; nbv = j; } }
                int nb = skin.Bone[nbv]; var wm = (nb >= 0 && nb < bi.Count && bi[nb] >= 0) ? PlaneCtrl.World(H, bi[nb]) : new float[] { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 }; var iw = Inv(wm);
                double gx2 = bqx + nx * off, gy2 = bqy + ny * off, gz2 = bqz + nz * off;
                newP[vi] = new[] { (float)(gx2 * iw[0] + gy2 * iw[4] + gz2 * iw[8] + iw[12]), (float)(gx2 * iw[1] + gy2 * iw[5] + gz2 * iw[9] + iw[13]), (float)(gx2 * iw[2] + gy2 * iw[6] + gz2 * iw[10] + iw[14]) };
                newN[vi] = new[] { (float)(ax * iw[0] + ay * iw[4] + az * iw[8]), (float)(ax * iw[1] + ay * iw[5] + az * iw[9]), (float)(ax * iw[2] + ay * iw[6] + az * iw[10]) }; newB[vi] = nb; dist.Add((float)Math.Sqrt(best)); }
            // re-encode: widen the packing range if needed
            int n = BitConverter.ToInt32(v, 0); var P = new float[3 * n]; for (int i = 0; i < n; i++) for (int e = 0; e < 3; e++) P[3 * i + e] = BitConverter.ToInt16(v, fo + st * i + 2 * e) / 32767f * F(cd, 4 * e) + F(cd, 16 + 4 * e);
            foreach (var kv in newP) for (int e = 0; e < 3; e++) P[3 * kv.Key + e] = kv.Value[e];
            var lo2 = new float[3]; var hi2 = new float[3]; bool grow = false; for (int e = 0; e < 3; e++) { lo2[e] = F(cd, 16 + 4 * e) - F(cd, 4 * e); hi2[e] = F(cd, 16 + 4 * e) + F(cd, 4 * e); }
            foreach (var kv in newP) for (int e = 0; e < 3; e++) { if (kv.Value[e] < lo2[e]) { lo2[e] = kv.Value[e]; grow = true; } if (kv.Value[e] > hi2[e]) { hi2[e] = kv.Value[e]; grow = true; } }
            if (grow) for (int e = 0; e < 3; e++) { float c = (lo2[e] + hi2[e]) / 2, h = (hi2[e] - lo2[e]) / 2 * 1.0005f; W(cd, 4 * e, h); W(cd, 16 + 4 * e, c); }
            for (int i = 0; i < n; i++) { if (!grow && !newP.ContainsKey(i)) continue; for (int e = 0; e < 3; e++) { double q = Math.Round((P[3 * i + e] - F(cd, 16 + 4 * e)) / F(cd, 4 * e) * 32767); if (q > 32767 || q < -32767) throw new Exception("pack overflow"); Array.Copy(BitConverter.GetBytes((short)q), 0, v, fo + st * i + 2 * e, 2); } }
            bool nOut = false; foreach (var kv in newN) for (int e = 0; e < 3; e++) { double q = Math.Round((kv.Value[e] - F(cd, 48 + 4 * e)) / F(cd, 32 + 4 * e) * 255); if (q < 0 || q > 255) nOut = true; }
            if (nOut) { var N = new float[3 * n]; for (int i = 0; i < n; i++) for (int e = 0; e < 3; e++) N[3 * i + e] = v[fo + st * i + 8 + e] / 255f * F(cd, 32 + 4 * e) + F(cd, 48 + 4 * e);
                for (int e = 0; e < 3; e++) { W(cd, 32 + 4 * e, 2f); W(cd, 48 + 4 * e, -1f); }
                for (int i = 0; i < n; i++) for (int e = 0; e < 3; e++) v[fo + st * i + 8 + e] = (byte)Math.Max(0, Math.Min(255, Math.Round((N[3 * i + e] + 1) / 2 * 255))); sb.Append(" (normal range widened to -1..1)"); }
            int clamped = 0; foreach (var kv in newN) { int p = fo + st * kv.Key; for (int e = 0; e < 3; e++) { double q = Math.Round((kv.Value[e] - F(cd, 48 + 4 * e)) / F(cd, 32 + 4 * e) * 255); if (q < 0 || q > 255) clamped++; v[p + 8 + e] = (byte)Math.Max(0, Math.Min(255, q)); } W(v, p + st - 4, (float)newB[kv.Key]); }
            dist.Sort(); var bc = new Dictionary<int, int>(); foreach (var kv in newB) { if (!bc.ContainsKey(kv.Value)) bc[kv.Value] = 0; bc[kv.Value]++; }
            sb.AppendFormat(" decal set {0} (stream {1}) -> skin subset {2}, offset {3}: {4} verts snapped, move p50 {5:F3} p95 {6:F3} max {7:F3}, >0.3 m: {8}{9}, normal clamps {10}, bones {11}\n", pi == 0 ? "A" : "B", dsub.Stream, plan[pi].Value, off, dist.Count, dist[dist.Count / 2], dist[(int)(dist.Count * 0.95)], dist[dist.Count - 1], dist.FindAll(x => x > 0.3f).Count, grow ? " (packing range widened)" : "", clamped, BonesText(bc)); }
        sb.Append(" LOD now: " + LodText(m) + "\n");
        if (outp != null && outp != "") System.IO.File.WriteAllBytes(outp, f.ToBytes()); return sb.ToString(); }
    // decal triangles before (stock) and after (cur): how much they were stretched. kill > 0: triangles whose longest edge grew more than kill metres are made degenerate (written to outp)
    public static string Stretch(string stock, string cur, float kill, string outp) { int r0, r1; var fa = Chunk.Load(stock); var a = Mesh(fa, out r0); var Ha = fa.Kid("Hierarchy").Kids; var f = Chunk.Load(cur); var H = f.Kid("Hierarchy").Kids; var b = Mesh(f, out r1);
        var sa = Kids(a, "Subset"); var sbs = Kids(b, "Subset"); var sb = new StringBuilder(); var ix = b.Kid("Indices").Raw; int killed = 0; var seen = new HashSet<int>();
        for (int i = 0; i < sbs.Count; i++) { if (!IsDamage(sbs[i])) continue; var s = Compact.Parse(sbs[i]); if (!seen.Add(s.I0)) continue; int si = -1; for (int j = 0; j < sa.Count; j++) if (IsDamage(sa[j]) && Compact.Parse(sa[j]).I0 == s.I0) si = j; if (si < 0) throw new Exception("no stock match");
            var da = PlaneCtrl.Load(a, Ha, si); var db = PlaneCtrl.Load(b, H, i); int grown = 0; float worst = 0;
            for (int t = 0; t < da.Tri.Count; t += 3) { float ea = 0, eb = 0; for (int k = 0; k < 3; k++) { int p = da.Tri[t + k], q = da.Tri[t + (k + 1) % 3]; ea = Math.Max(ea, Dist(da.P, p, q)); eb = Math.Max(eb, Dist(db.P, p, q)); }
                float g = eb - ea; worst = Math.Max(worst, g); if (g > 0.15f) grown++;
                if (kill > 0 && g > kill) { int o = 8 + 2 * (s.I0 + t); var v0 = BitConverter.GetBytes((ushort)da.Tri[t]); Array.Copy(v0, 0, ix, o + 2, 2); Array.Copy(v0, 0, ix, o + 4, 2); killed++; } }
            sb.AppendFormat(" decal subset {0} ({1} tris): edge growth > 0.15 m: {2}, worst {3:F2} m\n", i, da.Tri.Count / 3, grown, worst); }
        if (kill > 0) { sb.AppendFormat(" degenerate triangles: {0}\n", killed); if (outp != null && outp != "") System.IO.File.WriteAllBytes(outp, f.ToBytes()); } return sb.ToString(); }
    static float Dist(float[] P, int p, int q) { float dx = P[3 * p] - P[3 * q], dy = P[3 * p + 1] - P[3 * q + 1], dz = P[3 * p + 2] - P[3 * q + 2]; return (float)Math.Sqrt(dx * dx + dy * dy + dz * dz); }
    public static PlaneCtrl.SkinData LoadStream(Chunk m, List<Chunk> H, int stream) { var subs = Kids(m, "Subset"); for (int i = 0; i < subs.Count; i++) if (Compact.Parse(subs[i]).Stream == stream) return PlaneCtrl.Load(m, H, i); throw new Exception("no subset uses stream " + stream); }
    // closest point on triangle t of skin to p: distance and side (+1 outside along the triangle normal)
    static void Closest(PlaneCtrl.SkinData s, int t, float px, float py, float pz, out float dist, out float sign) {
        int i0 = s.Tri[t], i1 = s.Tri[t + 1], i2 = s.Tri[t + 2]; var P = s.P;
        double ax = P[3 * i0], ay = P[3 * i0 + 1], az = P[3 * i0 + 2], bx = P[3 * i1], by = P[3 * i1 + 1], bz = P[3 * i1 + 2], cx = P[3 * i2], cy = P[3 * i2 + 1], cz = P[3 * i2 + 2];
        double qx, qy, qz; ClosestPt(px, py, pz, ax, ay, az, bx, by, bz, cx, cy, cz, out qx, out qy, out qz);
        double dx = px - qx, dy = py - qy, dz = pz - qz; dist = (float)Math.Sqrt(dx * dx + dy * dy + dz * dz);
        double nx = s.Nrm[3 * i0] + s.Nrm[3 * i1] + s.Nrm[3 * i2], ny = s.Nrm[3 * i0 + 1] + s.Nrm[3 * i1 + 1] + s.Nrm[3 * i2 + 1], nz = s.Nrm[3 * i0 + 2] + s.Nrm[3 * i1 + 2] + s.Nrm[3 * i2 + 2];
        sign = (dx * nx + dy * ny + dz * nz) >= 0 ? 1 : -1; }
    public static void ClosestPt(double px, double py, double pz, double ax, double ay, double az, double bx, double by, double bz, double cx, double cy, double cz, out double qx, out double qy, out double qz) {
        double abx = bx - ax, aby = by - ay, abz = bz - az, acx = cx - ax, acy = cy - ay, acz = cz - az, apx = px - ax, apy = py - ay, apz = pz - az;
        double d1 = abx * apx + aby * apy + abz * apz, d2 = acx * apx + acy * apy + acz * apz; if (d1 <= 0 && d2 <= 0) { qx = ax; qy = ay; qz = az; return; }
        double bpx = px - bx, bpy = py - by, bpz = pz - bz; double d3 = abx * bpx + aby * bpy + abz * bpz, d4 = acx * bpx + acy * bpy + acz * bpz; if (d3 >= 0 && d4 <= d3) { qx = bx; qy = by; qz = bz; return; }
        double vc = d1 * d4 - d3 * d2; if (vc <= 0 && d1 >= 0 && d3 <= 0) { double v = d1 / (d1 - d3); qx = ax + v * abx; qy = ay + v * aby; qz = az + v * abz; return; }
        double cpx = px - cx, cpy = py - cy, cpz = pz - cz; double d5 = abx * cpx + aby * cpy + abz * cpz, d6 = acx * cpx + acy * cpy + acz * cpz; if (d6 >= 0 && d5 <= d6) { qx = cx; qy = cy; qz = cz; return; }
        double vb = d5 * d2 - d1 * d6; if (vb <= 0 && d2 >= 0 && d6 <= 0) { double w = d2 / (d2 - d6); qx = ax + w * acx; qy = ay + w * acy; qz = az + w * acz; return; }
        double va = d3 * d6 - d5 * d4; if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) { double w = (d4 - d3) / ((d4 - d3) + (d5 - d6)); qx = bx + w * (cx - bx); qy = by + w * (cy - by); qz = bz + w * (cz - bz); return; }
        double den = 1 / (va + vb + vc); double vv = vb * den, ww = vc * den; qx = ax + abx * vv + acx * ww; qy = ay + aby * vv + acy * ww; qz = az + abz * vv + acz * ww; }
}
