#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *s);
extern u8 *av1_gp_004283ac;
extern u8 av1_g_00429f60[];
extern void *av1_fn_0022ad28(u8 *a0, const char *a1, const char *a2);
extern char *av1_fn_0021d208(s32 a0);
extern void av1_fn_0022a950(u8 *a0, const char *a1);
extern void av1_fn_0022af58(u8 *self, const char *key);
extern void av1_fn_00380ef8(char *dst, const char *src);
extern void av1_fn_0038131c(char *dst, const char *src);

typedef struct Vtbl2C5B28 {
    u8 pad0[0x18];
    s16 delta;
    s16 pad1A;
    s32 fn;
} Vtbl2C5B28;

typedef struct Obj2C5B28 {
    u8 pad0[0x18];
    s32 vtbl; /* Vtbl2C5B28 * */
    s32 name; /* char * */
} Obj2C5B28;

void func_002C5B28(void *a0, const char *a1, const char *a2)
{
    Obj2C5B28 *self = (Obj2C5B28 *)a0;
    char buf[128];

    if (a1 != 0 && a1[0] != '\0') {
        self->name = PS2_ADDR(av1_fn_0021d208(av1_fn_00381438(a1) + 1));
        av1_fn_0038131c((char *)PS2_PTR(self->name), a1);
        if (a2 != 0 && a2[0] != '\0') {
            av1_fn_0038131c(buf, a2);
            av1_fn_00380ef8(buf, (const char *)av1_g_00429f60);
            av1_fn_00380ef8(buf, (char *)PS2_PTR(self->name));
        } else {
            av1_fn_0038131c(buf, (char *)PS2_PTR(self->name));
        }
        av1_fn_0022a950(av1_gp_004283ac, (char *)PS2_PTR(self->name));
        av1_fn_0022ad28(av1_gp_004283ac, (char *)PS2_PTR(self->name), buf);
    } else {
        self->name = 0;
    }

    PS2_CALLFN(void, (void *), ((Vtbl2C5B28 *)PS2_PTR(self->vtbl))->fn)((u8 *)self + ((Vtbl2C5B28 *)PS2_PTR(self->vtbl))->delta);

    if (self->name != 0) {
        av1_fn_0022af58(av1_gp_004283ac, (char *)PS2_PTR(self->name));
        av1_fn_0022a950(av1_gp_004283ac, (char *)PS2_PTR(self->name));
    }
}
