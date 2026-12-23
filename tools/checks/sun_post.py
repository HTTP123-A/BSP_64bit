"""Offline V7 shader and draw gate checks. Run on Windows with Python."""
import ctypes as ct
ct.windll.kernel32.SetErrorMode(3)

from pathlib import Path


host = Path(__file__).resolve().parents[2] / "src/x64/renderer/src/host_dx11"
cpp = (host / "bsp_r4host.cpp").read_text(encoding="utf8")
post = (host / "bsp_r4host_post.inl").read_text(encoding="utf8").split("namespace sunpost {")[1]


def shaders():
    src = post.split('R"(')[1].split(')"')[0].encode()
    for entry in (b"mask", b"shafts"):
        code, error = ct.c_void_p(), ct.c_void_p()
        hr = ct.windll.d3dcompiler_47.D3DCompile(
            src, ct.c_size_t(len(src)), b"sun", None, None, entry, b"ps_5_0",
            1 << 15, 0, ct.byref(code), ct.byref(error))
        if hr < 0:
            if error:
                table = ct.cast(error, ct.POINTER(ct.POINTER(ct.c_void_p))).contents
                message = ct.WINFUNCTYPE(ct.c_char_p, ct.c_void_p)(table[3])(error)
                raise SystemExit(message.decode())
            raise SystemExit(f"D3DCompile failed {hr}")
        print(entry.decode(), "ps_5_0 OK")


def gate(text):
    # Follow the early returns, the per-frame latch and both draw dispatchers.
    capture = text.split("static void capture(const float* m,")[1].split("namespace v5")[0]
    required = [
        "fade = 0;",
        "if (!m || !(light[1] > 0 && color[0] + color[1] + color[2] > 0.45f)) return;",
        "if (!(w > 0 && fabsf(x) < w && fabsf(y) < w)) return;",
        "frame = g_frame;", "fade = std::min",
    ]
    pos = 0
    for token in required:
        index = capture.find(token, pos)
        if index < 0:
            return False
        pos = index + len(token)
    latch = 'if (g_v.postSun && sunpost::frame == g_frame && sunpost::fade > 0 && (g_v.sunGlare || g_v.sunRays) && ps.name.rfind("hdrfinalpass", 0) == 0) sunpost::pending = true;'
    return (latch in " ".join(text.split()) and text.count("sunpost::pending = true") == 1
            and text.count("if (sunpost::pending) sunpost::draw();") == text.count("sunpost::draw();") == 2
            and "pending = false;" in post and "ready((w+3)/4, (h+3)/4)" in post
            and post.count("fsQuad(") == 3 and "i < 32" in post)


def check(text):
    if not gate(text):
        raise ValueError("FAIL off-screen gate: possible +3 draws, +4,147,200 radial taps (~0.25 ms estimated)")


if __name__ == "__main__":
    shaders()
    check(cpp)
    print("Off-screen, horizon, weak light: 0 extra draws (static)")
    for plant in (" && fabsf(x) < w && fabsf(y) < w", "sunpost::fade > 0 &&", "if (sunpost::pending) "):
        try:
            check(cpp.replace(plant, ""))
        except ValueError as exc:
            print("Plant caught:", exc)
        else:
            raise SystemExit("Missed plant " + plant)
