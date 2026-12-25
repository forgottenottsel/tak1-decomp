#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0022a6e0(s32 self, const char *fmt, ...);
extern s32 av1_fn_0022a730(s32 self, const char *fmt, ...);
extern s32 av1_fn_0022aae0(s32 self, s32 name);
extern s32 av1_fn_0022f250(s32 context, s32 *iter);
extern const char av1_g_0040e3a0[];
extern const char av1_g_0040e3c0[];
extern const char av1_g_0040e3d8[];
extern const char av1_g_0040e3f0[];
extern const char av1_g_0040e410[];
extern const char av1_g_0040e428[];
extern const char av1_g_0040e448[];
extern const char av1_g_00428538[];
extern const char av1_g_00428540[];

#define W_22c708(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define VCALL_22c708(ret, args, o, off) PS2_CALLFN(ret, args, W_22c708(W_22c708(o, 4), (off) + 4))
#define VTHIS_22c708(o, off) ((o) + *(s16 *)PS2_PTR(W_22c708(o, 4) + (off)))

static __inline__ s32 var_type_22c708(s32 var) {
    return VCALL_22c708(s32, (s32), var, 0x18)(VTHIS_22c708(var, 0x18));
}
static __inline__ s32 var_name_22c708(s32 var) {
    return VCALL_22c708(s32, (s32), var, 0x10)(VTHIS_22c708(var, 0x10));
}
static __inline__ s32 var_print_22c708(s32 var, char *out, s32 max) {
    return VCALL_22c708(s32, (s32, s32, s32), var, 0x28)(VTHIS_22c708(var, 0x28), PS2_ADDR(out), max);
}

/* Console command: lists every variable of the named context (or the current one) with its type and value. */
s32 func_0022C708(s32 self, s32 args, s32 name) {
    char value[4096];
    s32 iter[1];
    s32 saved = W_22c708(self, 0x10);
    s32 script;
    s32 var;
    (void)args;

    if (*(s8 *)PS2_PTR(name) != 0 && av1_fn_0022aae0(self, name) == 0) {
        av1_fn_0022a730(self, av1_g_0040e3a0, name);
        return 0;
    }
    av1_fn_0022a6e0(self, av1_g_0040e3c0, W_22c708(self, 0x10));
    script = W_22c708(W_22c708(self, 0x10), 0x24);
    av1_fn_0022a6e0(self, av1_g_0040e3d8, script != 0 ? script : PS2_ADDR(av1_g_00428540));
    iter[0] = 0;
    while ((var = av1_fn_0022f250(W_22c708(self, 0x10), iter)) != 0) {
        if ((W_22c708(var, 0) >> 1) & 1)
            av1_fn_0022a6e0(self, av1_g_0040e3f0, var_type_22c708(var), var_name_22c708(var));
        else if (var_print_22c708(var, value, 4095) == 0)
            av1_fn_0022a6e0(self, av1_g_0040e410, var_type_22c708(var), var_name_22c708(var));
        else if ((W_22c708(var, 0) >> 3) & 1)
            av1_fn_0022a6e0(self, av1_g_0040e428, var_type_22c708(var), var_name_22c708(var), value);
        else
            av1_fn_0022a6e0(self, av1_g_0040e448, var_type_22c708(var), var_name_22c708(var), value);
    }
    av1_fn_0022a6e0(self, av1_g_00428538);
    W_22c708(self, 0x10) = saved;
    return 1;
}
