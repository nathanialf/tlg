/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7108.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

struct Object05835fb0; /* derived name; leaf_00dfa570.cpp */
extern Object05835fb0 *D_5835fb0;

/* derived names: fills the object from the element (0xb89580, not
 * written; leaf_00b8a230.cpp); true when it could */
int FUN_00b89580(Object016b7108 *self, Object016baa48 *source, int unknown2, int unknown3,
                 void *unknown4, int unknown5);

/* derived names: when the renderer exists and the buffer object has no
 * object at +0x38 yet, one made and filled from it (FUN_00b89580 with 0, 1,
 * 0, 0), kept when that could, else deleted */
static void makeObject(Object016baa48 *buffer) /* derived name */
{
    if (D_5835fb0 && !buffer->object()) {
        Object016b7108 *object = new Object016b7108;
        if (FUN_00b89580(object, buffer, 0, 1, 0, 0))
            buffer->setObject(object);
        else
            delete object;
    }
}

/* derived names: with bit 1 of the flags, the paint buffer and the staging
 * buffer of the owner (called 4 times by FUN_00903c90, as FUN_009053f0):
 * buffer objects made under the owner's name and "_paintbuf" and
 * "_stagingbuf", each kind 0 with as many elements of 4 bytes as slot 12
 * holds (FUN_00d662a0 with 0, 0, 7, 0 and 0, 0, 0, 0), bits 2 and 3 of the
 * paint buffer's flags set and 0x81 at its +0x10, bit 5 of the staging
 * buffer's, bit 0 of +0x80 of both; the paint buffer put in slot 13, each
 * given its object. The staging buffer is returned, null without the bit. */
// NONMATCHING: 171/210 in a mini with leaf_00c69e10.cpp (slot() in line) and leaf_00cbc5a0.cpp (the
// names' indexes kept in registers), 861 bytes against 868 (round 1440C, 3 compiles): registers only, the
// staging buffer in rbx where the base has it in r12 (zeroed at entry) and the stack guard's address in
// rcx where the base keeps it in rbx and loads it again after the staging buffer's flags
Object016baa48 *FUN_009058d0(Owner00c69e10 *self, unsigned flags) /* derived name */
{
    Object016baa48 *staging = 0; /* derived name */
    if (flags & 2) {
        const Object016baa48 *source = self->slot(12); /* derived name */
        Object05945a38 *objects = D_5945a38;
        String01331840 paintName; /* derived name */
        FUN_01331840(&paintName, "%s_paintbuf", self->name.string());
        Object016baa48 *paint = /* derived name */
            static_cast<Object016baa48 *>(objects->object(Name(paintName), D_5949608));
        FUN_00d662a0(paint, 0, source->count, 4, 0, 0, 7, 0);
        paint->buffer.flags |= 0xc;
        paint->buffer.unknown10 = 0x81;
        paint->unknown80 |= 1;
        FUN_00c69e10(self, 13, paint);
        makeObject(paint);
        objects = D_5945a38;
        String01331840 stagingName; /* derived name */
        FUN_01331840(&stagingName, "%s_stagingbuf", self->name.string());
        staging = static_cast<Object016baa48 *>(objects->object(Name(stagingName), D_5949608));
        FUN_00d662a0(staging, 0, source->count, 4, 0, 0, 0, 0);
        staging->buffer.flags |= 0x20;
        staging->unknown80 |= 1;
        makeObject(staging);
    }
    return staging;
}
