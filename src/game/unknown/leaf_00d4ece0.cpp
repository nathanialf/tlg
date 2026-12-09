/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_object00d4ece0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

/* derived names: the animation buffer (the form of FUN_00d51e60's blur
 * buffer): with both counts set and nothing in the owner's slot 8, a buffer
 * object made under the owner's name and "_animBuf", kind 0 with the
 * source's count of elements of 4 bytes, the root's bit 0 and the buffer's
 * bits 2 and 3 set and the buffer's +0x10 made 0x88, the owner's object
 * handed back to the game's holder, the buffer put in slot 8 of both
 * owners and the 0x30 bytes at +0x220 cleared; with a count of none the
 * slot is emptied. */
void Object00d4ece0::FUN_00d4ece0()
{
    Owner00c69e10 *mesh = owner;
    if (!mesh)
        return;
    Object016baa48 *current = mesh->slot(8);
    if (count1a4 && count1a0) {
        if (current)
            return;
        Object05945a38 *objects = D_5945a38;
        const unsigned count = source->count;
        String01331840 text;
        FUN_01331840(&text, "%s_animBuf", mesh->name.string());
        Object016baa48 *made = static_cast<Object016baa48 *>(
            objects->object(Name(text), D_5949608)); /* derived name */
        FUN_00d662a0(made, 0, count, 4, 0, 0, 0, 0);
        made->flags16 |= 1;
        made->buffer.flags |= 0xc;
        made->buffer.unknown10 = 0x88;
        mesh = owner;
        if (mesh->getObject() && D_5938c40->unknown48)
            FUN_0139d9f0(D_5938c40->unknown48, mesh->getObject());
        mesh->setObject(0);
        FUN_00c69e10(owner, 8, made);
        if (owner88)
            FUN_00c69e10(owner88, 8, made);
        memset(unknown220, 0, sizeof(unknown220));
    } else if (current) {
        FUN_00c69e10(mesh, 8, 0);
    }
}
