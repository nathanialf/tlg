/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b2930.h"

/* derived name: Ai2Ext's type, the record left for Object016b9108's
 * constructor (`mov rax, [0x5829020]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type00503fb0 *D_5829020;

/* derived name: the creator of Object016b2930 ("Ai2Ext"), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x520 bytes are allocated,
 * the creation lock taken, the type's record left for Object016b9108's
 * constructor, and the object constructed in place by its constructor
 * (func_00a8b610.cpp), called out of line. */
// NONMATCHING: 82/83: only the size passed to operator new: the base's
// `mov edi, 0x520` (0xa85bd8; regs.txt: Ai2Ext registered with 0x520 bytes,
// FUN_00a85d20 0xa8b45b) against sizeof(Object016b2930), 0x530 in its header
// (from the class at 0x16a9ba8's allocation); the header's tail needs its
// reading again (a header edit over every includer)
Object016b9108 *FUN_00a85bc0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b2930));
    D_59458a4.lock();
    D_59458a8 = D_5829020;
    return new (memory) Object016b2930(name);
}
