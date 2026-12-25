#include "ps2_types.h"

extern s32 func_003821d0(char *str, const char *fmt, ...);
extern s32 g_004283ac;
extern s32 g_0042c820;
extern s32 g_0042c824;
extern s32 (*g_003e5be8[])(void *a0, s32 a1, void *a2);
extern const char g_00410f08[];
extern void func_00220980(s32 a0);
extern void func_00220ae0(u32 a0);
extern void func_0022a780(s32 a0, void *fmt, ...);

struct Script {
    u8 pad0[4];
    u8 flags;
    u8 pad1[7];
    s32 *ip;
    s32 timer;
};

struct Sub {
    s32 type;
    u8 pad[0x220];
    u8 name[4];
};

struct Obj {
    u8 pad0[0xc8];
    struct Sub *sub;
    u8 pad1[4];
    u8 name[0x20];
    struct Script *scripts[1];
};

void func_002b88a8(struct Obj *o, s32 idx, u32 dt) {
    u16 d = (u16)dt;
    if (d != 0) {
        struct Script *s = o->scripts[idx];
        if ((s->flags & 8) == 0 && s->ip != 0) {
            s->timer -= d;
            if (o->scripts[idx]->timer <= 0) {
                func_00220980(0xe);
                o->scripts[idx]->timer = 0;
                if (o->scripts[idx]->flags & 5) {
                    char buf[0xd0];
                    struct Sub *sub = o->sub;
                    const char *sname = 0;
                    if (sub != 0 && (sub->type & g_0042c824) == g_0042c820) {
                        sname = (const char *)sub->name;
                    }
                    func_003821d0(buf, g_00410f08, sname != 0 ? sname : (const char *)o->name, o->scripts[idx]->ip);
                    func_0022a780(g_004283ac, buf);
                }
                while (1) {
                    s32 *ip = o->scripts[idx]->ip;
                    s32 op = *ip;
                    o->scripts[idx]->ip = ip + 1;
                    if (g_003e5be8[op](o, idx, &o->scripts[idx]->ip) == 1) {
                        break;
                    }
                }
                func_00220ae0(0xe);
            }
        }
    }
}
