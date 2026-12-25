#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00143928(s32 archive, s32 key); /* finds an entry of the archive */
extern s32 av1_fn_00143df0(s32 archive, s32 key); /* the size of an entry, in units of the device */
extern s32 av1_g_0042a8f8; /* the file device */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x28];
    Method read;
    u8 pad_0030[0x60];
    Method select;
    u8 pad_0098[0x48];
    Method unit_size;
} DeviceVtbl;

typedef struct {
    u8 pad_0000[0x8];
    s32 vtbl;
} Device;

typedef struct {
    u8 pad_0000[0x28];
    s32 handle;
} Archive;

static __inline__ Device *device(void) { return (Device *)PS2_PTR(av1_g_0042a8f8); }

static __inline__ s32 select_handle(Device *self, s32 handle) {
    const Method *method = &((const DeviceVtbl *)PS2_PTR(self->vtbl))->select;
    return PS2_CALLFN(s32, (void *, s32), method->fn)((u8 *)self + method->delta, handle);
}

static __inline__ s32 unit_size(Device *self) {
    const Method *method = &((const DeviceVtbl *)PS2_PTR(self->vtbl))->unit_size;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta);
}

static __inline__ s32 read_file(Device *self, s32 bytes, s32 *size) {
    const Method *method = &((const DeviceVtbl *)PS2_PTR(self->vtbl))->read;
    return PS2_CALLFN(s32, (void *, s32, s32 *), method->fn)((u8 *)self + method->delta, bytes, size);
}

/* Reads a whole entry of the archive; the archive's own handle is put back afterwards. */
s32 func_00143C50(Archive *self, s32 key) {
    s32 size;
    s32 data, unit;
    s32 saved = self->handle;
    av1_fn_00143928(PS2_ADDR(self), key);
    (void)select_handle(device(), self->handle);
    size = av1_fn_00143df0(PS2_ADDR(self), key);
    unit = unit_size(device());
    data = read_file(device(), size * unit, &size);
    if (!data) {
        self->handle = saved;
        return 0;
    }
    self->handle = saved;
    return data;
}
