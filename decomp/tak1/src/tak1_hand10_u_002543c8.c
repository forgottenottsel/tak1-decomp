#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0024d570(void); /* textures that can be drawn in one pass */

typedef struct {
    u8 pad_00[2];
    u8 blend;
    u8 source;
    u8 pad_04[3];
    u8 mode; /* low two bits: 0 replace, 1 modulate, 2 add */
    u8 pad_08[0x20];
} Layer;

typedef struct {
    u8 pad_00[4];
    u8 layer_count;
    u8 pad_05;
    Layer layers[1];
} Material;

static __inline__ s32 min_s32(s32 a, s32 b) {
    s32 r;
    PS2_MMI_PMINW_NV(r, a, b);
    return r;
}

/* Chooses how each layer of a material is blended, and whether the first two can share a pass. */
void func_002543C8(Material *material) {
    s32 per_pass = min_s32(av1_fn_0024d570(), material->layer_count);
    s32 in_pass = 0;
    Layer *layer;
    s32 i;

    if (per_pass >= 2 && material->layer_count >= 2) {
        layer = &material->layers[1];
        switch (layer->source) {
        case 2:
            break;
        case 1:
            if ((layer->mode & 3) == 0) per_pass = 1;
            break;
        default:
            per_pass = 1;
            break;
        }
    }
    if (per_pass >= 2) material->layers[0].mode |= 0x80;
    layer = material->layers;
    for (i = 0; i < material->layer_count; i++, layer++) {
        if (i == 0) {
            switch (layer->mode & 3) {
            case 0:
                layer->blend = 3;
                break;
            case 1:
                layer->blend = 3;
                break;
            case 2:
                layer->blend = 3;
                break;
            default:
                layer->blend = 3;
                break;
            }
        } else if (in_pass == 0) {
            switch (layer->mode & 3) {
            case 0:
                layer->blend = 3;
                break;
            case 1:
                layer->blend = 2;
                break;
            case 2:
                layer->blend = 5;
                layer->source = 7;
                break;
            default:
                layer->blend = 3;
                break;
            }
        } else {
            switch (layer->mode & 3) {
            case 0:
                layer->blend = 3;
                break;
            case 1:
                layer->blend = 3;
                break;
            case 2:
                layer->blend = 4;
                break;
            default:
                layer->blend = 3;
                break;
            }
        }
        if (++in_pass == per_pass) {
            in_pass = 0;
            per_pass = 1;
        }
    }
}
