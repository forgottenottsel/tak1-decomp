#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct { u8 pad0[0x98]; Method build; Method submit; } RenderTable;
typedef struct { u8 pad0[8]; s32 vt; } Renderer;
typedef struct { u8 pad0[8]; Method get; Method apply; } FilterTable;
typedef struct { u8 pad0[0x500c]; s32 vt; } Filter;
typedef struct { u8 pad0[4]; s32 source; u8 pad8[0x34]; s32 mode; u8 pad40[0x28]; s32 offset; } Pass;
typedef struct { u8 pad0[0x18]; s32 list; u8 pad1c[4]; s32 pass; u8 pad24[8]; s32 passes; s32 base; } View;
typedef struct { s32 unk0; s32 mode; } DrawState;

extern void av1_fn_0013dfb0(s32 a0, s32 a1);
extern void av1_fn_00143448(void *view, s32 mode);
extern s32 av1_fn_002c72c8(s32 list, s32 base);
extern s32 av1_g_0042a8f8;
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;
extern u8 av1_g_00434930[];

#define PASS(v) ((Pass *)PS2_PTR((v)->pass))
#define STATE ((DrawState *)(void *)av1_g_00434930)
#define RENDERER ((Renderer *)PS2_PTR(av1_g_0042a8f8))

static __inline__ s32 renderer_build(Renderer *r, s32 source) {
    RenderTable *vt = PS2_PTR(r->vt);
    return PS2_CALLFN(s32, (s32, s32), vt->build.fn)(PS2_ADDR(r) + vt->build.adjust, source);
}
static __inline__ s32 renderer_submit(Renderer *r, s32 list) {
    RenderTable *vt = PS2_PTR(r->vt);
    return PS2_CALLFN(s32, (s32, s32), vt->submit.fn)(PS2_ADDR(r) + vt->submit.adjust, list);
}
static __inline__ s32 filter_get(Filter *f) {
    FilterTable *vt = PS2_PTR(f->vt);
    return PS2_CALLFN(s32, (s32), vt->get.fn)(PS2_ADDR(f) + vt->get.adjust);
}
static __inline__ s32 filter_apply(Filter *f, s32 list, s32 on) {
    FilterTable *vt = PS2_PTR(f->vt);
    return PS2_CALLFN(s32, (s32, s32, s32), vt->apply.fn)(PS2_ADDR(f) + vt->apply.adjust, list, on);
}
#define FILTER ((Filter *)PS2_PTR(av1_gp_00421628 + 0x104))

/* Draws a view through pass 25 in mode 0x62, then restores the view's own pass and list. */
void func_001408C0(View *view, s32 filtered) {
    s32 old_pass;
    s32 old_list;
    s32 old_mode = STATE->mode;
    old_pass = view->pass;
    old_list = view->list;

    STATE->mode = 0x62;
    view->pass = view->passes + 0xfd0;
    PASS(view)->mode = STATE->mode;
    if (filtered) {
        PASS(view)->source = filter_get(FILTER);
        view->list = renderer_build(RENDERER, PASS(view)->source);
        filter_apply(FILTER, view->list, filtered);
        av1_fn_00143448(view, STATE->mode);
    } else {
        view->list = renderer_build(RENDERER, PASS(view)->source);
        view->list = av1_fn_002c72c8(view->base + PASS(view)->offset, view->list);
        filter_apply(FILTER, view->list, 0);
    }
    if (!filtered) av1_fn_0013dfb0(av1_gp_00421f38, 0x300);
    renderer_submit(RENDERER, view->list);
    STATE->mode = old_mode;
    view->list = old_list;
    view->pass = old_pass;
}
