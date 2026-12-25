#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042a024[];
void func_002C58B8(s32 a0, s32 a1)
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
  v0 = (s32) 0x430000U;
  v1 = *((s32 *) PS2_PTR(a0 + 56));
  f0 = *((f32 *) PS2_PTR(PS2_ADDR(av1_g_0042a024)));
  if (v1 <= 0)
  {
    goto L_002c5938;
  }
  PS2_VU0_QMTC2(vf6, a1);
  a0 = a0 + 60;
  PS2_VU0_VBC(max, w, xyzw, vf7, vf0, vf0);
  do
  {
    v0 = *((s32 *) PS2_PTR(a0 + 0));
    {
      int c9 = v0 == 0;
      if (c9)
      {
        v1 = v1 + (-1);
        goto L_002c5930;
      }
    }
    PS2_VU0_LQC2(vf5, 48, v0);
    PS2_VU0_LQC2(vf4, 0, v0);
    PS2_VU0_LQC2(vf3, 16, v0);
    PS2_VU0_LQC2(vf2, 32, v0);
    PS2_VU0_ABC(mul, x, xyzw, vf4, vf6);
    PS2_VU0_ABC(madd, y, xyzw, vf3, vf6);
    PS2_VU0_ABC(madd, z, xyzw, vf2, vf6);
    PS2_VU0_VBC(madd, w, xyzw, vf1, vf5, vf0);
    PS2_VU0_V3(mul, xyzw, vf1, vf1, vf1);
    PS2_VU0_ABC(add, y, x, vf1, vf1);
    PS2_VU0_VBC(madd, z, x, vf1, vf7, vf1);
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
      goto L_002c592c;
    }
    L_002c592c:
    ;

    ;
    v1 = v1 + (-1);
    L_002c5930:
    ;

    ;
    a0 = a0 + 4;
  }
  while (v1 != 0);
  L_002c5938:
  ;

  ;
  return;
}
