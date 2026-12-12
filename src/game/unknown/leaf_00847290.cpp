/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aef90.h"

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00818d10 runs as a tail call. FUN_00847530, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016aef90::~Object016aef90() {}

/* derived name: the constructor (0x846c90, called by the creator
 * FUN_00846b30): GameObjectExt's constructor in line, the members' own
 * constructors, then the type set to the static name "WaterSampler", the
 * settings cleared, the four event names and the interaction tag set from
 * static names, each made on first use (Name(string, false), registered
 * with Name's destructor). */
// NONMATCHING: one store-merge place (round 1792B; mini with leaf_0139e0d0.cpp and leaf_00cb65f0.cpp: the first 40 instructions the base's (GameObjectExt over Object01343880), 40/309, the rest the base's blocks, statics and assignments shifted by it). The base fills +0xc0 (16 bytes) and +0x118 (one qword) before +0x100 (16 + 4); here +0x118 and +0x11c are two dwords ahead of both fills: MemCpyOpt merges +0xc0/+0xc8 into a fill placed after +0x11c, which leaves +0xa0, +0x118 and +0x11c one chain the code generator cannot pair; the base keeps +0xc0 and +0xc8 apart until the code generator merges them (two 8-byte stores), so a store between them in the IR breaks the fill (not found). An array Name[5] at +0x100 put its fill first (probe, taken back). Round 1796B: the destructor touches +0xc0 only (an 8-byte reference: load, clear, 0xdeadc0de, lock xadd at 0x847459..0x847483), nothing at +0xc8; lastNormal moved into the initializer list (probe q1, taken back: the base stores it in the body, vmovaps at 0x846e6f) gives the base's fill order exactly (249/308, 1534 B): the IR needs a store or memory access that breaks MemCpyOpt's scan right after +0xc8 and leaves no bytes (not found).
Object016aef90::Object016aef90(const Name &name) : Object016ae7e0(name), unknownc8(0)
{
    static const Name D_581cfd0("WaterSampler", false);
    Type = D_581cfd0;
    flags = 0;
    depth = 0.0f;
    radius = 0.0f;
    forceMul = 0.0f;
    forceDelay = 0.0f;
    lastNormal = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    unknownf0 = _mm_setzero_ps();
    insideWater = 0;
    static const Name D_581cfe0("WaterSampler.touch", false);
    name104 = D_581cfe0;
    static const Name D_581cff0("WaterSampler.move", false);
    name108 = D_581cff0;
    static const Name D_581d000("WaterSampler.change", false);
    name10c = D_581d000;
    static const Name D_581d010("WaterSampler.leave", false);
    name110 = D_581d010;
    unknown114 = 0;
    sleepCount = 0;
    sinkTime = 0.0f;
    unknownac = -1.0e9f;
    static const Name D_581d020("WI_trico_camera", false);
    interactionTag = D_581d020;
}
