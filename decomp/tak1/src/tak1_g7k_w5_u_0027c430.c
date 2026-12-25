#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d158(s32 a0);
extern void *av1_fn_0021d208(s32 a0);
extern void av1_fn_0021d2b8(void *a0);
extern void *av1_fn_00277af0(void *a0);
extern s32 av1_fn_00278288(void *a0, s32 a1, s32 a2, s32 a3, void *t0);
extern void av1_fn_00380c84(void *a0, void *a1, s32 a2);
extern void av1_fn_00380d34(void *a0, void *a1, s32 a2);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    u8 b[4];
} Elem4;

typedef struct {
    u8 pad0[0x8];
    s16 adj8;
    s16 pada;
    s32 fnc;
} DtorVtab;

static inline u8 vec_insert(void **vec, s32 idx, const Elem4 *elem) {
    s32 *ivec = (s32 *)vec;
    if (idx == ivec[2]) {
        s32 old_size = idx * 4;
        s32 new_size = (idx + ivec[3]) * 4;
        u8 *new_buf = (u8 *)av1_fn_0021d208(new_size);
        if (new_buf == 0) {
            return 0;
        }
        if (vec[0] != 0) {
            av1_fn_00380c84(new_buf, vec[0], old_size);
            if (vec[0] != 0) {
                av1_fn_0021d2b8(vec[0]);
            }
        }
        vec[0] = new_buf;
        ivec[2] += ivec[3];
        if (*((u8 *)&ivec[4]) != 0) {
            av1_fn_00380e38(new_buf + old_size, 0, (u32)(new_size - old_size));
        }
    }
    {
        Elem4 *dst = (Elem4 *)((u8 *)vec[0] + idx * 4);
        s32 rem = ivec[1] - idx;
        if (rem != 0) {
            av1_fn_00380d34(dst + 1, dst, rem * 4);
        }
        *dst = *elem;
        ivec[1]++;
    }
    return 1;
}

s32 func_0027C430(void ***a0, s32 a1, s32 a2, s32 a3, s32 t0) {
    u8 *obj;
    void **vec;
    Elem4 tmp;
    DtorVtab *vtab;

    (void)a1;
    obj = (u8 *)av1_fn_00277af0(av1_fn_0021d158(0x210));
    if (obj == 0) {
        return 0;
    }

    if (av1_fn_00278288(obj, a2, a3, t0, a0)) {
        vec = *a0;
#ifdef __mips__
        *(u8 **)&tmp = obj;
#else
        __builtin_memcpy(tmp.b, &obj, sizeof(tmp.b));
#endif
        if (vec_insert(vec, ((s32 *)vec)[1], &tmp)) {
            return 1;
        }
    }

    if (obj != 0) {
        vtab = *(DtorVtab **)obj;
        PS2_CALLFN(void, (u8 *, s32), vtab->fnc)(obj + vtab->adj8, 3);
    }
    return 0;
}
