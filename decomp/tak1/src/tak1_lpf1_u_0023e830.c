#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

s32 func_0023E830(s32 a0, s32 a1)
{
  typedef struct OPENTAK_MAY_ALIAS
  {
    s32 w[3];
  } blk12_4;
  s32 v0 = 0;
  s32 v0_1 = 0;
  s32 v0_2 = 0;
  s32 v1 = 0;
  f32 f0 = 0.0f;
  f32 f1 = 0.0f;
  f32 f2 = 0.0f;
  ps2_u128 stk_[2];
  (void) v0;
  (void) v0_1;
  (void) v0_2;
  (void) v1;
  (void) f0;
  (void) f1;
  (void) f2;
  (void) a0;
  (void) a1;
  v0 = 2;
  {
    int c2 = a1 == 0;
    *((s32 *) PS2_PTR(a0 + 0)) = v0;
    if (c2)
    {
      goto L_0023e8bc;
    }
  }
  *((blk12_4 *) PS2_PTR(a0 + 4)) = *((blk12_4 *) PS2_PTR(a1 + 0));
  *((blk12_4 *) PS2_PTR(a0 + 16)) = *((blk12_4 *) PS2_PTR(a1 + 12));
  v0_1 = a0 + 16;
  v1 = PS2_ADDR(((u8 *) stk_) + 16);
  f1 = *((f32 *) PS2_PTR(v0_1 + 8));
  f2 = *((f32 *) PS2_PTR(v0_1 + 4));
  f0 = *((f32 *) PS2_PTR(a0 + 16));
  ;
  f2 = f2 * f2;
  f0 = f0 * f0;
  *((f32 *) PS2_PTR(PS2_ADDR(((u8 *) stk_) + 24))) = f1 * f1;
  *((f32 *) PS2_PTR(PS2_ADDR(((u8 *) stk_) + 20))) = f2;
  *((f32 *) PS2_PTR(PS2_ADDR(((u8 *) stk_) + 16))) = f0;
  f1 = *((f32 *) PS2_PTR(v1 + 4));
  f2 = *((f32 *) PS2_PTR(v1 + 8));
  f0 = f0 + f1;
  f0 = f0 + f2;
  f0 = __builtin_sqrtf(f0);
  *((f32 *) PS2_PTR(a0 + 28)) = f0;
  L_0023e8bc:
  ;

  ;
  v0_2 = a0;
  return v0_2;
  return 0;
}
