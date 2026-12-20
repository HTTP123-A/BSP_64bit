using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

// Chunk tree of a .mmod. Chunk = u32 nameLen, name, u32 size, payload.
// A payload is either raw bytes (Raw) or Head bytes followed by child chunks (Kids).
// Only known container names are opened, and only when the children end exactly on the payload end.
public class Chunk {
    public string Name; public byte[] Raw; public byte[] Head; public List<Chunk> Kids; public int Offset;
    static readonly Encoding L1 = Encoding.GetEncoding(28591);
    static readonly HashSet<string> Containers = new HashSet<string> { "MMOD", "Resource", "Hierarchy", "Item", "Mesh", "MatrixIndexedMesh", "Aux" };

    static bool TryHeader(byte[] b, int o, int end, out string name, out int data, out int size) {
        name = null; data = 0; size = 0;
        if (o + 8 > end) return false;
        uint n = BitConverter.ToUInt32(b, o); if (n < 2 || n > 64 || (long)o + 8 + n > end) return false;
        for (int i = 0; i < n; i++) { byte c = b[o + 4 + i]; if (c < 32 || c > 126) return false; }
        uint s = BitConverter.ToUInt32(b, o + 4 + (int)n); data = o + 8 + (int)n;
        if ((long)data + s > end) return false;
        name = L1.GetString(b, o + 4, (int)n); size = (int)s; return true;
    }
    static Chunk Parse(byte[] b, string name, int data, int size, int depth) {
        var c = new Chunk { Name = name, Offset = data }; int end = data + size;
        if (size > 8 && Containers.Contains(name)) {
            foreach (int skip in new[] { 0, 4, 8, 12, 16 }) {
                var kids = new List<Chunk>(); int o = data + skip; bool ok = true;
                while (o < end) { string n; int d, s; if (!TryHeader(b, o, end, out n, out d, out s)) { ok = false; break; } kids.Add(Parse(b, n, d, s, depth + 1)); o = d + s; }
                if (ok && kids.Count > 0) { c.Head = new byte[skip]; Array.Copy(b, data, c.Head, 0, skip); c.Kids = kids; return c; }
            }
        }
        c.Raw = new byte[size]; Array.Copy(b, data, c.Raw, 0, size); return c;
    }
    public static Chunk Load(string path) {
        var b = File.ReadAllBytes(path); string n; int d, s;
        if (!TryHeader(b, 0, b.Length, out n, out d, out s) || d + s != b.Length) throw new Exception("not a whole-file chunk: " + path);
        return Parse(b, n, d, s, 0);
    }
    public int PayloadSize() { if (Kids == null) return Raw.Length; int t = Head.Length; foreach (var k in Kids) t += 8 + k.Name.Length + k.PayloadSize(); return t; }
    void Write(BinaryWriter w) {
        w.Write((uint)Name.Length); w.Write(L1.GetBytes(Name)); w.Write((uint)PayloadSize());
        if (Kids == null) w.Write(Raw); else { w.Write(Head); foreach (var k in Kids) k.Write(w); }
    }
    public byte[] ToBytes() { var ms = new MemoryStream(); var w = new BinaryWriter(ms); Write(w); w.Flush(); return ms.ToArray(); }
    public Chunk Kid(string n) { if (Kids != null) foreach (var k in Kids) if (k.Name == n) return k; return null; }

    // "OK" when re-serialising gives the identical file, otherwise the first difference.
    public static string RoundTrip(string path) {
        try { var a = File.ReadAllBytes(path); var b = Load(path).ToBytes();
            if (a.Length != b.Length) return "LEN " + a.Length + " vs " + b.Length;
            for (int i = 0; i < a.Length; i++) if (a[i] != b[i]) return "DIFF @" + i;
            return "OK"; } catch (Exception e) { return "ERR " + e.Message; }
    }
}
