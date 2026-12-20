#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_004283ac;
extern s32 av1_gp_004283ac;
extern s32 av1_gp_00429064;
extern u8 av1_g_003e5970[];
extern u8 av1_g_00429068[];
extern u8 av1_g_00429070[];
extern u8 av1_g_00429078[8];
extern u8 av1_g_00429080[16];
extern void *av1_fn_0022ad28(s32 a0, u8 *a1, u8 *a2);
extern s32 av1_fn_0022ba38(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4, s32 a5, s32 a6);
extern s32 av1_fn_0022bcd8(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0022b5c0(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f12);
extern void av1_fn_0022af58(s32 a0, u8 *a1);
extern void av1_fn_0022a950(s32 a0, u8 *a1);
extern s32 av1_fn_00270b10(u8 *a0, u8 *a1, s32 a2);
s32 func_0026FF00(u8 *o, u8 *name, u8 *a2, s32 a3)
{
  u8 *flare = av1_g_00429068;
  av1_fn_0022ad28(av1_g_004283ac, flare, name);
  av1_fn_0022ba38(av1_g_004283ac, flare, av1_g_00429070, o + 0x10, 0, -1, 0);
  av1_fn_0022bcd8(av1_g_004283ac, flare, av1_g_00429078, o + 0x20, 0, 0, -1, 0);
  av1_fn_0022b5c0(av1_g_004283ac, flare, av1_g_00429080, o + 0x48, 0, 0, -1, 0, 1.0f);
  if (name && (*((s8 *) name)))
  {
    av1_fn_0022af58(av1_gp_004283ac, flare);
    av1_fn_0022a950(av1_g_004283ac, flare);
  }
  if (0 == (*((u8 *) (o + 0x10))))
  {
    return 1;
  }
  if (a2 == 0)
  {
    a2 = av1_g_003e5970;
    a3 = av1_gp_00429064;
  }
  return av1_fn_00270b10(o, a2, a3);
}
