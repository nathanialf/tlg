/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_owner00c69e10.h"
#include "tlg_game_string01331840.h"

/* derived name: the type of the buffer objects (`mov rsi, [0x5949608]`,
 * FUN_00d85980's) */
extern Type00503fb0 *D_5949608;

/* derived name: the size in bytes of a vertex of each format (24, 32, 4,
 * 48, 12) */
static const unsigned D_151e4e0[5] = {
#include "gen/D_151e4e0.inc"
};

/* derived names: the vertices made again: the object at +0x38 handed back
 * to the game's holder and forgotten (as FUN_00d51e60 does), a buffer
 * object made under the owner's name and "_verts" and held at +0x48, set
 * to `count` vertices of the format's size of the given kind (FUN_00d662a0
 * with 0, 0, 0 and the last argument), the source held at +0x50; then the
 * format kept and whether the buffer keeps its data itself */
// NONMATCHING: 795 bytes as the base's, 28/199 single-unit (2 compiles): the calls, stores and
// branches are the base's; the size of a vertex is read here before the text is formatted (with the
// read after the vertices are made, 789 bytes), in the base after the name is interned and before
// the type (`mov eax, [rbx+4*r14]` at 0xc69bd7, the registry spilled, the format kept in r14).
// Round 1411D: the read written after a named Name (statement order) lands at the base's place, but
// 790 bytes, 25/199: the base sign-extends the format and takes the table's address BEFORE the
// formatting (`movsxd r14, ebx; lea rbx` at 0xc69b68, rematerialized at 0xc69bc8), here at the
// read; and the base releases the name after the exchange at +0x48 (a temporary of that statement).
// Next: what puts the element's address in the formatting's block while the load stays after the
// interning (an address or reference taken early, read inside the statement)
// Round 1557D, against the registered StreamBuffer: single-unit 28/199, 795 bytes, unchanged.
void Owner00c69e10::FUN_00c69af0(int format, int kind, unsigned count, Object016baa48 *source,
                                 int unknown7)
{
    if (unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, unknown38);
    unknown38 = 0;
    Object05945a38 *objects = D_5945a38;
    const unsigned size = D_151e4e0[format]; /* derived name */
    String01331840 text("%s_verts", name.string());
    vertices48.set(objects->object(Name(text), D_5949608));
    FUN_00d662a0(vertices48.get(), kind, count, size, 0, 0, 0, unknown7);
    source50.set(source);
    format40 = format;
    flags44 = vertices48.get()->type == 1 || vertices48.get()->type == 2;
}
