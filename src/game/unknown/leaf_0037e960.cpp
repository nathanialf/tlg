/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8dd8.h"

/* FUN_0037e960, the complete destructor (tlg_game_object016a8dd8.h): the
 * two holders deleted; the members' destructors and the base's follow */
Object016a8dd8::~Object016a8dd8()
{
    delete buffer158;
    delete values160;
}

// NONMATCHING: FUN_0037e6a0: the base calls 0x138c8d0 for both clear(128)s; the first (items, an instantiation of
// its own) is a copy the linker folded into it that no row names, so the call cannot resolve; single-unit and in a
// mini with func_00503fb0.cpp both clears are inlined (1207 bytes against 702). Next: the module's inlining.
/* FUN_0037e6a0, the constructor: the base from the name, the lists, the
 * name and the array at +0xa8 and the record built in order, then the
 * array emptied with room for 64 elements, the two holders made (the
 * values first) and the counts cleared */
Object016a8dd8::Object016a8dd8(const Name &name) : Object01343880(name), unknownf0(0), unknown130(0)
{
    valuesa8.clear(64);
    unknown150 = 0;
    values160 = new Values016a8dd8;
    buffer158 = new Buffer016a8dd8;
    unknown168 = 0;
    unknown16c = 0;
    valuesa8.removeAll();
    unknownc0 = 0;
}
