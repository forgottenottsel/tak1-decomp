#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00140518(void *self); /* lets go of the device */
extern s32 av1_fn_00140578(void *self);
extern s32 av1_fn_00140670(void *self, s32 level); /* where a level is in the save */
extern void av1_fn_001406e8(void *self, s32 level);
extern void av1_fn_00140720(void *self, f32 health);
extern void av1_fn_00140840(void *self, s32 size);
extern void av1_fn_001408c0(void *self, s32 a1);
extern void av1_fn_00140a80(void *self);
extern s32 av1_fn_002878b0(s32 data, s32 size, s32 start); /* a check sum */
extern s32 av1_fn_003821d0(void *to, const void *format, ...); /* sprintf */
extern s32 av1_g_003ded38[][7]; /* the levels: 0x1c bytes each, the second word names the level */
extern u8 av1_g_004227a8[]; /* "%d. %s" */
extern s32 av1_g_0042a8f8; /* the file device */
extern s32 av1_g_00434930[]; /* the second word is the current level */
extern s32 av1_gp_00421f38; /* the game being played */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x10];
    Method open;
    Method clear_error;
    u8 pad_0020[0x50];
    Method write;
    u8 pad_0078[0x18];
    Method select;
    u8 pad_0098[0x18];
    Method set_title;
} DeviceVtbl;

typedef struct {
    u8 pad_0000[0x8];
    s32 vtbl;
} Device;

typedef struct {
    u8 bytes[0xb0];
} LevelState;

typedef struct {
    u8 pad_0000[0x1c];
    s32 cursor;
    s32 level_state;
    u8 pad_0024[0x4];
    s32 handle;
    s32 header;
    s32 data;
    u8 pad_0034[0x8];
    s32 file;
    u8 pad_0040[0x4];
    s32 slot;
    u8 pad_0048[0x1];
    u8 is_plain;
    u8 has_things;
} Writer;

typedef struct {
    s32 header_sum;
    s32 data_sum;
} SaveFile;

typedef struct {
    u8 pad_0000[0x168];
    f32 hurt_time;
    u8 pad_016c[0x12c];
    f32 health;
    f32 full_health;
} Player;

typedef struct {
    u8 pad_0000[0x24c];
    s32 player;
    u8 pad_0250[0x4];
    s32 player_count;
} Session;

static __inline__ Session *session(void) { return (Session *)PS2_PTR(av1_gp_00421f38); }

static __inline__ Player *player(void) {
    if (session()->player_count) return (Player *)PS2_PTR(session()->player);
    return (Player *)0;
}

static __inline__ Device *device(void) { return (Device *)PS2_PTR(av1_g_0042a8f8); }
static __inline__ const DeviceVtbl *methods(const Device *self) { return (const DeviceVtbl *)PS2_PTR(self->vtbl); }

static __inline__ s32 select_handle(Device *self, s32 handle) {
    const Method *method = &methods(self)->select;
    return PS2_CALLFN(s32, (void *, s32), method->fn)((u8 *)self + method->delta, handle);
}

static __inline__ s32 open_port(Device *self, s32 port) {
    const Method *method = &methods(self)->open;
    return PS2_CALLFN(s32, (void *, s32), method->fn)((u8 *)self + method->delta, port);
}

static __inline__ s32 clear_error(Device *self, s32 port) {
    const Method *method = &methods(self)->clear_error;
    return PS2_CALLFN(s32, (void *, s32), method->fn)((u8 *)self + method->delta, port);
}

static __inline__ s32 set_title(Device *self, const u8 *title) {
    const Method *method = &methods(self)->set_title;
    return PS2_CALLFN(s32, (void *, const u8 *), method->fn)((u8 *)self + method->delta, title);
}

static __inline__ s32 write_file(Device *self, s32 data, s32 size) {
    const Method *method = &methods(self)->write;
    return PS2_CALLFN(s32, (void *, s32, s32), method->fn)((u8 *)self + method->delta, data, size);
}

/* Saves the game; gives 0 or an error number. */
s32 func_00141180(Writer *self) {
    u8 title[0x40];
    Player *who;
    s32 error;
    av1_fn_00140518(self);
    self->level_state = self->header + av1_fn_00140670(self, av1_g_00434930[1]) * 0xb0;
    if (!self->is_plain) av1_fn_001406e8(self, av1_g_00434930[1]);
    who = player();
    if (self->has_things) {
        f32 hurt_time = who->hurt_time;
        who->hurt_time = 0.0f;
        av1_fn_00140720(self, who->health / who->full_health);
        av1_fn_00140840(self, av1_fn_00140578(self));
        av1_fn_00140a80(self);
        av1_fn_001408c0(self, 1);
        who->hurt_time = hurt_time;
    } else {
        self->cursor = self->data;
    }
    ((SaveFile *)PS2_PTR(self->file))->header_sum = av1_fn_002878b0(self->header, 0x1080, 0);
    ((SaveFile *)PS2_PTR(self->file))->data_sum = av1_fn_002878b0(self->data, 0x48800, 0);
    error = select_handle(device(), self->handle);
    if (error) return error;
    error = open_port(device(), 0);
    (void)clear_error(device(), 0);
    if (error) {
        av1_fn_00140518(self);
        return error;
    }
    (void)av1_fn_003821d0(title, av1_g_004227a8, self->slot + 1, PS2_PTR(av1_g_003ded38[av1_g_00434930[1]][1]));
    (void)set_title(device(), title);
    error = 0;
    if (write_file(device(), self->file, 0x48800)) error = 14;
    av1_fn_00140518(self);
    return error;
}
