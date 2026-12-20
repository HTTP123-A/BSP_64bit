using System; using System.IO; using System.Drawing; using System.Drawing.Imaging; using System.Runtime.InteropServices;
// 2026-12-03 COAST_TEX: new sand and rock tiles in the terrain base atlas (effects\terrain_alap_atlas.dds, DXT1 2048x2048).
// Colour atlas: rows of 512 px, each a 512 tile repeated 3x: 0 sand, 1 grass, 2 dark grass, 3 rock; right column = moss, 512 tile 3x vertical.
// Normal atlas (terrain_alap_nr_atlas.dds, DXT5nm: Y in RGB, X in alpha): top half 1536x1024 (bumps of sand/grass), bottom half = rock bumps.
// New tiles come from Poly Haven CC0 photos (1k, 2x box-filtered to 512 so they stay seamless) with the old tile's mean and spread per channel,
// so the island colours and lighting stay as tuned; only the detail changes. Same size and format: no memory cost.
public static class CoastTex {
    static byte[] Jpg(string f, out int W, out int H) { using (var b = new Bitmap(f)) { W = b.Width; H = b.Height; var l = b.LockBits(new Rectangle(0, 0, W, H), ImageLockMode.ReadOnly, PixelFormat.Format24bppRgb); var o = new byte[W * H * 3]; for (int y = 0; y < H; y++) Marshal.Copy(new IntPtr(l.Scan0.ToInt64() + (long)y * l.Stride), o, y * W * 3, W * 3); b.UnlockBits(l); return o; } }
    // BGR 1024 -> BGR 512 (2x2 box, keeps tiling exact)
    static float[] Tile512(string jpg) { int W, H; var p = Jpg(jpg, out W, out H); if (W != 1024 || H != 1024) throw new Exception(jpg + " is not 1024x1024");
        var o = new float[512 * 512 * 3]; for (int y = 0; y < 512; y++) for (int x = 0; x < 512; x++) for (int c = 0; c < 3; c++) o[(y * 512 + x) * 3 + c] = (p[((2 * y) * W + 2 * x) * 3 + c] + p[((2 * y) * W + 2 * x + 1) * 3 + c] + p[((2 * y + 1) * W + 2 * x) * 3 + c] + p[((2 * y + 1) * W + 2 * x + 1) * 3 + c]) / 4f; return o; }
    static void Stat(Func<int, int, float> get, out double m, out double sd) { double s = 0, q = 0; for (int y = 0; y < 512; y++) for (int x = 0; x < 512; x++) { double v = get(x, y); s += v; q += v * v; } m = s / 262144; sd = Math.Sqrt(Math.Max(1e-6, q / 262144 - m * m)); }
    static byte B(double v) { return (byte)Math.Max(0, Math.Min(255, Math.Round(v))); }
    // colour: replace row 'row' (3 tiles) of the BGRA atlas with the photo. Only the photo's brightness detail is used (matched to the old
    // tile's brightness mean and spread x contrast), on the old tile's mean colour; chroma keeps 'sat' of the photo's own colour deviation.
    public static string Colour(byte[] at, int row, string jpg, double contrast, double sat) { var t = Tile512(jpg); var nw = new byte[512 * 512 * 3];
        Func<double, double, double, double> L = (b, g, r) => 0.114 * b + 0.587 * g + 0.299 * r;
        double m0, s0, m1, s1; Stat((x, y) => { int q = ((row * 512 + y) * 2048 + x) * 4; return (float)L(at[q], at[q + 1], at[q + 2]); }, out m0, out s0); Stat((x, y) => { int q = (y * 512 + x) * 3; return (float)L(t[q], t[q + 1], t[q + 2]); }, out m1, out s1);
        var mc = new double[3]; for (int y = 0; y < 512; y++) for (int x = 0; x < 512; x++) for (int c = 0; c < 3; c++) mc[c] += at[((row * 512 + y) * 2048 + x) * 4 + c] / 262144.0;
        for (int i = 0; i < 262144; i++) { double l = L(t[3 * i], t[3 * i + 1], t[3 * i + 2]), ln = (l - m1) / s1 * s0 * contrast + m0;
            for (int c = 0; c < 3; c++) nw[3 * i + c] = B(mc[c] * ln / m0 + sat * (t[3 * i + c] - l)); }
        for (int k = 0; k < 3; k++) for (int y = 0; y < 512; y++) for (int x = 0; x < 512; x++) { int d = ((row * 512 + y) * 2048 + k * 512 + x) * 4, s = (y * 512 + x) * 3; at[d] = nw[s]; at[d + 1] = nw[s + 1]; at[d + 2] = nw[s + 2]; }
        return string.Format(" brightness old {0:F0}+-{1:F0}, photo {2:F0}+-{3:F0}, old colour BGR {4:F0}/{5:F0}/{6:F0}", m0, s0, m1, s1, mc[0], mc[1], mc[2]); }    // normal (Vfx Img, RGBA floats): region x 0..1535, y y0..y0+1023 = 3x2 tiles; Y -> R,G,B, X -> A, spread matched to the old region
    public static string Normal(Img g, int y0, string jpg, double strength) { var t = Tile512(jpg); double mx0, sx0, my0, sy0, mx1, sx1, my1, sy1;
        Stat((x, y) => g.P[4 * ((y0 + y) * g.W + x) + 3], out mx0, out sx0); Stat((x, y) => g.P[4 * ((y0 + y) * g.W + x) + 1], out my0, out sy0);
        Stat((x, y) => t[(y * 512 + x) * 3 + 2], out mx1, out sx1); Stat((x, y) => t[(y * 512 + x) * 3 + 1], out my1, out sy1);
        for (int ty = 0; ty < 2; ty++) for (int tx = 0; tx < 3; tx++) for (int y = 0; y < 512; y++) for (int x = 0; x < 512; x++) { int d = 4 * ((y0 + ty * 512 + y) * g.W + tx * 512 + x), s = (y * 512 + x) * 3;
            float nx = (float)Math.Max(0, Math.Min(255, 128 + (t[s + 2] - mx1) / sx1 * sx0 * strength)), ny = (float)Math.Max(0, Math.Min(255, 128 + (t[s + 1] - my1) / sy1 * sy0 * strength));
            g.P[d] = ny; g.P[d + 1] = ny; g.P[d + 2] = ny; g.P[d + 3] = nx; }
        return string.Format(" X old {0:F0}+-{1:F1} photo {2:F0}+-{3:F1}; Y old {4:F0}+-{5:F1} photo {6:F0}+-{7:F1}", mx0, sx0, mx1, sx1, my0, sy0, my1, sy1); }
    public static byte[] ToBgr(byte[] bgra) { var o = new byte[bgra.Length / 4 * 3]; for (int i = 0; i < bgra.Length / 4; i++) { o[3 * i] = bgra[4 * i]; o[3 * i + 1] = bgra[4 * i + 1]; o[3 * i + 2] = bgra[4 * i + 2]; } return o; }
}
