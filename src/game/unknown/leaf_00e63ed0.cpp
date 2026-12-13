/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bde80.h"

/* derived name: the creator of Object016bde80 ("IndirectVolume"), of FUN_002188b0's
 * shape and signature (the first argument is not used): the object's 0x2f0
 * bytes are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * constructor of Object016b85e0, 0xc55320, is called out of line, the rest
 * inlined. */
// NONMATCHING: 61/97: the base keeps the stores apart: the references at
// +0x238 and +0x290 (sixteen bytes each), the box, the size, the dword at
// +0x2e0, the pointer at +0x2a0, the dword at +0x2e4, then the blocks
// (32 bytes at +0x268 and +0x248, eight at +0x288: 0xe63feb..0xe64055); here
// +0x238..+0x2a7 go as one run of 32-byte stores and +0x2e0/+0x2e4 as one
// eight-byte store, and the object is held in r15 for the base's rbx. The
// blocks cleared by a memset in the body gave the same (refuted, round
// 1826D). Lead: 47e4e0's unmerged dword pair is the same question
Object016b85e0 *FUN_00e63ed0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bde80));
    D_59458a4.lock();
    D_59458a8 = D_5a8cdc0;
    return new (memory) Object016bde80(name);
}
