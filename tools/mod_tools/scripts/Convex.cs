using System;
using System.Collections.Generic;
using System.Text;

// ConvexObject (physics hull) reader. Layout found so far:
// int 0, int nv, nv x { float3 pos, list A, list B, list C }, int nf, nf x { float3 normal, list verts, list edges }, ...rest
public static class Convex {
    static int I(byte[] v, int o) { return BitConverter.ToInt32(v, o); }
    static float F(byte[] v, int o) { return BitConverter.ToSingle(v, o); }
    static string Val(byte[] v, int o) { int i = I(v, o); return Math.Abs(i) < 100000 ? i.ToString() : F(v, o).ToString("G5"); }
    public static string Dump(byte[] v, int a, int b) { var sb = new StringBuilder(); int n = 0; for (int q = a; q < b && q + 4 <= v.Length; q += 4) { sb.Append(Val(v, q)).Append(' '); if (++n % 14 == 0) sb.AppendLine(); } return sb.ToString(); }
    public static int Verts(byte[] v, out int nv) { int o = 4; nv = I(v, o); o += 4; for (int k = 0; k < nv; k++) { o += 12; for (int l = 0; l < 3; l++) { int c = I(v, o); o += 4 + 4 * c; } } return o; }
    public static int Faces(byte[] v, int o, out int nf) { nf = I(v, o); o += 4; for (int k = 0; k < nf; k++) { o += 12; for (int l = 0; l < 2; l++) { int c = I(v, o); o += 4 + 4 * c; } } return o; }
    // full check: edges (v0 v1 f0 f1 dir) then int nd + nd unit directions; returns bbox text
    public static string Check(byte[] v) { int nv, nf; int o = Verts(v, out nv); int o2 = Faces(v, o, out nf); int ne = I(v, o2); int o3 = o2 + 4 + 20 * ne; int nd = I(v, o3); int end = o3 + 4 + 12 * nd;
        int maxd = 0; for (int e = 0; e < ne; e++) maxd = Math.Max(maxd, I(v, o2 + 4 + 20 * e + 16));
        float[] lo = { 1e9f, 1e9f, 1e9f }, hi = { -1e9f, -1e9f, -1e9f }; int p = 8; for (int k = 0; k < nv; k++) { for (int e = 0; e < 3; e++) { float x = F(v, p + 4 * e); lo[e] = Math.Min(lo[e], x); hi[e] = Math.Max(hi[e], x); } p += 12; for (int l = 0; l < 3; l++) { int c = I(v, p); p += 4 + 4 * c; } }
        return string.Format("hdr {0} nv {1} nf {2} ne {3} (euler {4}) nd {5} maxdir {6} end {7}/{8} box x {9:F2}..{10:F2} y {11:F2}..{12:F2} z {13:F2}..{14:F2}", I(v, 0), nv, nf, ne, nv - ne + nf, nd, maxd, end, v.Length, lo[0], hi[0], lo[1], hi[1], lo[2], hi[2]); }
    // GeomMesh vertex extents: minx maxx miny maxy minz maxz
    public static float[] GeomBox(byte[] b) { int o = 4, n = I(b, 0); for (int i = 0; i < n; i++) { int l = I(b, o); o += 8 + l; } int vc = I(b, o); o += 4; var r = new float[] { 1e9f, -1e9f, 1e9f, -1e9f, 1e9f, -1e9f }; for (int i = 0; i < vc; i++) for (int e = 0; e < 3; e++) { float x = F(b, o + 12 * i + 4 * e); r[2 * e] = Math.Min(r[2 * e], x); r[2 * e + 1] = Math.Max(r[2 * e + 1], x); } return r; }
    static void W(byte[] v, int o, float x) { Array.Copy(BitConverter.GetBytes(x), 0, v, o, 4); }
    static void Unit(byte[] v, int o, float ax, float ay, float az) { float x = F(v, o) * ax, y = F(v, o + 4) * ay, z = F(v, o + 8) * az; float l = (float)Math.Sqrt(x * x + y * y + z * z); if (l < 1e-12f) return; W(v, o, x / l); W(v, o + 4, y / l); W(v, o + 8, z / l); }
    // affine scale about the origin: positions *s, face normals by inverse-transpose (/s), edge directions *s; topology unchanged so the hull stays convex
    public static byte[] Scale(byte[] src, float sx, float sy, float sz) { var v = (byte[])src.Clone(); int nv, nf; int o = 8; nv = I(v, 4);
        for (int k = 0; k < nv; k++) { W(v, o, F(v, o) * sx); W(v, o + 4, F(v, o + 4) * sy); W(v, o + 8, F(v, o + 8) * sz); o += 12; for (int l = 0; l < 3; l++) { int c = I(v, o); o += 4 + 4 * c; } }
        nf = I(v, o); o += 4; for (int k = 0; k < nf; k++) { Unit(v, o, 1 / sx, 1 / sy, 1 / sz); o += 12; for (int l = 0; l < 2; l++) { int c = I(v, o); o += 4 + 4 * c; } }
        int ne = I(v, o); o += 4 + 20 * ne; int nd = I(v, o); o += 4; for (int k = 0; k < nd; k++) { Unit(v, o, sx, sy, sz); o += 12; }
        if (o != v.Length) throw new Exception("ConvexObject length mismatch"); return v; }
    // max violation: vertices outside face planes (should be ~0 for a convex hull)
    public static float Convexity(byte[] v) { int nv = I(v, 4); var P = new float[3 * nv]; int o = 8; for (int k = 0; k < nv; k++) { for (int e = 0; e < 3; e++) P[3 * k + e] = F(v, o + 4 * e); o += 12; for (int l = 0; l < 3; l++) { int c = I(v, o); o += 4 + 4 * c; } }
        int nf = I(v, o); o += 4; float worst = 0; for (int k = 0; k < nf; k++) { float nx = F(v, o), ny = F(v, o + 4), nz = F(v, o + 8); o += 12; int c = I(v, o); int v0 = I(v, o + 4); float d = nx * P[3 * v0] + ny * P[3 * v0 + 1] + nz * P[3 * v0 + 2];
            for (int i = 0; i < nv; i++) worst = Math.Max(worst, nx * P[3 * i] + ny * P[3 * i + 1] + nz * P[3 * i + 2] - d);
            o += 4 + 4 * c; c = I(v, o); o += 4 + 4 * c; } return worst; }
    public static string Summary(byte[] v) { int nv, nf; int o = Verts(v, out nv); int o2 = Faces(v, o, out nf);
        var sb = new StringBuilder(); sb.AppendFormat("len {0} nv {1} verts end {2} nf {3} faces end {4} rest {5} bytes\n", v.Length, nv, o, nf, o2, v.Length - o2);
        sb.Append(Dump(v, o2, Math.Min(v.Length, o2 + 480))); return sb.ToString(); }
}
