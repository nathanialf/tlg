/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a texture a material binds; its kind at +0x4c (4 sets a
 * second bit in the material's key) */
struct Texture00c9c6c0 { /* derived name */
    u8 unknown0[0x4c];
    u32 kind; /* +0x4c */
};

/* derived names: the textures the materials fall back to, at +0x30, +0x38
 * and +0x50 of the member at +0x38 of the object the pointer at 0x5938c40
 * holds */
struct Defaults05938c40_38 { /* derived name */
    u8 unknown0[0x30];
    Texture00c9c6c0 *texture30; /* +0x30 */
    Texture00c9c6c0 *texture38; /* +0x38 */
    u8 unknown40[0x10];
    Texture00c9c6c0 *texture50; /* +0x50 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x38];
    Defaults05938c40_38 *unknown38; /* +0x38 */
};

extern Object05938c40 *D_5938c40;

struct Material00c9c6c0;

/* derived names: what a material holds at +0x40: a second material at +0x58
 * and its options at +0x60 */
struct Layer00c9c6c0 { /* derived name */
    u8 unknown0[0x58];
    Material00c9c6c0 *material; /* +0x58 */
    u32 flags;                  /* +0x60 */
};

/* derived names: a material: its textures from +0x50, a float at +0xbc,
 * options at +0xd0, +0xd4 (bits), +0xdc and +0x154 */
struct Material00c9c6c0 { /* derived name */
    u8 unknown0[0x40];
    Layer00c9c6c0 *layer; /* +0x40 */
    u8 unknown48[8];
    Texture00c9c6c0 *texture50; /* +0x50 */
    Texture00c9c6c0 *texture58; /* +0x58 */
    Texture00c9c6c0 *texture60; /* +0x60 */
    Texture00c9c6c0 *texture68; /* +0x68 */
    Texture00c9c6c0 *texture70; /* +0x70 */
    Texture00c9c6c0 *texture78; /* +0x78 */
    Texture00c9c6c0 *texture80; /* +0x80 */
    Texture00c9c6c0 *texture88; /* +0x88 */
    Texture00c9c6c0 *texture90; /* +0x90 */
    u8 unknown98[0xbc - 0x98];
    float unknownbc; /* +0xbc */
    u8 unknownc0[0xd0 - 0xc0];
    int unknownd0; /* +0xd0 */
    u32 flags;     /* +0xd4 */
    u8 unknownd8[4];
    int unknowndc; /* +0xdc */
    u8 unknowne0[0x154 - 0xe0];
    int unknown154; /* +0x154 */
};

/* derived name: a bound texture of the second material added to the key:
 * its own bit when it is set and not the default, and 0x8000000 with it for
 * a texture of kind 4 */
static inline void addTexture(u32 &key, const Texture00c9c6c0 *texture,
                              const Texture00c9c6c0 *fallback, u32 bit) /* derived name */
{
    if (texture && texture != fallback) {
        key |= bit;
        if (texture->kind == 4)
            key |= 0x8000000;
    }
}

/* derived name: the material's key: a bit for each texture that is not the
 * default, for its options, and for the second material of its layer and
 * that one's textures */
// NONMATCHING: 3 compiles (round 1004E). With this test order (1, 2, 0x10, 0x2000, 0x20, then +0xdc) the first compile gave the base's control flow and the options' merged masks, the second fixed the textures of the second material (the key ORed in each arm, not a 0-or-bit value). This source was not compiled again: from compiles 1 and 2 it should give the base but for the OR order of the options (here (0x13 bits | 0x2000 bit | 0x20 bit) | key; the base ORs key before the 0x20 bit) and registers. Moving the 0x20 test after +0xdc (compile 3, 505 bytes against 515) gave the base's order up to the key, but put the 0x20 bit after +0xdc's test.
u32 FUN_00c9c6c0(const Material00c9c6c0 *material) /* derived name */
{
    const Defaults05938c40_38 *defaults = D_5938c40->unknown38;
    u32 key = 0;
    if (material->texture50 != defaults->texture30)
        key |= 1;
    if (material->texture58 != defaults->texture50)
        key |= 2;
    if (material->texture60 != defaults->texture30)
        key |= 8;
    if (material->texture68 != defaults->texture30)
        key |= 0xc;
    if (material->texture70 != defaults->texture38)
        key |= 0x20;
    if (material->texture78 != defaults->texture38)
        key |= 0x40;
    if (material->texture80 != defaults->texture50)
        key |= 0x10;
    if (material->texture90 != defaults->texture30)
        key |= 0x20000;
    if (material->unknown154 == 1)
        key |= 0x1000000;
    if (material->unknownd0 == 1)
        key |= 0x100000;
    if (material->unknownbc != 0.0f)
        key |= 0x10000;
    u32 flags = material->flags;
    if (flags & 1)
        key |= 0x200000;
    if (flags & 2)
        key |= 0x400000;
    if (flags & 0x10)
        key |= 0x2000000;
    if (flags & 0x2000)
        key |= 0x800000;
    if (flags & 0x20)
        key |= 0x80000;
    if (material->unknowndc == 1)
        key |= 0x40000;
    if (flags & 0x40)
        key |= 0x200;
    if (flags & 0x80)
        key |= 0x80;

    const Layer00c9c6c0 *layer = material->layer;
    if (layer && layer->material) {
        const Material00c9c6c0 *second = layer->material;
        if (layer->flags & 1)
            key |= 0x40000000;
        if (layer->flags & 2)
            key |= 0x80000000;
        if (layer->flags & 4)
            key |= 0x100;
        key |= 0x80000000;
        if (second->unknownd0 == 1)
            key |= 0x20000000;
        if (second->unknown154 == 1)
            key |= 0x4000000;
        addTexture(key, second->texture50, defaults->texture30, 0x400);
        addTexture(key, second->texture58, defaults->texture50, 0x800);
        addTexture(key, second->texture60, defaults->texture30, 0x2000);
        addTexture(key, second->texture68, defaults->texture30, 0x3000);
        addTexture(key, second->texture70, defaults->texture38, 0x8000);
        addTexture(key, second->texture80, defaults->texture50, 0x4000);
    }
    return key;
}
