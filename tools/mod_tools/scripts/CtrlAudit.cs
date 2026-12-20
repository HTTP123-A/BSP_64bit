using System;
using System.Collections.Generic;
using System.Text;

// side effects of moving control-item pivots: children, rigid resources, and drawn vertices of other streams on control bones
public static class CtrlAudit {
    public static string Run(string path) { var f = Chunk.Load(path); var H = f.Kid("Hierarchy").Kids; var R = f.Kid("Resource").Kids; PlaneCtrl.Res = R; int res; var m = PlaneCtrl.Skin(f, out res); var cb = PlaneCtrl.CtrlBones(m, H); var sb = new StringBuilder();
        foreach (var kv in cb) { int it = kv.Value; var rs = new List<string>(); foreach (var k in H[it].Kids) if (k.Name == "Resource") { int ri = BitConverter.ToInt32(k.Raw, 0); if (R[ri].Name != "Note") rs.Add(ri + ":" + R[ri].Name); }
            var kids = new List<int>(); for (int i = 0; i < H.Count; i++) if (i != it && PlaneCtrl.Parent(H[i]) == it) kids.Add(i);
            sb.AppendFormat(" bone {0} item {1} {2}: res [{3}] kids [{4}]\n", kv.Key, it, PlaneCtrl.Name(H[it]), string.Join(",", rs), string.Join(",", kids)); }
        // every mesh resource: subsets drawing vertices that sit on control bones, outside the skin stream of subset 0
        for (int r = 0; r < R.Count; r++) { var mm = R[r]; if (mm.Name != "MatrixIndexedMesh") continue; var vs = new List<Chunk>(); var subs = new List<Chunk>(); foreach (var k in mm.Kids) { if (k.Name == "VertexStream") vs.Add(k); else if (k.Name == "Subset") subs.Add(k); }
            int skin = r == res ? Compact.Parse(subs[0]).Stream : -1;
            var bi = PlaneCtrl.BoneItems(mm, H); var ctrlLocal = new HashSet<int>(); for (int b = 0; b < bi.Count; b++) foreach (var kv in cb) if (bi[b] == kv.Value) ctrlLocal.Add(b);
            for (int si = 0; si < subs.Count; si++) { var s = Compact.Parse(subs[si]); if (s.Stream == skin) continue; var v = vs[s.Stream].Raw; int n = BitConverter.ToInt32(v, 0); if (n == 0) continue; int fo = 8 + BitConverter.ToInt32(v, 4), st = (v.Length - fo) / n; if (!Encoding.ASCII.GetString(v, 8, fo - 8).Contains("if41")) continue;
                int c = 0; for (int i = s.V0; i < s.V0 + s.VC && i < n; i++) if (ctrlLocal.Contains((int)BitConverter.ToSingle(v, fo + st * i + st - 4))) c++;
                if (c > 0) sb.AppendFormat(" res {0} subset {1} (stream {2}): {3} drawn verts on control bones\n", r, si, s.Stream, c); } }
        return sb.ToString(); }
}
