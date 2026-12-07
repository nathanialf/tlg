/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

/* derived names: the blur buffer: a buffer object made under the owner's
 * name and "_blur", kind 0 with the source's count of elements of 2 bytes
 * (FUN_00d662a0 with 0, 0, 3, 0), its buffer's bits 2 and 3 set, put in slot
 * 2; then the object at +0x38 handed back to the game's holder (the form of
 * Object016ba268's destructor) and forgotten. */
// NONMATCHING: 393 bytes against 366 single-unit, 385 in a module with leaf_00cbc5a0.cpp (one
// compile): every call, store and branch the base's. In the module the name's release reads the
// index from ebx as the base does (the link's FunctionAttrs on FUN_00cbc5a0; single-unit it is
// read again from the frame). Left: registers around the interning: the base keeps the registry in
// r15 and the source in r14 and takes the name table's address again (`lea r13` before
// FUN_013baad0), this build copies r13, r14, r15 round and spills the registry (frame 0x1038).
// Round 1557D, against the registered StreamBuffer: single-unit 27/98, 393 bytes, unchanged.
void Owner00c69e10::FUN_00d51e60(const Source00d51e60 *source)
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "%s_blur", name.string());
    Object016baa48 *blur =
        static_cast<Object016baa48 *>(objects->object(Name(text), D_5949608)); /* derived name */
    FUN_00d662a0(blur, 0, source->count, 2, 0, 0, 3, 0);
    blur->buffer.flags |= 0xc;
    FUN_00c69e10(this, 2, blur);
    if (unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, unknown38);
    unknown38 = 0;
}
