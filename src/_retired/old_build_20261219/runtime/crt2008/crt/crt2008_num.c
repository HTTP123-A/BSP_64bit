/* crt2008_num.c (B17 CRT review, claude2 09/12/2026): number <-> text of the exe's CRT for the printf/scanf shim.
** vm64_num.c (job lua_vm_x64, included unchanged) already ports $I10_OUTPUT / _cfltcvt (vm64_fmtnum) and the
** __strgtold12 / _ld12tod path. Added here: the same decimal -> _LDBL12 step with a choice of target format, because
** sscanf("%f") rounds the decimal string ONCE to float (_ld12tof), not through a double.
** Compile as C, link INSTEAD of a separate vm64_num.obj (this file contains it). */
#ifdef _MSC_VER
#pragma warning(push, 3)
#endif
#include "vm64_num.c"
#ifdef _MSC_VER
#pragma warning(pop)
#endif

/* _ld12cvt with the float format: precision 24, exponent -127..128, 8 exponent bits, bias 127 */
static float ld12tof_(const unsigned char *ld) {
  const unsigned ew = rd16(ld + 10);
  const uint32_t sign = (ew & 0x8000) ? 0x80000000u : 0;
  int e = (int)(ew & 0x7FFF) - 0x3FFF, pass;
  uint32_t m[3], sv[3], bexp = 0, u;
  float f;
  m[0] = rd32(ld + 6); m[1] = rd32(ld + 2); m[2] = rd16(ld) << 16;
  if (e == -0x3FFF) {
    m[0] = 0;
  } else {
    const int e0 = e;
    memcpy(sv, m, sizeof m);
    for (pass = 0; ; pass++) {
      /* _RoundMan(man, 24): up only when the round bit and some lower bit are set */
      int carry = 0;
      if ((m[0] & 0x80u) && ((m[0] & 0x7Fu) || m[1] || m[2])) {
        const uint32_t s = m[0] + 0x100u;
        carry = s < m[0];
        m[0] = s;
      }
      m[0] &= 0xFFFFFF80u; m[1] = m[2] = 0;
      if (pass) { shr_man(m, 9); break; }                 /* denormal: second rounding, then the exponent field */
      if (carry) e++;
      if (e < -127 - 24) { m[0] = 0; break; }
      if (e <= -127) { memcpy(m, sv, sizeof m); shr_man(m, -127 - e0); continue; }
      if (e >= 128) { m[0] = 0; bexp = 255; break; }
      bexp = (uint32_t)(e + 127);
      m[0] &= 0x7FFFFFFFu;
      shr_man(m, 8);
      break;
    }
  }
  u = bexp << 23 | sign | m[0];
  memcpy(&f, &u, 4);
  return f;
}

/* [sign] digits [. digits] [(e|E|d|D) [sign] digits] starting at s (no leading white space) -> double (*d) and float
** (*f), each rounded once from the CRT's _LDBL12. Returns 0 when there is no digit. */
int crt2008_parse_num(const char *s, double *d, float *f) {
  unsigned char man[25];
  const char *p = s;
  int neg = 0, nd = 0, dexp = 0, ev = 0, eneg = 0, e, digits = 0;
  uint32_t w[3] = {0, 0, 0};
  unsigned ex = 0x404E;
  L12 ld;
  *d = 0.0; *f = 0.0f;
  if (*p == '+' || *p == '-') neg = *p++ == '-';
  while (*p == '0') { p++; digits = 1; }
  for (; *p >= '0' && *p <= '9'; p++) { digits = 1; if (nd < 25) man[nd++] = (unsigned char)(*p - '0'); else dexp++; }
  if (*p == '.') {
    p++;
    if (nd == 0) for (; *p == '0'; p++) { dexp--; digits = 1; }
    for (; *p >= '0' && *p <= '9'; p++) { digits = 1; if (nd < 25) { man[nd++] = (unsigned char)(*p - '0'); dexp--; } }
  }
  if (!digits) return 0;
  if (*p == 'e' || *p == 'E' || *p == 'd' || *p == 'D') {
    p++;
    if (*p == '+' || *p == '-') eneg = *p++ == '-';
    for (; *p >= '0' && *p <= '9'; p++) { ev = ev * 10 + (*p - '0'); if (ev > 5200) { ev = 5201; break; } }
  }
  if (nd == 0) { if (neg) { *d = -0.0; *f = -0.0f; } return 1; }
  if (nd > 24) { if (man[23] >= 5) man[23]++; nd = 24; dexp++; }
  while (man[nd - 1] == 0) { nd--; dexp++; }
  {
    int i;
    for (i = 0; i < nd; i++) {
      const uint64_t a0 = (uint64_t)w[0] * 10 + man[i];
      const uint64_t a1 = (uint64_t)w[1] * 10 + (a0 >> 32);
      w[2] = w[2] * 10 + (uint32_t)(a1 >> 32); w[1] = (uint32_t)a1; w[0] = (uint32_t)a0;
    }
    while (w[2] == 0) { w[2] = w[1] >> 16; w[1] = w[1] << 16 | w[0] >> 16; w[0] <<= 16; ex -= 16; }
    while (!(w[2] & 0x8000)) { w[2] = w[2] << 1 | w[1] >> 31; w[1] = w[1] << 1 | w[0] >> 31; w[0] <<= 1; ex--; }
    wr32(ld, w[0]); wr32(ld + 4, w[1]); wr32(ld + 8, w[2]); wr16(ld + 10, ex);
  }
  e = (eneg ? -ev : ev) + dexp;
  if (e > 5200) { *d = neg ? -HUGE_VAL : HUGE_VAL; *f = (float)*d; return 1; }
  if (e < -5200) { if (neg) { *d = -0.0; *f = -0.0f; } return 1; }   /* the exe keeps the sign */
  if (e != 0) {
    const unsigned char (*tab)[12] = e > 0 ? i10_pos : i10_neg;
    int pw = e > 0 ? e : -e, g;
    wr16(ld, 0);
    for (g = 0; pw; g++, pw >>= 3) {
      const int last3 = pw & 7;
      if (last3) {
        L12 un;
        const unsigned char *py = tab[7 * g + last3 - 1];
        if (rd16(py) >= 0x8000) { memcpy(un, py, 12); wr32(un + 2, rd32(un + 2) - 1); py = un; }
        ld12mul(ld, py);
      }
    }
  }
  if (neg) wr16(ld + 10, rd16(ld + 10) | 0x8000);
  ld12tod(ld, d);
  *f = ld12tof_(ld);
  return 1;
}
