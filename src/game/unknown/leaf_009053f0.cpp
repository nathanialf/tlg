/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"
#include "tlg_game_string01331840.h"

/* derived name: the type the copy is made of (`mov rsi, [0x593a510]`,
 * leaf_008f5dd0.cpp) */
extern Type00503fb0 *D_593a510;

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

/* derived names: the wet copy of the owner (called 4 times by FUN_00903c90,
 * as FUN_009058d0, with the owner's own name): an owner made under the name
 * and "_wetGBuf", bit 0 of its flags at +0x16 set, the object at +0x38 handed
 * back to the game's holder and forgotten, the owner's vertices, source buffer
 * object and the reference at +0x58 taken, 1 at +0x40 and the bit at +0x44
 * from the vertices' kind, every slot through FUN_00c69e10 (the game's
 * default as none); then a buffer object under the copy's name and
 * "_wetbuf", kind 0 with `count` elements of 2 bytes, or the vertices'
 * count for none (FUN_00d662a0 with 0, 0, 3, 0), bits 2 and 3 of its
 * buffer's flags set and 1 at its +0x10, bit 0 of +0x80, put in slot 12 */
Owner00c69e10 *Owner00c69e10::FUN_009053f0(const char *name, unsigned count)
{
    Object05945a38 *objects = D_5945a38;
    String01331840 copyName; /* derived name */
    FUN_01331840(&copyName, "%s_wetGBuf", name);
    Owner00c69e10 *copy = /* derived name */
        static_cast<Owner00c69e10 *>(objects->object(Name(copyName), D_593a510));
    if (!count)
        count = vertices48.get()->count;
    copy->flags16 |= 1;
    Object016baa48 *vertices = vertices48.get(); /* derived name */
    Object016baa48 *source = source50.get();     /* derived name */
    if (copy->unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, copy->unknown38);
    copy->unknown38 = 0;
    copy->vertices48.set(vertices);
    copy->source50.set(source);
    copy->format40 = 1;
    const int kind = copy->vertices48.get()->kind;
    copy->flags44 = kind == 1 || kind == 2;
    copy->unknown58.set(unknown58.get());
    for (unsigned i = 0; i < slots.size(); ++i)
        FUN_00c69e10(copy, i, slot(i));

    objects = D_5945a38;
    String01331840 wetName; /* derived name */
    FUN_01331840(&wetName, "%s_wetbuf", copy->name.string());
    Object016baa48 *wet = /* derived name */
        static_cast<Object016baa48 *>(objects->object(Name(wetName), D_5949608));
    FUN_00d662a0(wet, 0, count, 2, 0, 0, 3, 0);
    wet->buffer.flags |= 0xc;
    wet->buffer.unknown10 = 1;
    wet->unknown80 |= 1;
    FUN_00c69e10(copy, 12, wet);
    return copy;
}
