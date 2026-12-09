/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aa220.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004b5e30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d8250(D_15cb5dd, false);
Name D_57d8254(D_15cb5e6, false);

/* NONMATCHING: _ZN14Object016aa220C1ERK4Name (0x4b4ea0): 80/82 single; the base stores +0x84 after the 16-byte clear of +0x50..+0x5f, the build before it (MemCpyOpt 3.7.1 tryMergingIntoMemset inserts the clear where its scan stops: a plain store is scanned past, so the clear lands after +0x84). A volatile store there (Lock059458a4) puts it right but is a MemDep clobber and loses the forwarded null of clear()'s first exchange. Measured: a relaxed atomic store of +0x84 (monotonic: not simple for MemCpyOpt, no clobber for a simple load, MemoryDependenceAnalysis.cpp's store case) gives equal; not kept, nothing yet shows the program treats +0x84 atomically. Round 1653E, two minis with a second unit: +0x84 initialised from a function of another unit that returns 0 (a call at stage 1, inlined at the link) puts the store right but loses clear()'s first exchange as the volatile store does (the call clobbers); initialised from a `const int` DEFINED IN ANOTHER UNIT (a load at stage 1: MemCpyOpt's scan stops at it, it clobbers nothing, the link folds it to 0) is EQUAL in every instruction of the mini but the unit's thread-local access (the mini's model, not the row's). So two source forms give the base: an atomic relaxed store, or an initialiser that is a constant of another unit (an id or a default the link folds). Neither is identified: the constant has no address left in the base to name it by. Next: the other constructors that store a lone 0 after a merged clear (the same shape), for a constant they share. */
/* derived names: the constructor of Object016aa220 (FUN_004b4ea0, called by
 * its creator FUN_004b4d40): the reference and the flags cleared in one
 * 16-byte store, the ints at +0x64 and +0x84 cleared; then the body empties the
 * reference by compare-and-swap and sets the fields in the base's order,
 * the vector at +0x40 set lane by lane from this file's VECTOR_Z (two
 * 64-bit loads of 0x57d8120, four 32-bit stores). */
Object016aa220::Object016aa220(const Name &name)
    : Object016b9108(name), recognitionFlags(0), aiRecognitionFlags(0), unknown64(0), unknown84(0)
{
    SoldierTarget.clear();
    unknown70 = 0;
    unknown78 = 0;
    unknown74 = -HUGE_VALF;
    unknown60 = -HUGE_VALF;
    unknown68 = 0;
    unknown6c = 0;
    precedingCount = 0;
    unknown80 = 0;
    unknown88 = 0;
    unknown8c = 0;
    unknown30 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    setLanes(unknown40, VECTOR_Z);
}
