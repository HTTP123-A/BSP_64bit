using System; using System.Collections.Generic; using System.IO; using System.Runtime.InteropServices;
// Heel in turns: torque along the ship's forward axis = K * mass * clamp(yawRate * speed) * limiter(roll). Hook 00933AA7, cave 00CE1200 (constants), 00CE1220 (code).
public static class Heel {
  public const uint Hook = 0x933AA7, Back = 0x933AAD, Cave = 0xCE1200;
  static List<byte> o; static void B(params int[] b) { foreach (int x in b) o.Add((byte)x); } static void D(uint v) { o.AddRange(BitConverter.GetBytes(v)); }
  static void Sp(int op, int r, uint d) { B(0xF3, 0x0F, op, 0x84 | (r << 3), 0x24); D(d); }   // op xmm, [esp+d]
  static void Ab(int op, int r, uint a) { B(0xF3, 0x0F, op, 0x05 | (r << 3)); D(a); }          // op xmm, [abs]
  static void Si(int op, int r, uint d) { B(0xF3, 0x0F, op, 0x86 | (r << 3)); D(d); }          // op xmm, [esi+d]
  static void Rr(int op, int r, int s) { B(0xF3, 0x0F, op, 0xC0 | (r << 3) | s); }
  public static byte[] Data(float k, float amax, float limDeg) { var l = new List<byte>(); foreach (float f in new[] { k, amax, -amax, (float)(1 / Math.Sin(limDeg * Math.PI / 180)), 1f, 0f, 0f, 0f }) l.AddRange(BitConverter.GetBytes(f)); return l.ToArray(); }
  public static byte[] Code(uint dat, uint at, uint back) {
    o = new List<byte>(); const int LD = 0x10, ST = 0x11, MUL = 0x59, ADD = 0x58, SUB = 0x5C, MIN = 0x5D, MAX = 0x5F;
    Sp(LD, 0, 0x240); Sp(MUL, 0, 0xC8); Sp(LD, 1, 0x244); Sp(MUL, 1, 0xCC); Rr(ADD, 0, 1); Sp(LD, 1, 0x248); Sp(MUL, 1, 0xD0); Rr(ADD, 0, 1);   // yaw rate = angular . up
    Sp(LD, 1, 0x98); Sp(MUL, 1, 0xD8); Sp(LD, 2, 0x9C); Sp(MUL, 2, 0xDC); Rr(ADD, 1, 2); Sp(LD, 2, 0xA0); Sp(MUL, 2, 0xE0); Rr(ADD, 1, 2);       // speed = linear . forward
    Rr(MUL, 0, 1); Ab(MIN, 0, dat + 4); Ab(MAX, 0, dat + 8);
    Sp(LD, 1, 0xBC); Ab(MUL, 1, dat + 12); B(0x0F, 0x57, 0xD2); Ab(LD, 3, dat + 16); B(0x0F, 0x2F, 0xC2); B(0x72, 6); Rr(SUB, 3, 1); B(0xEB, 4); Rr(ADD, 3, 1); // 1 -+ roll / limit
    Ab(MIN, 3, dat + 16); Rr(MAX, 3, 2); Rr(MUL, 0, 3); Ab(MUL, 0, dat);
    B(0x8B, 0x46, 0x1C); B(0x8B, 0x80); D(0x538); B(0xF3, 0x0F, 0x59, 0x80); D(0xB0);
    uint[] f = { 0xD8, 0xDC, 0xE0 }; for (uint i = 0; i < 3; i++) { Sp(LD, 1, f[i]); Rr(MUL, 1, 0); Si(ADD, 1, 0x384 + 4 * i); Si(ST, 1, 0x384 + 4 * i); }
    B(0xD9, 0x86); D(0x384); B(0xE9); D(back - (at + (uint)o.Count + 4)); return o.ToArray();
  }
  [DllImport("kernel32")] static extern IntPtr VirtualAlloc(IntPtr a, UIntPtr n, uint t, uint p);
  [UnmanagedFunctionPointer(CallingConvention.Cdecl)] delegate void Fn(IntPtr esi, IntPtr esp);
  static double[] Model(double[] R, double[] U, double[] W, double[] v, double[] w, double mass, float k, float amax, float lim) { double y = 0, s = 0; for (int i = 0; i < 3; i++) { y += w[i] * U[i]; s += v[i] * W[i]; } double a = Math.Max(-amax, Math.Min(amax, y * s)), q = R[1] / Math.Sin(lim * Math.PI / 180), f = a < 0 ? 1 + q : 1 - q; f = Math.Max(0, Math.Min(1, f)); double t = k * mass * a * f; return new[] { t * W[0], t * W[1], t * W[2] }; }
  // runs the real machine code on random frames (32-bit process only)
  public static string Test(int n, float k, float amax, float lim) {
    if (IntPtr.Size != 4) return "needs 32-bit"; IntPtr m = VirtualAlloc(IntPtr.Zero, (UIntPtr)65536, 0x3000, 0x40); uint b = (uint)m.ToInt32(); Marshal.Copy(Data(k, amax, lim), 0, m, 32);
    // wrapper: save esi/ebx, esi = arg1, switch esp to arg2, jump to the code; return point: pop the FPU value, restore
    var w = new List<byte>(); Action<int[]> e = x => { foreach (int q in x) w.Add((byte)q); }; uint wa = b + 0x1000, ret = b + 0x2000, sav = b + 0x3000;
    e(new[] { 0x56, 0x53, 0x8B, 0x74, 0x24, 0x0C, 0x8B, 0x44, 0x24, 0x10, 0x89, 0x25 }); w.AddRange(BitConverter.GetBytes(sav)); e(new[] { 0x8B, 0xE0, 0xE9 }); w.AddRange(BitConverter.GetBytes(b + 0x100 - (wa + (uint)w.Count + 4))); Marshal.Copy(w.ToArray(), 0, new IntPtr((int)wa), w.Count);
    var r = new List<byte> { 0xD9, 0x1D }; r.AddRange(BitConverter.GetBytes(sav + 16)); r.AddRange(new byte[] { 0x8B, 0x25 }); r.AddRange(BitConverter.GetBytes(sav)); r.AddRange(new byte[] { 0x5B, 0x5E, 0xC3 }); Marshal.Copy(r.ToArray(), 0, new IntPtr((int)ret), r.Count);
    var c = Code(b, b + 0x100, ret); Marshal.Copy(c, 0, new IntPtr((int)(b + 0x100)), c.Length); var fn = (Fn)Marshal.GetDelegateForFunctionPointer(new IntPtr((int)wa), typeof(Fn));
    IntPtr esi = Marshal.AllocHGlobal(0x400), ship = Marshal.AllocHGlobal(0x600), cls = Marshal.AllocHGlobal(0x100), stk = Marshal.AllocHGlobal(0x1000); IntPtr sp = new IntPtr(stk.ToInt32() + 0x800); Action<IntPtr, int, double> pf = (p, off, v) => Marshal.Copy(new[] { (float)v }, 0, new IntPtr(p.ToInt32() + off), 1); Func<IntPtr, int, float> gf = (p, off) => { var a = new float[1]; Marshal.Copy(new IntPtr(p.ToInt32() + off), a, 0, 1); return a[0]; };
    Marshal.WriteIntPtr(esi, 0x1C, ship); Marshal.WriteIntPtr(ship, 0x538, cls); var rnd = new Random(5); int bad = 0; double worst = 0;
    for (int t = 0; t < n; t++) { double yw = rnd.NextDouble() * 6.28, rl = (rnd.NextDouble() - 0.5) * 0.8, pt = (rnd.NextDouble() - 0.5) * 0.2; double cy = Math.Cos(yw), sy = Math.Sin(yw), cr = Math.Cos(rl), sr = Math.Sin(rl), cp = Math.Cos(pt), spt = Math.Sin(pt); double[] W = { sy * cp, spt, cy * cp }, R0 = { cy, 0, -sy }, U0 = { W[1] * R0[2] - W[2] * R0[1], W[2] * R0[0] - W[0] * R0[2], W[0] * R0[1] - W[1] * R0[0] }, R = new double[3], U = new double[3]; for (int i = 0; i < 3; i++) { R[i] = cr * R0[i] + sr * U0[i]; U[i] = cr * U0[i] - sr * R0[i]; }
      double sc = t % 3 == 0 ? 30 : 5; double[] v = { (rnd.NextDouble() - 0.5) * sc, (rnd.NextDouble() - 0.5) * 2, (rnd.NextDouble() - 0.5) * sc }, om = { (rnd.NextDouble() - 0.5) * 0.1, (rnd.NextDouble() - 0.5) * 0.6, (rnd.NextDouble() - 0.5) * 0.1 }; double mass = 100 + rnd.NextDouble() * 60000;
      for (int i = 0; i < 3; i++) { pf(sp, 0xB8 + 4 * i, R[i]); pf(sp, 0xC8 + 4 * i, U[i]); pf(sp, 0xD8 + 4 * i, W[i]); pf(sp, 0x98 + 4 * i, v[i]); pf(sp, 0x240 + 4 * i, om[i]); pf(esi, 0x384 + 4 * i, 1000 * (i + 1)); } pf(cls, 0xB0, mass); fn(esi, sp); var x = Model(R, U, W, v, om, mass, k, amax, lim); for (int i = 0; i < 3; i++) { double err = Math.Abs(gf(esi, 0x384 + 4 * i) - 1000 * (i + 1) - x[i]), tol = 0.01 + 2e-4 * Math.Abs(x[i]) + 0.002 * k * mass * 1e-2; if (err > tol) bad++; worst = Math.Max(worst, err / (1 + Math.Abs(x[i]))); } if (Math.Abs(gf(new IntPtr((int)(sav + 16)), 0) - gf(esi, 0x384)) > 1e-3 * Math.Abs(gf(esi, 0x384)) + 1e-3) bad++; }
    return string.Format("{0} frames, {1} wrong, worst {2:E2}, code {3} bytes", n, bad, worst, c.Length);
  }
  // roll response: I = mass * width^2/12 * 1.3, stiffness S (1/s^2 * m) unknown, damping ratio 0.25
  public static string Sim(float k, float amax, float lim) { var s = new System.Text.StringBuilder(); foreach (double S in new[] { 6.0, 12, 25, 50, 100 }) { s.AppendFormat("S {0,4}: ", S); foreach (double a in new[] { 0.1, 0.25, 0.5, 1.0, 2.0 }) { double I = 18 * 18 / 12.0 * 1.3, th = 0, w = 0, mx = 0, c = 0.5 * Math.Sqrt(S * I); double dt = 1 / 60.0; for (int i = 0; i < 60 * 90; i++) { double ramp = Math.Min(1, i * dt / 4) * Math.Min(a, amax); double f = Math.Max(0, Math.Min(1, 1 - Math.Sin(th) / Math.Sin(lim * Math.PI / 180))); w += dt * (k * ramp * f - S * Math.Sin(th) - c * w) / I; th += dt * w; mx = Math.Max(mx, th); } s.AppendFormat("a={0}: {1:F1} (max {2:F1})  ", a, th * 57.3, mx * 57.3); } s.Append("\n"); } return s.ToString(); }
}