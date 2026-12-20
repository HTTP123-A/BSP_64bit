using System; using System.IO; using System.Drawing; using System.Drawing.Imaging; using System.Runtime.InteropServices;
public static class DdsDec {
    // decode top mip of a DXT1/DXT5 DDS to BGRA bytes
    public static byte[] Load(string f, out int W, out int H, out string fourcc) { var b = File.ReadAllBytes(f); H = BitConverter.ToInt32(b, 12); W = BitConverter.ToInt32(b, 16); fourcc = System.Text.Encoding.ASCII.GetString(b, 84, 4);
        bool d5 = fourcc == "DXT5"; var o = new byte[W * H * 4]; int p = 128; var pal = new int[4, 3]; var al = new int[8];
        for (int by = 0; by < H; by += 4) for (int bx = 0; bx < W; bx += 4) {
            ulong abits = 0; if (d5) { al[0] = b[p]; al[1] = b[p + 1]; if (al[0] > al[1]) for (int i = 1; i < 7; i++) al[i + 1] = ((7 - i) * al[0] + i * al[1]) / 7; else { for (int i = 1; i < 5; i++) al[i + 1] = ((5 - i) * al[0] + i * al[1]) / 5; al[6] = 0; al[7] = 255; } for (int i = 0; i < 6; i++) abits |= (ulong)b[p + 2 + i] << (8 * i); p += 8; }
            int c0 = BitConverter.ToUInt16(b, p), c1 = BitConverter.ToUInt16(b, p + 2); uint bits = BitConverter.ToUInt32(b, p + 4); p += 8;
            for (int j = 0; j < 2; j++) { int q = j == 0 ? c0 : c1; pal[j, 0] = (q >> 11) * 255 / 31; pal[j, 1] = ((q >> 5) & 63) * 255 / 63; pal[j, 2] = (q & 31) * 255 / 31; }
            for (int k = 0; k < 3; k++) { if (c0 > c1 || d5) { pal[2, k] = (2 * pal[0, k] + pal[1, k]) / 3; pal[3, k] = (pal[0, k] + 2 * pal[1, k]) / 3; } else { pal[2, k] = (pal[0, k] + pal[1, k]) / 2; pal[3, k] = 0; } }
            for (int i = 0; i < 16; i++) { int x = bx + i % 4, y = by + i / 4; if (x >= W || y >= H) continue; int ci = (int)((bits >> (2 * i)) & 3); int q = (y * W + x) * 4; o[q] = (byte)pal[ci, 2]; o[q + 1] = (byte)pal[ci, 1]; o[q + 2] = (byte)pal[ci, 0]; o[q + 3] = d5 ? (byte)al[(int)((abits >> (3 * i)) & 7)] : (byte)((!d5 && c0 <= c1 && ci == 3) ? 0 : 255); } }
        return o; }
    public static void Png(byte[] bgra, int W, int H, string png, int mode) { // mode 0 = rgb, 1 = alpha as gray
        using (var bmp = new Bitmap(W, H, PixelFormat.Format32bppArgb)) { var l = bmp.LockBits(new Rectangle(0, 0, W, H), ImageLockMode.WriteOnly, PixelFormat.Format32bppArgb); var t = (byte[])bgra.Clone();
            for (int i = 0; i < W * H; i++) { if (mode == 1) { t[4 * i] = t[4 * i + 1] = t[4 * i + 2] = bgra[4 * i + 3]; } t[4 * i + 3] = 255; }
            Marshal.Copy(t, 0, l.Scan0, t.Length); bmp.UnlockBits(l); bmp.Save(png, ImageFormat.Png); } }
}
