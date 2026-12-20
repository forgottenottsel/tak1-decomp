#include "ps2_vu0_mmi.h"

s32 func_002DCEA8(s32 a0, s32 a1)
{
  s32 v0 = 0;
  s32 v1 = 0;
  (void) v0;
  (void) v1;
  (void) v0;
  (void) a0;
  (void) a1;
  v1 = *((s32 *) PS2_PTR(a0 + 164));
  PS2_VU0_QMTC2(vf5, a1);
  v0 = v1 + 16;
  PS2_VU0_LQC2(vf4, 16, v1);
  PS2_VU0_LQC2(vf3, 48, v0);
  PS2_VU0_LQC2(vf2, 16, v0);
  PS2_VU0_LQC2(vf1, 32, v0);
  PS2_VU0_ABC(mul, x, xyzw, vf4, vf5);
  PS2_VU0_ABC(madd, y, xyzw, vf2, vf5);
  PS2_VU0_ABC(madd, z, xyzw, vf1, vf5);
  PS2_VU0_VBC(madd, w, xyzw, vf5, vf3, vf0);
  PS2_VU0_QMFC2(v0, vf5);
  return v0;
  return 0;
}
void func_0030C308(s32 a0, s32 a1)
{
  s32 v0 = 0;
  s32 v1 = 0;
  f32 f0 = 0.0f;
  (void) v0;
  (void) v1;
  (void) f0;
  (void) a0;
  f0 = 7;
  (void) a1;
  {
    int c0 = a1 != 0;
    if (c0)
    {
      goto L_0030c398;
    }
  }
  v0 = *((s32 *) PS2_PTR(a0 + 1360));
  v1 = f0;
  if (v0 == 0)
  {
    goto L_0030c320;
  }
  v1 = *((s32 *) PS2_PTR(v0 + 64));
  L_0030c320:
  ;

  ;
  v0 = v1 & 0x1;
  if (v0 == 0)
  {
    v0 = v1 & 0x2;
    goto L_0030c34c;
  }
  v0 = v1 & 0x2;
  f0 = 0.0f;
  PS2_VU0_LQC2(vf1, 128, a0);
  PS2_VU0_CTC2(((union 
  {
    f32 f;
    s32 i;
  }){f0}).i, 21);
  PS2_VU0_VNOP();
  PS2_VU0_VI(add, x, vf1, vf0);
  PS2_VU0_SQC2(vf1, 128, a0);
  v0 = v1 & 0x2;
  L_0030c34c:
  ;

  ;
  if (v0 == 0)
  {
    v0 = v1 & 0x4;
    goto L_0030c374;
  }
  v0 = v1 & 0x4;
  f0 = 0.0f;
  PS2_VU0_LQC2(vf1, 128, a0);
  PS2_VU0_CTC2(((union 
  {
    f32 f;
    s32 i;
  }){f0}).i, 21);
  PS2_VU0_VNOP();
  PS2_VU0_VI(add, y, vf1, vf0);
  PS2_VU0_SQC2(vf1, 128, a0);
  v0 = v1 & 0x4;
  L_0030c374:
  ;

  ;
  {
    int c27 = v0 == 0;
    if (c27)
    {
      goto L_0030c398;
    }
  }
  f0 = 0.0f;
  PS2_VU0_LQC2(vf1, 128, a0);
  PS2_VU0_CTC2(((union 
  {
    f32 f;
    s32 i;
  }){f0}).i, 21);
  PS2_VU0_VNOP();
  PS2_VU0_VI(add, z, vf1, vf0);
  PS2_VU0_SQC2(vf1, 128, a0);
  L_0030c398:
  ;

  ;
  *((s8 *) PS2_PTR(a0 + 1314)) = a1;
  return;
}
s32 func_0039AA00(s32 a0, s32 a1, s32 a2)
{
  s32 v0 = 0;
  s32 v1 = 0;
  (void) v0;
  (void) v1;
  (void) a0;
  (void) a1;
  (void) a2;
  v1 = *((s32 *) PS2_PTR(a2 + 0));
  v0 = (s32) 0x2000000U;
  v0 = v1 & v0;
  a0 = (s32) 0x60000U;
  if (v0 == 0)
  {
    goto L_0039aa28;
  }
  v0 = v1 & a0;
  if (v0 == 0)
  {
    v0 = v1 | a0;
    goto L_0039aa28;
  }
  v0 = v1 | a0;
  *((s32 *) PS2_PTR(a2 + 0)) = v0;
  L_0039aa28:
  ;

  v1 = *((s32 *) PS2_PTR(a2 + 0));
  ;
  a1 = (s32) 0x10000U;
  v0 = v1 & a1;
  a0 = (s32) 0x20000U;
  if (v0 == 0)
  {
    goto L_0039aa60;
  }
  v0 = (s32) 0xfffe0000U;
  v0 = v0 | 0xffff;
  v0 = v1 & v0;
  v0 = v0 | a0;
  v1 = v0 & a1;
  *((s32 *) PS2_PTR(a2 + 0)) = v0;
  if (v1 == 0)
  {
    goto L_0039aa60;
  }
  v0 = 48;
  v1 = 32;
  if (0 == 0)
  {
    goto L_0039aa78;
  }
  L_0039aa60:
  ;

  ;
  v0 = *((s32 *) PS2_PTR(a2 + 0));
  v1 = (s32) 0x20000U;
  v0 = v0 & v1;
  if (v0 == 0)
  {
    v0 = 32;
    goto L_0039aa84;
  }
  v0 = 32;
  v1 = 1024;
  L_0039aa78:
  ;

  ;
  *((s32 *) PS2_PTR(a2 + 8)) = v0;
  *((s32 *) PS2_PTR(a2 + 12)) = v1;
  if (0 == 0)
  {
    goto L_0039aa8c;
  }
  L_0039aa84:
  ;

  ;
  v0 = 64;
  *((s32 *) PS2_PTR(a2 + 8)) = (int) v0;
  L_0039aa8c:
  ;

  ;
  v0 = *((s32 *) PS2_PTR(a2 + 8));
  v1 = (s32) 0x30000U;
  v1 = v1 | 0x7000;
  a0 = 14;
  v0 = v0 | v1;
  *((s32 *) PS2_PTR(a2 + 16)) = a0;
  *((s32 *) PS2_PTR(a2 + 8)) = v0;
  return v0;
  return 0;
}
