using System; using System.Collections.Generic; using System.Text;
// 2026-12-03 FIN_ANIM: moving tail fins for the missile models (Missile.cs builds them as one static mesh).
// Engine (read from the exe): an item whose note is aileron_l / aileron_r / elevator / rudder (classifier 0x7E1D80,
// at most 4 per kind) gets an animator (0x7DDD60) that each frame sets item = RotY(-max * input) x rest matrix
// (0x7DE2E0, rotation built by 0xB646E0 about the item's LOCAL Y axis). Max angle: aileron 30 deg, elevator / rudder
// 15 deg, or the number after a space in the note ("elevator 20"); a negative number turns the other way.
// So each fin becomes its own item: local Y = hinge axis (the fin's span direction, signed so a pair moves together),
// origin = hinge point on the body; its LOD0 triangles leave the body mesh (made degenerate) and go to a new mesh.
public static class FinAnim {
    public static List<Geo> LastSplit; // preview: [0] = body that stays, [1..] = fins
    // overrides for odd models: BodyR > 0 = body radius (wide folded wings fool the median); ZLo = ignore anything aft of this z (booster stage)
    public static float BodyR = 0, ZLo = -1e9f;
    public class Fin { public double Ang; public float Z0, Z1, RMax; public int Tris; public string Kind; public float[] Axis; public float[] Pivot; public int Item; }
    static float MaxR(List<Fin> f) { float m = 0; foreach (var x in f) m = Math.Max(m, x.RMax); return m; }
    static Chunk Copy(Chunk c) { var n = new Chunk(); n.Name = c.Name; n.Offset = c.Offset; n.Raw = c.Raw == null ? null : (byte[])c.Raw.Clone(); n.Head = c.Head == null ? null : (byte[])c.Head.Clone(); if (c.Kids != null) { n.Kids = new List<Chunk>(); foreach (var k in c.Kids) n.Kids.Add(Copy(k)); } return n; }
    static Chunk Leaf(string name, byte[] raw) { var n = new Chunk(); n.Name = name; n.Raw = raw; return n; }
    static byte[] F(params float[] v) { var b = new byte[4 * v.Length]; Buffer.BlockCopy(v, 0, b, 0, b.Length); return b; }
    static byte[] NoteRaw(string s) { var t = Encoding.GetEncoding(28591).GetBytes(s); var b = new byte[4 + t.Length]; Array.Copy(BitConverter.GetBytes(t.Length), b, 4); Array.Copy(t, 0, b, 4, t.Length); return b; }
    // mode: "plus" (fins at 0/90/180/270 deg: horizontal pair = elevator about +X, vertical pair = rudder about +Y)
    //       "x"    (fins at 45 deg: lower pair = elevator, upper pair = rudder, axis = the fin span signed to +X / +Y)
    // tailFrac: fins searched in the rearmost part of the missile (nose is +Z); rFactor: a fin reaches beyond rFactor x body radius
    // hinge: 0 = leading edge, 1 = trailing edge (where along the chord the hinge sits)
    // a point belongs to a fin sector if it lies in the narrow wedge around the fin direction outside the body skin,
    // or on the thin fin plate itself (thin fins welded to the body start inside the skin, e.g. Tomahawk roots at 0.8 x body)
    static bool InFin(double x, double y, double ux, double uy, double body) {
        double r = Math.Sqrt(x * x + y * y); if (r < 1e-9) return false; double along = x * ux + y * uy, perp = Math.Abs(-x * uy + y * ux);
        if (r >= 0.9 * body && along / r >= 0.94) return true;
        return along >= 0.6 * body && perp <= Math.Max(0.03, 0.1 * body); }
    public static string Make(string inMmod, string outMmod, int res, string mode, float tailFrac, float rFactor, float hinge, float maxDeg, bool apply) {
        var log = new StringBuilder(); var file = Chunk.Load(inMmod); var R = file.Kid("Resource").Kids; var H = file.Kid("Hierarchy").Kids; var m = R[res];
        // meshes built after the COMPACT pass (e.g. Kalibr-based P-1000 / YJ-18) are still raw: pack them like the stock models first
        if (m.Kid("CompressedVertexFormatData") == null) { var cs0 = new Compact.Stats(); if (!Compact.Mesh(m, cs0, true)) throw new Exception("pack body " + cs0.Why); log.Append("  body mesh packed to the compressed vertex format first\n"); }
        int nsub = 0; foreach (var k in m.Kids) if (k.Name == "Subset") nsub++;
        var g = Plane.Dump(m, 0); var bb = g.BBox(); float len = bb[5] - bb[2];
        // body radius: median radial distance in the middle tenth
        var mid = new List<double>(); for (int v = 0; v < g.Verts; v++) { float z = g.P[3 * v + 2]; if (Math.Abs(z - (bb[2] + bb[5]) / 2) < 0.1 * len) mid.Add(Math.Sqrt(g.P[3 * v] * g.P[3 * v] + g.P[3 * v + 1] * g.P[3 * v + 1])); }
        mid.Sort(); double body = BodyR > 0 ? BodyR : (mid.Count > 0 ? mid[mid.Count / 2] : 0.1);
        Dictionary<int, float[]> cb; var comp = Build.Components(g, out cb); float tailZ = bb[2] + tailFrac * len;
        var fins = new List<Fin>(); double off = mode == "x" ? 45 : 0;
        for (int d = 0; d < 4; d++) { double ang = off + 90 * d; if (ang > 180) ang -= 360; double a = ang * Math.PI / 180; double ux = Math.Cos(a), uy = Math.Sin(a); var f = new Fin { Ang = ang, Z0 = 1e9f, Z1 = -1e9f };
            // chord: every corner of a tail triangle that lies in the fin sector and reaches beyond rFactor x body (fin roots sit on the body)
            for (int t = 0; t < g.Tris; t++) { bool ok = true; double mr = 0; for (int k = 0; k < 3 && ok; k++) { int v = g.I[3 * t + k]; double x = g.P[3 * v], y = g.P[3 * v + 1], z = g.P[3 * v + 2], r = Math.Sqrt(x * x + y * y); mr = Math.Max(mr, r); if (z > tailZ || z < ZLo || !InFin(x, y, ux, uy, body)) ok = false; }
                if (!ok || mr < rFactor * body) continue; for (int k = 0; k < 3; k++) { int v = g.I[3 * t + k]; float z = g.P[3 * v + 2]; f.Z0 = Math.Min(f.Z0, z); f.Z1 = Math.Max(f.Z1, z); } f.RMax = (float)Math.Max(f.RMax, mr); }
            if (f.RMax > 0) fins.Add(f); }
        // whole separate pieces (fins modelled apart from the body) first, then single triangles of fins welded to the body
        var compFin = new Dictionary<int, int>();
        foreach (var kv in cb) { var q = kv.Value; if (q[6] > tailZ || q[3] < ZLo) continue; double sx = 0, sy = 0, rmax = 0; int n = 0;
            for (int t = 0; t < g.Tris; t++) if (comp[t] == kv.Key) for (int k = 0; k < 3; k++) { int v = g.I[3 * t + k]; double x = g.P[3 * v], y = g.P[3 * v + 1]; sx += x; sy += y; n++; rmax = Math.Max(rmax, Math.Sqrt(x * x + y * y)); }
            if (n == 0 || rmax < rFactor * body || rmax > 1.05 * (fins.Count > 0 ? MaxR(fins) : 1e9)) continue; double ang = Math.Atan2(sy, sx) * 180 / Math.PI;
            for (int i = 0; i < fins.Count; i++) if (Math.Abs(((fins[i].Ang - ang) % 360 + 540) % 360 - 180) < 25) { compFin[kv.Key] = i; fins[i].Z0 = Math.Min(fins[i].Z0, q[3]); fins[i].Z1 = Math.Max(fins[i].Z1, q[6]); } }
        Func<Geo, int, int[], int> pick = (gs, t, cs) => { int q; if (cs != null && compFin.TryGetValue(cs[t], out q)) return q;
            int i0 = gs.I[3 * t], i1 = gs.I[3 * t + 1], i2 = gs.I[3 * t + 2];
            double e1x = gs.P[3 * i1] - gs.P[3 * i0], e1y = gs.P[3 * i1 + 1] - gs.P[3 * i0 + 1], e1z = gs.P[3 * i1 + 2] - gs.P[3 * i0 + 2], e2x = gs.P[3 * i2] - gs.P[3 * i0], e2y = gs.P[3 * i2 + 1] - gs.P[3 * i0 + 1], e2z = gs.P[3 * i2 + 2] - gs.P[3 * i0 + 2];
            double nx = e1y * e2z - e1z * e2y, ny = e1z * e2x - e1x * e2z, nz = e1x * e2y - e1y * e2x, nl = Math.Sqrt(nx * nx + ny * ny + nz * nz); if (nl < 1e-12) return -1; nx /= nl; ny /= nl;
            for (int b = 0; b < fins.Count; b++) { var f = fins[b]; double a = f.Ang * Math.PI / 180, ux = Math.Cos(a), uy = Math.Sin(a); bool ok = true; double mr = 0;
                for (int k = 0; k < 3 && ok; k++) { int v = gs.I[3 * t + k]; double x = gs.P[3 * v], y = gs.P[3 * v + 1], z = gs.P[3 * v + 2], r = Math.Sqrt(x * x + y * y); mr = Math.Max(mr, r); if (z < f.Z0 - 0.02 || z > f.Z1 + 0.02 || !InFin(x, y, ux, uy, body)) ok = false; }
                if (ok && (mr > 1.1 * body || Math.Abs(nx * ux + ny * uy) < 0.5)) return b; }
            return -1; };
        LastSplit = new List<Geo>(); for (int i = 0; i <= fins.Count; i++) LastSplit.Add(new Geo());
        for (int t = 0; t < g.Tris; t++) { int fi = pick(g, t, comp); if (fi >= 0) fins[fi].Tris++; var o = LastSplit[fi + 1]; int n0 = o.Verts; for (int k = 0; k < 3; k++) { int v = g.I[3 * t + k]; for (int d = 0; d < 3; d++) { o.P.Add(g.P[3 * v + d]); o.N.Add(g.N[3 * v + d]); } o.T.Add(0); o.T.Add(0); o.I.Add(n0 + k); } }
        log.AppendFormat("{0}: {1} tris, length {2:F2}, body r {3:F3}, {4} fins\n", System.IO.Path.GetFileName(inMmod), g.Tris, len, body, fins.Count);
        if (fins.Count != 4) { foreach (var f in fins) log.AppendFormat("  fin at {0} deg: {1} tris\n", f.Ang, f.Tris); log.Append("  expected 4 fins, nothing changed\n"); return log.ToString(); }
        foreach (var f in fins) { double a = f.Ang * Math.PI / 180; float rx = (float)Math.Cos(a), ry = (float)Math.Sin(a); if (Math.Abs(rx) < 1e-4) rx = 0; if (Math.Abs(ry) < 1e-4) ry = 0;
            bool horiz = Math.Abs(ry) < 0.5 && mode == "plus"; bool lower = ry < 0;
            if (mode == "plus") { f.Kind = horiz ? "elevator" : "rudder"; f.Axis = horiz ? new float[] { 1, 0, 0 } : new float[] { 0, 1, 0 }; }
            else { f.Kind = lower ? "elevator" : "rudder"; float sx = lower ? Math.Sign(rx) : Math.Sign(ry); f.Axis = new float[] { rx * sx, ry * sx, 0 }; }
            float zh = f.Z1 - hinge * (f.Z1 - f.Z0); f.Pivot = new float[] { (float)(rx * body), (float)(ry * body), zh };
            log.AppendFormat("  fin {0,4} deg: {1} tris, z {2:F2}..{3:F2}, reach {4:F2} m -> {5}, hinge axis ({6:F2},{7:F2},0) at ({8:F2},{9:F2},{10:F2})\n", f.Ang, f.Tris, f.Z0, f.Z1, f.RMax, f.Kind, f.Axis[0], f.Axis[1], f.Pivot[0], f.Pivot[1], f.Pivot[2]); }
        if (!apply) return log.ToString();
        // 1) hide fin triangles in every subset of the body mesh (all LODs: triangles fully inside a fin's box)
        var ix = m.Kid("Indices"); bool wide = BitConverter.ToInt32(ix.Raw, 4) == 102; int sz = wide ? 4 : 2; int hidden = 0; var subs = new List<Chunk>(); foreach (var k in m.Kids) if (k.Name == "Subset") subs.Add(k);
        var boxes = new List<float[]>(); foreach (var f in fins) { double a = f.Ang * Math.PI / 180; boxes.Add(new[] { f.Z0 - 0.01f, f.Z1 + 0.01f, (float)Math.Cos(a), (float)Math.Sin(a) }); }
        var take = new List<Geo>(); foreach (var f in fins) take.Add(new Geo());
        for (int s = 0; s < subs.Count; s++) { var p = Compact.Parse(subs[s]); var gs = s == 0 ? g : Plane.Dump(m, s); int[] cs = null; if (s == 0) cs = comp;
            for (int t = 0; t < gs.Tris; t++) { int fi = -1;
                fi = pick(gs, t, cs);
                if (fi < 0) continue;
                int a0 = 8 + sz * (p.I0 + 3 * t); var first = new byte[sz]; Array.Copy(ix.Raw, a0, first, 0, sz); Array.Copy(first, 0, ix.Raw, a0 + sz, sz); Array.Copy(first, 0, ix.Raw, a0 + 2 * sz, sz); hidden++;
                if (s != 0) continue; var f = fins[fi]; var o = take[fi]; int n0 = o.Verts;
                // local frame: row0 = Y x Z, row1 = hinge axis, row2 = +Z (axis lies in the XY plane, so it is orthogonal to Z)
                float[] r1 = f.Axis, r2 = { 0, 0, 1 }, r0 = { r1[1] * r2[2] - r1[2] * r2[1], r1[2] * r2[0] - r1[0] * r2[2], r1[0] * r2[1] - r1[1] * r2[0] };
                for (int k = 0; k < 3; k++) { int v = gs.I[3 * t + k]; float dx = gs.P[3 * v] - f.Pivot[0], dy = gs.P[3 * v + 1] - f.Pivot[1], dz = gs.P[3 * v + 2] - f.Pivot[2];
                    o.P.Add(dx * r0[0] + dy * r0[1] + dz * r0[2]); o.P.Add(dx * r1[0] + dy * r1[1] + dz * r1[2]); o.P.Add(dx * r2[0] + dy * r2[1] + dz * r2[2]);
                    float nx = gs.N[3 * v], ny = gs.N[3 * v + 1], nz = gs.N[3 * v + 2];
                    o.N.Add(nx * r0[0] + ny * r0[1] + nz * r0[2]); o.N.Add(nx * r1[0] + ny * r1[1] + nz * r1[2]); o.N.Add(nx * r2[0] + ny * r2[1] + nz * r2[2]);
                    o.T.Add(gs.T[2 * v]); o.T.Add(gs.T[2 * v + 1]); o.I.Add(n0 + k); } } }
        // 2) one new mesh + item per fin (mesh copied from the dot mesh of item 2, so format / LODPhases / textures match the body)
        int dotRes = -1; foreach (var k in H[2].Kids) if (k.Name == "Resource") { int ri = BitConverter.ToInt32(k.Raw, 0); if (R[ri].Name == "Mesh") dotRes = ri; }
        if (dotRes < 0) throw new Exception("no dot mesh on item 2");
        int vispRes = -1; foreach (var k in H[2].Kids) if (k.Name == "Resource") { int ri = BitConverter.ToInt32(k.Raw, 0); if (R[ri].Name == "Note" && Encoding.GetEncoding(28591).GetString(R[ri].Raw, 4, R[ri].Raw.Length - 4).StartsWith("visp")) vispRes = ri; }
        var noteRes = new Dictionary<string, int>(); var sub = typeof(Build).GetMethod("Subset", System.Reflection.BindingFlags.NonPublic | System.Reflection.BindingFlags.Static);
        for (int i = 0; i < fins.Count; i++) { var f = fins[i]; var geo = take[i]; if (geo.Tris == 0) throw new Exception("fin " + i + " empty");
            string note = maxDeg > 0 ? f.Kind + " " + maxDeg.ToString(System.Globalization.CultureInfo.InvariantCulture) : f.Kind; if (maxDeg < 0) note = f.Kind + " " + maxDeg.ToString(System.Globalization.CultureInfo.InvariantCulture);
            if (!noteRes.ContainsKey(note)) { R.Add(Leaf("Note", NoteRaw(note))); noteRes[note] = R.Count - 1; }
            var nm = Copy(R[dotRes]); nm.Kids.RemoveAll(k => k.Name == "CompressedVertexFormatData"); var tpl = Copy(subs[0]); Chunk first0 = null; foreach (var k in nm.Kids) if (k.Name == "Subset" && first0 == null) first0 = k; first0.Raw = (byte[])tpl.Raw.Clone();
            var lists = new List<List<int>> { new List<int>(geo.I) }; Build.SetMesh(nm, geo, lists, null); var gb = geo.BBox();
            for (int k = 0; k < nm.Kids.Count; k++) if (nm.Kids[k].Name == "Subset") nm.Kids[k] = (Chunk)sub.Invoke(null, new object[] { tpl, geo.Verts, 0, geo.Tris, null, gb });
            var cst = new Compact.Stats(); if (!Compact.Mesh(nm, cst, true)) throw new Exception("pack " + cst.Why);
            R.Add(nm); int meshRes = R.Count - 1;
            var it = Copy(H[2]); it.Kids.RemoveAll(k => k.Name == "Resource");
            float[] r1 = f.Axis, r2 = { 0, 0, 1 }, r0 = { r1[1] * r2[2] - r1[2] * r2[1], r1[2] * r2[0] - r1[0] * r2[2], r1[0] * r2[1] - r1[1] * r2[0] };
            it.Kid("Matrix").Raw = F(r0[0], r0[1], r0[2], 0, r1[0], r1[1], r1[2], 0, r2[0], r2[1], r2[2], 0, f.Pivot[0], f.Pivot[1], f.Pivot[2], 1);
            it.Kid("Name").Raw = NamePad(it.Kid("Name").Raw, "funryu:fin" + (i + 1));
            int at = it.Kids.IndexOf(it.Kid("Matrix")) + 1; var refs = new List<int> { meshRes }; if (vispRes >= 0) refs.Add(vispRes); refs.Add(noteRes[note]);
            foreach (int ri in refs) it.Kids.Insert(at++, Leaf("Resource", BitConverter.GetBytes(ri)));
            float cx = (gb[0] + gb[3]) / 2, cy = (gb[1] + gb[4]) / 2, cz = (gb[2] + gb[5]) / 2; float rad = (float)Math.Sqrt((gb[3] - cx) * (gb[3] - cx) + (gb[4] - cy) * (gb[4] - cy) + (gb[5] - cz) * (gb[5] - cz));
            it.Kid("BoundingSphere").Raw = F(cx, cy, cz, rad); it.Kid("BoundingBox").Raw = F(gb[0], gb[1], gb[2], gb[3], gb[4], gb[5]);
            H.Add(it); f.Item = H.Count - 1;
            log.AppendFormat("  item {0} '{1}': mesh res {2}, {3} tris, local box {4:F2}..{5:F2} / {6:F2}..{7:F2} / {8:F2}..{9:F2}\n", f.Item, note, meshRes, geo.Tris, gb[0], gb[3], gb[1], gb[4], gb[2], gb[5]); }
        log.AppendFormat("  {0} triangles hidden in the body mesh ({1} subsets)\n", hidden, subs.Count);
        System.IO.File.WriteAllBytes(outMmod, file.ToBytes()); log.AppendFormat("  wrote {0}, round trip {1}\n", outMmod, Chunk.RoundTrip(outMmod));
        return log.ToString(); }
    // Name chunk: 4-byte length + text (no terminator), like Note
    static byte[] NamePad(byte[] old, string text) { return NoteRaw(text); }
}
