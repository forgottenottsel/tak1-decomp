#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002079c8(void);
extern u8 av1_g_004027e8[];
extern u8 av1_g_004028d0[];
extern u8 av1_g_004028e8[];
extern u8 av1_g_00426330[];
extern u8 av1_g_00426338[];
extern u8 av1_g_00426340[];
s32 func_001D5028(s32 a0)
{
  typedef struct OPENTAK_MAY_ALIAS
  {
    s32 w[2];
  } blk8_4;
  s32 a0_1 = 0;
  s32 a0_2 = 0;
  s32 a1_1 = 0;
  s32 a3_1 = 0;
  s32 a3_2 = 0;
  s32 s0 = 0;
  s32 t0_1 = 0;
  s32 v0 = 0;
  s32 v0_1 = 0;
  s32 v0_2 = 0;
  s32 v0_3 = 0;
  s32 v1 = 0;
  s32 v1_1 = 0;
  s32 v1_2 = 0;
  s32 v1_3 = 0;
  ps2_u128 stk_[3];
  (void) a0_1;
  (void) a0_2;
  (void) a1_1;
  (void) a3_1;
  (void) a3_2;
  (void) s0;
  (void) t0_1;
  (void) v0;
  (void) v0_1;
  (void) v0_2;
  (void) v0_3;
  (void) v1;
  (void) v1_1;
  (void) v1_2;
  (void) v1_3;
  (void) a0;
  s0 = a0;
  v0 = av1_fn_002079c8();
  a0_1 = (s32) 0x420000U;
  v1 = (s32) 0x400000U;
  v0_1 = (s32) 0x400000U;
  v1_1 = PS2_ADDR(av1_g_004027e8);
  t0_1 = PS2_ADDR(av1_g_00426330);
  *((blk8_4 *) (((u8 *) stk_) + 0)) = *((blk8_4 *) PS2_PTR(t0_1 + 0));
  v0_2 = PS2_ADDR(av1_g_004028e8);
#if defined(__mips__)
  if (av1_g_00426338 && av1_g_00426338)
  {
  }
#endif
  *((s32 *) PS2_PTR(s0 + 4)) = v1_1;
  a1_1 = (s32) 0x420000U;
  *((s32 *) PS2_PTR(s0 + 160)) = v0_2;
  v1_2 = (s32) 0x400000U;
  *((s32 *) PS2_PTR(s0 + 164)) = s0;
  v1_3 = PS2_ADDR(av1_g_004028d0);
  *((blk8_4 *) PS2_PTR(s0 + 168)) = *((blk8_4 *) (((u8 *) stk_) + 0));
  a3_1 = PS2_ADDR(av1_g_00426338);
  *((blk8_4 *) (((u8 *) stk_) + 16)) = *((blk8_4 *) PS2_PTR(a3_1 + 0));
  a0_2 = (s32) 0x420000U;
  *((s32 *) PS2_PTR(s0 + 176)) = v1_3;
  v0_3 = s0;
  *((s32 *) PS2_PTR(s0 + 180)) = s0;
  *((blk8_4 *) PS2_PTR(s0 + 184)) = *((blk8_4 *) (((u8 *) stk_) + 16));
  a3_2 = PS2_ADDR(av1_g_00426340);
  *((blk8_4 *) (((u8 *) stk_) + 32)) = *((blk8_4 *) PS2_PTR(a3_2 + 0));
  *((s32 *) PS2_PTR(s0 + 192)) = v1_3;
  *((s32 *) PS2_PTR(s0 + 196)) = s0;
  *((blk8_4 *) PS2_PTR(s0 + 200)) = *((blk8_4 *) (((u8 *) stk_) + 32));
  return v0_3;
  return 0;
}
