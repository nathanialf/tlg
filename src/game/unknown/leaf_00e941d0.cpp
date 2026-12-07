/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_string01331840.h"

/* derived names: the device at +0x2c8 of the renderer, as far as the bytes
 * of texture memory in use at +0x100d0 (a 64-bit count compared signed with
 * 0x11a00000) and the object at +0x30258 handed to FUN_00bd9e30 */
struct Device012ff2f0 { /* derived name */
    u8 unknown0[0x100d0];
    s64 textureBytes; /* +0x100d0 */
    u8 unknown100d8[0x30258 - 0x100d8];
    void *unknown30258; /* +0x30258 */
};

/* derived name: what FUN_0139d9f0 takes a texture back into
 * (tlg_game_object01388080.h); the renderer D_5835fb0 points to is one */
struct Holder0139d9f0 {};

/* derived name: the renderer, as far as its device at +0x2c8 */
struct Object05835fb0 : Holder0139d9f0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

void FUN_0139d9f0(Holder0139d9f0 *holder, void *object);

/* derived names: the description at +0x40 of a texture, as far as its word
 * at +0x7c (the top three bits all set or a kind other than 3 in bits 16 to
 * 19: the texture is left alone) */
struct Desc00e941d0 { /* derived name */
    u8 unknown0[0x7c];
    u32 format; /* +0x7c */
};

/* derived names: a texture as far as its description and its size in bytes */
struct Texture00e941d0 : Object016b7670 { /* derived name */
    u8 unknown20[0x40 - 0x20];
    Desc00e941d0 *desc; /* +0x40 */
    u8 unknown48[0x10];
    u32 size; /* +0x58 */
};

/* derived name: a copy of the texture with its first mip level dropped
 * (null when it cannot be made); not written */
Texture00e941d0 *FUN_00bd9e30(Texture00e941d0 *texture, void *arg, int mips);

/* derived name: an object of the list at 0x5989ea0 holding its texture at
 * +0x38, the object Object016ba268 hands back to FUN_0139d9f0 */
class Texture016ba268 : public Object016ba268 /* derived name */
{
  public:
    Texture00e941d0 *texture() const /* derived name */
    {
        return static_cast<Texture00e941d0 *>(getObject());
    }

    void setTexture(Texture00e941d0 *texture) /* derived name */
    {
        setObject(texture);
    }
};

/* derived name: the objects of the list at 0x5989ea0 copied under its lock
 * (not written: its lock's wait loop, docs/DECISIONS.md D88) */
void FUN_00d6e2b0(Array01343a80<Texture016ba268 *> *objects);

/* derived name: texture memory given back when forced, or unforced while no
 * more than 0x11a00000 bytes are in use: from the newest object back, each
 * texture of at least 256 KiB of kind 3 is replaced by a copy without its
 * first mip level, the old one handed back to the renderer; after the
 * first, only those no larger than what is left of a fifth of the memory in
 * use; at most 17, while the room (1.05 times the headroom) lasts and at
 * least 256 KiB of the fifth is left. Returns whether one was replaced. */
// NONMATCHING: 4 compiles, data model and calls equal; the loop's shape: the base keeps the loop
// unrotated (no `count > 0` guard before it, the two conversions done before the array is made), a
// nested loop of the too-large skips unswitched on the count replaced; the build rotates it and folds
// the skip and the three exit tests into a select-coded latch (`mov eax, 2` / `cmovle eax, 3`)
int FUN_00e941d0(int force) /* derived name */
{
    Device012ff2f0 *device = D_5835fb0->device;
    const s64 used = device->textureBytes;
    if (!force && used > 0x11a00000)
        return 0;
    unsigned budget = float(used) * 0.2f;
    void *arg = device->unknown30258;
    int room = float(0x11a00000 - used) * 1.05f;
    Array01343a80<Texture016ba268 *> objects;
    FUN_00d6e2b0(&objects);
    int i = objects.size();
    unsigned replaced = 0;
    int changed = 0;
    String01331840 text;
    while (i > 0) {
        Texture016ba268 *object = objects.at(--i);
        Texture00e941d0 *texture = object->texture();
        if (texture && texture->size >= 0x40000 && (texture->desc->format >> 29) != 7 &&
            (texture->desc->format & 0xf0000) == 0x30000) {
            const unsigned size = texture->size;
            if (replaced != 0 && budget < size)
                continue;
            FUN_01331840(&text, "%s,mip1", object->name.string());
            Texture00e941d0 *smaller = FUN_00bd9e30(texture, arg, 1);
            if (smaller) {
                room = room - size + smaller->size;
                object->setTexture(smaller);
                FUN_0139d9f0(D_5835fb0, texture);
                ++replaced;
                budget -= size;
                changed = 1;
            }
        }
        if (room <= 0 || budget < 0x40000 || replaced >= 17)
            break;
    }
    return changed;
}
