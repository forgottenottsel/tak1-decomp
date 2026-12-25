#include "ps2_types.h"

extern s32 av1_fn_0021b828(void *a0, s32 a1, s32 a2);
extern s32 av1_fn_0021c630(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4);
extern s32 av1_fn_00218848(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_0021ac30(void);
extern s32 av1_fn_0021b6b0(s32 a0, s32 a1);
extern void av1_fn_002214b0(s32 a0);
extern void av1_fn_00380c84(void *a0, s32 a1, s32 a2);

typedef struct Stream218500 {
    s32 type;    /* 0x00 */
    s32 size;    /* 0x04 */
    s32 flags;   /* 0x08 */
    s32 sub;     /* 0x0c */
    s32 base;    /* 0x10 */
    s32 pos;     /* 0x14 */
} Stream218500;

s32 func_00218500(void *buf, s32 count, void *handle) {
    s32 n;
    s32 err;
    Stream218500 *s = (Stream218500 *)handle;

    if (s == (Stream218500 *)0) {
        return 0;
    }

    if (s->pos + count > s->size) {
        n = s->size - s->pos;
    } else {
        n = count;
    }

    switch (s->type) {
    case 0x13:
        av1_fn_00218848(s->sub, s->base + s->pos, 2);
        if (func_00218500(buf, n, (void *)(size_t)s->sub) != n) {
            return 0;
        }
        break;
    case 0x11:
        err = 0;
        if (av1_fn_0021b6b0(s->sub, s->base + s->pos) == 0) {
            err = av1_fn_0021ac30();
        }
        if ((s->flags & 2) != 0) {
            av1_fn_0021c630(s->sub, -1, 0, 0, &err);
        }
        if (err != 0) {
            return 0;
        }
        if (av1_fn_0021b828(buf, n, s->sub) == 0) {
            return 0;
        }
        break;
    case 0x12:
        av1_fn_0021b6b0(s->sub, s->base + s->pos);
        av1_fn_0021c630(s->sub, -1, 0, 0, &err);
        if (err != 0) {
            return 0;
        }
        av1_fn_0021b828(buf, n, s->sub);
        if ((s->flags & 2) != 0) {
            break;
        }
        av1_fn_0021c630(s->sub, -1, 0, 0, &err);
        if (err != 0) {
            return 0;
        }
        break;
    case 0x21:
    case 0x22:
    case 0x23:
        av1_fn_00380c84(buf, s->base + s->pos, n);
        break;
    default:
        break;
    }

    av1_fn_002214b0(n);
    s->pos += n;
    return n;
}
