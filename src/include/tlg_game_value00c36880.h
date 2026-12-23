/* src/include/tlg_game_value00c36880.h: the object FUN_00c36880 makes and
 * FUN_00d42e00 sets up, with the texture node it makes for it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_VALUE00C36880_H
#define TLG_GAME_VALUE00C36880_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object013b3a80.h"

struct Value00c36880;

/* derived names: the node of the type at 0x5989e80 (the texture nodes,
 * leaf_00d45610.cpp) FUN_00d42e00 makes under "system/textures/%s_tex":
 * its owner at +0x40, six ints from +0x4c stored as constants (1, 87, 0,
 * 1, 0, 1: one vector and one quadword at 0xd4308d), a block of 0x20 bytes
 * at +0x68 (operator new[]) with the owner's two sizes at +0x10 and
 * +0x14, and bits 1 and 2 of the byte at +0x70 set */
struct Texture00d42e00 : Object016b9108 { /* derived name */
    u8 unknown24[0x1c];
    Value00c36880 *owner; /* +0x40 */
    u8 unknown48[0x4];
    int unknown4c; /* +0x4c */
    int unknown50; /* +0x50 */
    int unknown54; /* +0x54 */
    int unknown58; /* +0x58 */
    int unknown5c; /* +0x5c */
    int unknown60; /* +0x60 */
    u8 unknown64[0x4];
    int *block; /* +0x68 */
    u8 flags;   /* +0x70 */
};

/* derived names: the object of the type at 0x59488e8 (FUN_00c36880 makes
 * it under a name): a mode at +0x40 (4: no texture), two sizes at +0x4c
 * and +0x50 and an int at +0x54, a counted reference at +0x80 and the
 * texture node at +0x88 */
struct Value00c36880 : Object016b9108 { /* derived name */
    u8 unknown24[0x1c];
    int mode; /* +0x40 */
    u8 unknown44[0x8];
    int width;     /* +0x4c */
    int height;    /* +0x50 */
    int unknown54; /* +0x54 */
    u8 unknown58[0x28];
    AtomicRef0045c470<Object016b9108> reference; /* +0x80 */
    AtomicRef0045c470<Object016b9108> texture;   /* +0x88 */
};

/* the object's fields set from the arguments and, but in mode 4, its
 * texture node made (leaf_00d42e00.cpp) */
void FUN_00d42e00(Value00c36880 *value, int mode, int width, int height, int unknown54,
                  AtomicRef0045c470<Object016b9108> reference); /* derived name */

/* an object of the type at 0x59488e8 ("RenderViewport") made under the name
 * and set up, kept in the game's next slot (func_00c32940.cpp) */
Value00c36880 *FUN_00c36880(Object00c324b0 *owner, const Name &name, int mode, int width,
                            int height, int unknown54,
                            AtomicRef0045c470<Object016b9108> reference); /* derived name */

#endif
