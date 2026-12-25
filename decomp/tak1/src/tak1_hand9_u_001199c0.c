#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; u8 pad1a4[0xc]; u8 animation[4]; } Widget;
typedef struct { u8 pad0[8]; s32 vtable; } CardManager;
typedef struct { u8 pad0[0xfc]; u8 busy; } Card;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

extern void av1_fn_0021f8a0(f32 seconds);
extern void av1_fn_0033b0f8(void *animation, s32 a1, f32 seconds);
extern u8 av1_g_003f0258[];
extern u8 av1_g_003f02f0[];
extern u8 av1_gp_00420c74;
extern u8 av1_g_00420f98[];
extern u8 av1_g_004210b8[];
extern void *av1_g_00421628;
extern void *av1_g_0042a8f8;

static __inline__ void show_message(Widget *w, void *title, void *text) {
    VCALL(void, (s32, void *, void *), w, 0x390)(SELF(w, ENTRY(w, 0x390)), title, text);
}
static __inline__ void show_error(Widget *w, s32 error) {
    VCALL(void, (s32, s32), w, 0x370)(SELF(w, ENTRY(w, 0x370)), error);
}
static __inline__ void set_callback(Widget *w, u64 callback) {
    VCALL(void, (s32, u64), w, 0x3c0)(SELF(w, ENTRY(w, 0x3c0)), callback);
}
static __inline__ s32 card_format(CardManager *m) { return VCALL(s32, (s32), m, 0x50)(SELF(m, ENTRY(m, 0x50))); }

/* Formats the memory card, then shows "Format Successful" for three seconds or reports the error. */
void func_001199C0(Widget *self) {
    /* A member function pointer: 8 bytes, 4-byte aligned. */
    typedef struct __attribute__((packed)) { u64 bits; } Callback;
    s32 error;

    ((Card *)av1_g_00421628)->busy = 1;
    show_message(self, av1_g_00420f98, av1_g_003f0258);
    av1_fn_0021f8a0(1.0f);
    error = card_format((CardManager *)av1_g_0042a8f8);
    ((Card *)av1_g_00421628)->busy = 0;
    if (error != 0 && error != 2) {
        show_error(self, error);
    } else {
        av1_fn_0033b0f8(self->animation, 0, 0.2f);
        show_message(self, av1_g_00420f98, av1_g_003f02f0);
        av1_fn_0021f8a0(3.0f);
        av1_fn_0033b0f8(self->animation, 0, 0.2f);
        set_callback(self, ((const Callback *)(const void *)av1_g_004210b8)->bits);
        av1_gp_00420c74 = 1;
    }
}
