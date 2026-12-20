#include "ps2_vu0_mmi.h"

s32 func_00330270(s32 a0, s32 a1)
{
  s32 v1 = 0;
  s32 a2 = 0;
  s32 a3 = 0;
  s32 v0 = 0;
  int c6 = 0;
  int c15 = 0;
  int c19 = 0;
  (void) a2;
  (void) a3;
  (void) v0;
  (void) v1;
  (void) a0;
  (void) a1;
  v0 = *((s32 *) PS2_PTR(a0 + 64));
  {
    int c1 = v0 == 0;
    if (c1)
    {
      v0 = 0;
      goto L_003302b8;
    }
  }
  {
    int c3 = a1 == 0;
    if (c3)
    {
      v0 = 0;
      goto L_003302b8;
    }
  }
  a3 = *((s32 *) PS2_PTR(v0 + 36));
  c6 = a3 <= 0;
  a2 = 0;
  if (!c6)
  {
    v1 = *((s32 *) PS2_PTR(v0 + 44));
 do { do { v0 = *((s32 *) PS2_PTR(v1 + 0)); { int c11 = a1 == v0; a2 = a2 + 1; if (c11) { goto L_003302cc; } } v0 = a2 < a3; c15 = v0 != 0; v1 = v1 + 4; } while (c15); } while (0);
  }
  v0 = 0;
  L_003302b8:
  ;

  ;
  v0 = v0 & 0xff;
  c19 = v0 != 0;
  if (!c19)
  {
    v0 = *((s32 *) PS2_PTR(a0 + 92));
    return v0;
    L_003302cc:
    ;

    ;
    {
      int c23 = 0 == 0;
      v0 = 1;
      if (c23)
      {
        goto L_003302b8;
      }
    }
  }
  v0 = 0;
  return v0;
  return 0;
}
void func_0034D430(s32 a0, s32 a1)
{
  s32 v0 = 0;
  s32 v1 = 0;
  f32 f0 = 0.0f;
  f32 f1 = 0.0f;
  int fcc = 0;
  (void) fcc;
  (void) v0;
  (void) v1;
  (void) f0;
  (void) f1;
  (void) a0;
  (void) a1;
  v0 = *((s32 *) PS2_PTR(a0 + 16));
  PS2_VU0_QMTC2(vf3, a1);
  PS2_VU0_VBC(max, w, xyzw, vf2, vf0, vf0);
  a1 = *((s32 *) PS2_PTR(a0 + 12));
  PS2_VU0_LQC2(vf1, 16, v0);
  v1 = 1;
  PS2_VU0_V3(sub, xyzw, vf1, vf3, vf1);
  v1 = v1 < a1;
  PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
  PS2_VU0_ABC(add, y, x, vf1, vf1);
  PS2_VU0_VBC(madd, z, x, vf1, vf2, vf1);
  PS2_VU0_QMFC2(v0, vf1);
  f0 = ((union 
  {
    s32 i;
    f32 f;
  }){v0}).f;
  a0 = a0 + 20;
  if (v1 == 0)
  {
    goto L_0034d4b0;
  }
  v1 = a1 + (-1);
  L_0034d470:
  ;

  ;
  v0 = *((s32 *) PS2_PTR(a0 + 0));
  PS2_VU0_LQC2(vf1, 16, v0);
  PS2_VU0_V3(sub, xyzw, vf1, vf3, vf1);
  PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
  PS2_VU0_ABC(add, y, x, vf1, vf1);
  PS2_VU0_VBC(madd, z, x, vf1, vf2, vf1);
  PS2_VU0_QMFC2(v0, vf1);
  f1 = ((union 
  {
    s32 i;
    f32 f;
  }){v0}).f;
  if (f1 < f0)
  {
    fcc = f0;
    fcc = f1 < fcc;
    f0 = f1;
    goto L_0034d4a4;
  }
  L_0034d4a4:
  ;

  ;
  v1 = v1 + (-1);
  a0 = a0 + 4;
  if (v1 != 0)
  {
    goto L_0034d470;
  }
  L_0034d4b0:
  ;

  ;
  return;
}
