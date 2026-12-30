/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: a path made a copy of another (leaf_003c8010.cpp), and the
 * path generator's making of a condor's path (not written; no caller reads an
 * answer: 0x39d701, 0x39d76b, 0x3ca0ac, 0x3daed3) */
void FUN_003c8010(Object016b2930 *self, Object016ab1d8 *source, Object016ab1d8 *path, int partial);
void FUN_003aa2c0(Holder00301740 *generator, Object016a8430 *condor, Object016ab1d8 *path,
                  float length, int flag);

/* the script C function "CondorPathGenCheckMakePath" (FUN_002212a0 registers
 * it, 0x222d24): whether a condor's path (first argument) can be made longer
 * by a length (second), held to what its path at +0x570 has ahead past the
 * generator's cut: a copy of its held path in a path not in use is lengthened
 * and made, and the length asked for held against what was made. The points
 * are kept for display with 0x200 of "dispFlags"; the path's bits are cleared
 * again. Pushes 1 or 0; no results without a condor. */
int FUN_003c9df0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *generator = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    float length = 0.0f;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &length);
    const float asked = length; /* read ahead of the path (0x3c9f89) */
    {
        /* D183: from the path's read (0x3c9f82) no branch of the base goes past the scope's end:
         * the two there (0x3c9f94, 0x3c9f9f) are the reference's own taking. Its release stands
         * at the end (0x3c9fd3 to 0x3c9fe8), behind the length's store (0x3c9fcb); the next
         * statement is at 0x3ca045 */
        const Ref00503fb0<Object016ab1d8> current = condor->path570();
        float rest = current.get()->FrontRest - generator->cutFrontLen;
        rest = rest > 0.0f ? rest : 0.0f;
        length = asked < rest ? asked : rest;
    }
    int made = 0;
    unsigned long index = 0;
    Object016ab1d8 *path = FUN_0031db80(condor, &index);
    if (path) {
        FUN_003c8010(condor, condor->held120.get(), path, 0);
        path->FrontLen += length;
        FUN_003aa2c0(generator, condor, path, length, 1);
        const float frontLen = path->FrontLen;
        const float frontRest = path->FrontRest;
        if (generator->flags & 0x200) {
            generator->checkedPoints.removeAll();
            generator->unknown3c00 = 0;
            for (PathPoint0051b980 *point = path->unknown270; point;
                 point = static_cast<PathPoint0051b980 *>(point->next0))
                generator->checkedPoints.pushOwned(
                    CheckedPoint003c9df0(point->point, point->direction30));
        }
        for (unsigned i = 0; i < condor->parts628.size(); ++i) {
            if (condor->parts628.at(i).get() == path)
                condor->pathMask &= ~(1ull << i);
        }
        made = frontLen <= frontRest;
    }
    pushInteger(state, made);
    return 1;
}
