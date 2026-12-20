#include "ps2_vu0_mmi.h"

s32 func_002BC398(s32 a0, s32 a1, s32 a2)
{
  s32 a0_1 = 0;
  s32 a0_2 = 0;
  s32 a1_1 = 0;
  s32 a1_2 = 0;
  s32 a2_1 = 0;
  s32 v0 = 0;
  s32 v0_1 = 0;
  s32 v0_2 = 0;
  s32 v0_3 = 0;
  s32 v0_4 = 0;
  s32 v0_5 = 0;
  s32 v0_6 = 0;
  s32 v0_7 = 0;
  s32 v0_8 = 0;
  s32 v0_9 = 0;
  s32 v1 = 0;
  s32 v1_1 = 0;
  s32 v1_2 = 0;
  s32 v1_3 = 0;
  s32 v1_4 = 0;
  f32 f0 = 0.0f;
  f32 f1 = 0.0f;
  int c17 = 0;
(void)c17;
  (void) a0_1;
  (void) a0_2;
  (void) a1_1;
  (void) a1_2;
  (void) a2_1;
  (void) v0;
  (void) v0_1;
  (void) v0_2;
  (void) v0_3;
  (void) v0_4;
  (void) v0_5;
  (void) v0_6;
  (void) v0_7;
  (void) v0_8;
  (void) v0_9;
  (void) v1;
  (void) v1_1;
  (void) v1_2;
  (void) v1_3;
  (void) v1_4;
  (void) f0;
  (void) f1;
  (void) a0;
  (void) a1;
  (void) a2;
  a0_2 = *((s32 *) PS2_PTR((a0 + (a1 << 2)) + 240));
  {
    int c3 = a0_2 == 0;
    if (c3)
    {
      a1_2 = *((s8 *) PS2_PTR(a0_2 + 8));
      goto L_002bc3cc;
    }
  }
  {
    int c7 = (*((s32 *) PS2_PTR((*((s32 *) PS2_PTR(a0_2 + 28))) + 56))) == 0;
    if (c7)
    {
      a1_2 = *((s8 *) PS2_PTR(a0_2 + 8));
      goto L_002bc3cc;
    }
  }
  *((s32 *) PS2_PTR(a2 + 0)) = (*((s32 *) PS2_PTR(a2 + 0))) + 4;
  L_002bc3cc:
  ;

  a1_2 = *((s8 *) PS2_PTR(a0_2 + 8));
  ;
  a2_1 = 1;
  if (!((*((u8 *) PS2_PTR(((*((s32 *) PS2_PTR(a0_2 + 52))) + a1_2) + 0))) == a2_1))
  {
    v1_3 = (a1_2 << 2) + (*((s32 *) PS2_PTR(a0_2 + 48)));
    f0 = *((f32 *) PS2_PTR(v1_3 + 0));
    f0 = ((union 
    {
      s32 i;
      f32 f;
    }){(s32) f0}).f;
    *((f32 *) PS2_PTR(v1_3 + 0)) = f0;
    *((s8 *) PS2_PTR(((*((s32 *) PS2_PTR(a0_2 + 52))) + (*((s8 *) PS2_PTR(a0_2 + 8)))) + 0)) = a2_1;
  }
  return 0;
  return 0;
}
