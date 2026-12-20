#include "ps2_vu0_mmi.h"

s32 func_001C2730(s32 a0, s32 a1, s32 a2, s32 a3)
{
  s32 *new_var;
  s32 v0 = 0;
  (void) v0;
  new_var = &v0;
  (void) a0;
  (void) a1;
  (void) a2;
  (void) a3;
  *((s32 *) PS2_PTR(a0 + 4)) = a1;
  {
    int c1 = a2 == 0;
    v0 = 0;
    if (c1)
    {
      goto L_001c2740;
    }
  }
  v0 = ((u32) 0) < ((u32) a1);
  L_001c2740:
  ;

  ;
  *((s8 *) PS2_PTR(a0 + 10)) = a3;
  *((s8 *) PS2_PTR(a0 + 9)) = v0;
  *((s8 *) PS2_PTR(a0 + 8)) = v0;
  return *new_var;
  return 0;
}
