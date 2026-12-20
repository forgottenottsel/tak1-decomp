#include "ps2_vu0_mmi.h"

f32 func_001DBE18(s32 a0, f32 f12, f32 f13)
{
  s32 a0_1 = 0;
  unsigned long long at = 0;
  s32 at_1 = 0;
  s32 v0 = 0;
  s32 v0_1 = 0;
  s32 v0_2 = 0;
  s32 v1 = 0;
  f32 f0 = 0.0f;
  f32 f1 = 0.0f;
  int fcc = 0;
  int c6 = 0;
(void)c6;
  (void) fcc;
  (void) a0_1;
  (void) at;
  (void) at_1;
  (void) v0;
  (void) v0_1;
  (void) v0_2;
  (void) v1;
  (void) f0;
  (void) f1;
  (void) a0;
  (void) f12;
  (void) f13;
  at_1 = ((s32) 0x38d10000U) | 0xb717;
  f1 = 9.99999975e-05f;
  f0 = __builtin_fabsf(f12);
  v1 = *((s32 *) PS2_PTR(a0 + 156));
  if (!(!(f0 < f1)))
  {
    f12 = 0.0f;
  }
  fcc = f0 < f1;
  f0 = -f12;
  f1 = *((f32 *) PS2_PTR((*((s32 *) PS2_PTR(v1 + 12))) + 0));
  *((s8 *) PS2_PTR(v1 + 1304)) = 0;
  f0 = f0 * f1;
  *((f32 *) PS2_PTR(v1 + 1300)) = f0;
  a0_1 = *((s32 *) PS2_PTR(a0 + 156));
  {
    int c18 = (*((u8 *) PS2_PTR(a0_1 + 1415))) == 0;
    if (c18)
    {
      v0_2 = *((s32 *) PS2_PTR(a0_1 + 12));
      goto L_001dbe70;
    }
  }
  *((s32 *) PS2_PTR(a0_1 + 1308)) = 0;
  return f0;
  L_001dbe70:
  ;

  ;
  f0 = *((f32 *) PS2_PTR(v0_2 + 8));
  f0 = (*((f32 *) PS2_PTR(a0_1 + 1308)) = f13 * f0);
  return f0;
  return 0.0f;
}
