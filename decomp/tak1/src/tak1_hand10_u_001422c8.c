#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 value; s32 mask; } TypeTest;
typedef struct { u8 pad0[0x20]; u8 text[4]; } FileName;
typedef struct { u8 pad0[0x94]; s32 file; u8 pad98[0x38]; u8 name[4]; } Model;
typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct { u8 pad0[0xb8]; Method done; Method transfer; } ActorTable;
typedef struct {
    s32 type; u8 pad4[0x2c]; s32 vt; u8 pad34[0xc]; ps2_u128 pos; u8 pad50[0x54]; s32 model; u8 pada8[0xb8]; s32 id;
    u8 pad164[0x18]; s32 owner; u8 pad180[0x64]; s32 active; u8 pad1e8[0x3c]; u8 name[0x20]; u8 target[0x20];
    u8 pad264[0x234]; s32 team;
} Actor;
typedef struct { u8 pad0[4]; u8 enabled; } Extra;
typedef struct { u8 pad0[0x14]; s32 owner; u8 pad18[0x1c]; s32 extra; u8 pad38[0x11]; u8 header_only; } Writer;
typedef struct {
    s32 id; u32 flags; s32 size; u8 padc[4]; s32 unk10; s32 links[4]; u8 pad24[0xc]; ps2_u128 pos; s32 team; u16 extra_room;
    u16 extra_size; u8 kind; u8 target[0x20]; u8 pad69[7]; u8 data[4];
} Record;

extern s32 av1_fn_00141ec8(void *writer, void *actor);
extern s32 av1_fn_001438e0(void *writer, void *actor);
extern s32 av1_fn_00153330(s32 extra, void *actor);
extern s32 av1_fn_001533b0(s32 extra, s32 item);
extern void av1_fn_00153430(s32 extra, s32 item, void *dst);
extern void av1_fn_002174f0(const char *fmt, ...);
extern void av1_fn_0022a6e0(s32 log, const char *fmt, ...);
extern s32 av1_fn_002b8100(s32 model, s32 i);
extern void av1_fn_002eff90(void *actor);
extern s32 av1_fn_002f0208(void *actor);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_003811d0(const void *a, const void *b);
extern void av1_fn_0038131c(void *dst, const void *src);
extern const char av1_g_003f34a0[];
extern const char av1_g_003f34c8[];
extern const char av1_g_003f34e0[];
extern const char av1_g_003f3518[];
extern const char av1_g_003f3540[];
extern s32 av1_g_004283ac;
extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c820;

#define TABLE(a) ((ActorTable *)PS2_PTR((a)->vt))
#define TEST ((const TypeTest *)PS2_PTR(PS2_ADDR(&av1_g_0042c820)))
#define MODEL(a) ((Model *)PS2_PTR((a)->model))

static __inline__ s32 actor_transfer(Actor *a, void *data, s32 save) {
    ActorTable *vt = TABLE(a);
    return PS2_CALLFN(s32, (s32, void *, s32), vt->transfer.fn)(PS2_ADDR(a) + vt->transfer.adjust, data, save);
}
static __inline__ s32 actor_done(Actor *a) {
    ActorTable *vt = TABLE(a);
    return PS2_CALLFN(s32, (s32), vt->done.fn)(PS2_ADDR(a) + vt->done.adjust);
}

/* Saves an actor into a record, or loads it back from one. Returns the address just after the record's data. */
s32 func_001422C8(Writer *self, u8 *data, Actor *actor, Record *rec, s32 unk, s32 save) {
    if (save) {
        u8 *start;
        s32 i;

        av1_fn_00380e38(rec->target, 0, 0x20);
        rec->id = actor->id;
        rec->team = -1;
        rec->extra_room = 0;
        rec->extra_size = 0;
        for (i = 0, start = rec->data; i < 4; i++) rec->links[i] = av1_fn_002b8100(actor->model, i);
        rec->unk10 = unk;
        rec->size = 0;
        rec->flags = 0;
        rec->pos = actor->pos;
        rec->kind = av1_fn_001438e0(self, actor);
        if (actor->active == 0) rec->flags &= ~8;
        else rec->flags |= 8;
        data = start;
        if (av1_fn_00141ec8(self, actor)) {
            if ((actor->type & TEST->mask) == av1_gp_0042c820 && ((actor->id >> 28) & 1)) {
                av1_fn_002174f0(av1_g_003f34a0, actor->name, MODEL(actor)->file + 0x20, actor->id);
                if (((Extra *)PS2_PTR(self->extra))->enabled) {
                    s32 item = av1_fn_00153330(self->extra, actor);
                    s32 size = av1_fn_001533b0(self->extra, item);
                    rec->extra_size = size;
                    rec->extra_room = size + (((size ^ 0xf) + 1) & 0xf);
                    rec->size += rec->extra_room;
                    av1_fn_00153430(self->extra, item, data);
                    av1_fn_002174f0(av1_g_003f34c8);
                } else {
                    av1_fn_002174f0(av1_g_003f34e0);
                }
            }
            if ((actor->type & TEST->mask) == av1_g_0042c820) {
                if (av1_fn_003811d0(actor->name, actor->target)) av1_fn_0038131c(rec->target, actor->target);
                rec->team = actor->team;
            }
            if (!self->header_only) {
                rec->size += actor_transfer(actor, start + rec->extra_room, 1);
                actor_done(actor);
            }
            av1_fn_0022a6e0(av1_g_004283ac, av1_g_003f3518, actor->name, MODEL(actor)->name, actor->id);
        }
        data = start + rec->size;
    } else {
        if (av1_fn_00141ec8(self, actor)) {
            actor->owner = self->owner;
            av1_fn_0022a6e0(av1_g_004283ac, av1_g_003f3540, actor->name, MODEL(actor)->name, actor->id);
            actor_transfer(actor, data + rec->extra_room, 0);
            if ((rec->flags & 8) && av1_fn_002f0208(actor)) av1_fn_002eff90(actor);
        }
        data += rec->size;
    }
    return PS2_ADDR(data);
}
