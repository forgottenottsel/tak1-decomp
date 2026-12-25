#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_002878b0(const char *s, s32 len, s32 seed);
extern u8 av1_g_004415f8[];

typedef struct {
    s32 hash;
    s32 data;
    s32 owner;
} Entry;

typedef struct {
    s32 count;
    Entry entries[1];
} Registry;

#define REGISTRY ((Registry *)(void *)av1_g_004415f8)

/* Registers data under a name. Fails if the name belongs to another owner. */
s32 func_002BE6B8(s32 owner, const char *name, s32 data) {
    s32 hash = av1_fn_002878b0(name, av1_fn_00381438(name), 0);
    s32 i;
    s32 old;
    for (i = 0; i < REGISTRY->count; i++) {
        if (REGISTRY->entries[i].hash == hash) {
            if (REGISTRY->entries[i].owner != owner) {
                return 0;
            }
            REGISTRY->entries[i].data = data;
            REGISTRY->entries[i].owner = owner;
            return owner;
        }
    }
    REGISTRY->entries[REGISTRY->count].hash = hash;
    REGISTRY->entries[REGISTRY->count].data = data;
    old = REGISTRY->entries[REGISTRY->count].owner;
    REGISTRY->entries[REGISTRY->count].owner = owner;
    REGISTRY->count++;
    return old;
}
