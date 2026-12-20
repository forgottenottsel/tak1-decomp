#include "ps2_types.h"

#ifndef OPENTAK_I2P
#if defined(__mips__)
#define OPENTAK_I2P(T, x) ((T)(x))
#define OPENTAK_P2I(T, x) ((T)(x))
#define OPENTAK_ADDR(x) (x)
#else
#define OPENTAK_I2P(T, x) ((T)(uintptr_t)(x))
#define OPENTAK_P2I(T, x) ((T)(uintptr_t)(x))
static inline u8 *opentak_addr_ptr(const void *p) { volatile uintptr_t v = (uintptr_t)p; return (u8 *)v; }
#define OPENTAK_ADDR(x) opentak_addr_ptr((const void *)(x))
#endif
#endif

extern const void *av1_fn_002a16d8(const u8 *a0, s32 key);
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_001514f0(void *, s32);
extern s32 av1_fn_002a1658(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0030d7f8(void);
extern s32 av1_fn_00353ed0(s32 p0);
extern u8 *av1_fn_002be098(s32 a0, s32 a1);
extern u8 av1_g_003e5700[];
extern u8 av1_g_00400a50[];
extern u8 av1_g_00400b18[];
extern u8 av1_g_00400b38[];
extern u8 av1_g_00400be0[];
extern void av1_fn_0014f920(u8 *a0, u8 *a1);
extern void av1_fn_001584a8(s32 a0, s32 a1, s32 a2, f32 f12);
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_002e85d0(void);
extern void av1_fn_002e8de8(s32 a0, f32 f12, s32 a1);
extern void av1_fn_002e9bb8(s32 a0);
extern void av1_fn_00396578(s32 a0, s32 a1, s32 a2);

void func_00151DB0(s32 a0, s32 **arg1) {
#if !defined(__mips__)
    (void)a0;
#endif
    s32 *temp = *arg1;
    if (temp != 0) {
        av1_fn_0014f920(OPENTAK_I2P(u8 *, *temp), (u8 *)temp);
        *arg1 = 0;
    }
}
void *func_001579B0(void *arg0) {
    av1_fn_0030d7f8();
    (*(s32 **)((u8 *)(arg0) + (0x1F0))) = (s32 *)av1_g_00400b38;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_00400b18;
    (*(s32 **)((u8 *)(arg0) + (0x51C))) = (s32 *)av1_g_00400a50;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_00400be0;
    av1_fn_001514f0(((u8 *)(arg0)) + 0x650, 0);
    (*(s32 *)((u8 *)(arg0) + (0x784))) = 0;
    return arg0;
}
void func_001668E0(s32 a0, s32 a1) {
    f32 f = av1_fn_002be0f8(a0, a1);
    u8 *v = av1_fn_002be098(a0, a1);
    s32 t = *(s32 *)(OPENTAK_I2P(u8 *, a0) + 0xC8);
    if (v != 0) {
        av1_fn_001584a8(t, *(s32 *)(v + 0x1B4), 0, f);
    } else {
        av1_fn_001584a8(t, 0, 0, f);
    }
}
void func_00166BD0(s32 a0, s32 a1) {
    f32 f = av1_fn_002be0f8(a0, a1);
    u8 *v = av1_fn_002be098(a0, a1);
    s32 t = *(s32 *)(OPENTAK_I2P(u8 *, a0) + 0xC8);
    if (v != 0) {
        av1_fn_001584a8(t, *(s32 *)(v + 0x1B4), 1, f);
    } else {
        av1_fn_001584a8(t, 0, 1, f);
    }
}
s32 func_002A15C0(u8 *arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s2;

    var_s2 = 0;
    var_s0 = *(s32 *)(arg0 + 0x10);
    do {
        if (av1_fn_002a16d8(arg0, var_s0) == 0) {
            var_s2 = 1;
        } else {
            var_s0 += 1;
        }
    } while (var_s2 == 0);
    if (*(s32 *)(arg0 + 8) < var_s0) {
        return 0;
    }
    *(s32 *)(arg0 + 0x10) = var_s0 + 1;
    return av1_fn_002a1658(OPENTAK_P2I(s32, arg0), arg1, var_s0);
}
void func_002E8578(s32 a0, f32 f12, s32 a1) {
    av1_fn_002e85d0();
    av1_fn_002e8de8(a0, f12, a1);
    av1_fn_002e9bb8(a0);
}
s32 func_0034AE90(void *arg0)
{
  s32 *var_v0;
  s32 var_a0;
  s32 var_s0;
  s32 var_s1;
  s32 new_var;
  void *temp_v1;
  var_s0 = 0;
  new_var = 0;
  var_s1 = new_var;
  if ((*((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x184)))) + 4))) > new_var)
  {
    do
    {
      temp_v1 = *((void **) (((u8 *) arg0) + 0x184));
      var_a0 = var_s0;
      if (var_s0 >= 0)
      {
        if (var_s0 >= (*((s32 *) (((u8 *) temp_v1) + 4))))
        {
          var_v0 = (void *) 0;
        }
        else
        {
          goto block_6;
        }
      }
      else
      {
        var_a0 = (*((s32 *) (((u8 *) temp_v1) + 4))) - 1;
        block_6:
        var_v0 = OPENTAK_I2P(s32 *, ((*((s32 *) (((u8 *) temp_v1) + new_var))) + (var_a0 * 4)));
      }
      var_s0 += 1;
      var_s1 += av1_fn_00353ed0(*var_v0);
    }
    while (var_s0 < (*((s32 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x184)))) + 4))));
  }
  return var_s1;
}
void func_00368AB8(void *arg0) {
    s32 temp;
    if (*(s32 *)((u8 *)arg0 + 8) != 0) {
        u8 *base = av1_g_003e5700;
        s32 a0v = *(s32 *)(base + 0x60) - 0x80;
        s32 a1v = (*(s32 *)(base + 0x68) - a0v) * 2;
        temp = *(s32 *)((u8 *)arg0 + 8);
        av1_fn_00396578(a0v, a1v, temp);
        av1_fn_0021d098(*(s32 *)((u8 *)arg0 + 8));
        *(s32 *)((u8 *)arg0 + 8) = 0;
    }
}
