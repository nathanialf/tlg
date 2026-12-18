/* src/include/tlg_game_object01387dd0.h: an object holding three counted
 * references, whose destructor is 0x1387dd0 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT01387DD0_H
#define TLG_GAME_OBJECT01387DD0_H

#include "tlg_game_node.h"
#include "tlg_math.h"

/* derived names: the destructor of an object that holds counted references
 * at +0x0, +0x8, +0x10: each dropped, the last declared first. A function of its own in
 * the executable (no vtable pointer is stored: not a virtual destructor).
 * The object is 0x60 bytes (the element of FUN_009f5720's array: `lea rdi,
 * [rax+rax*2]; shl rdi, 5`), 16-byte aligned by its vectors; the referenced
 * class is not traced. */
class Value01387dd0 : public Object016b9108 /* derived name */
{
};

struct Object01387dd0 { /* derived name */
    ~Object01387dd0();

    Ref00503fb0<Value01387dd0> unknown0;  /* +0x0 */
    Ref00503fb0<Value01387dd0> unknown8;  /* +0x8 */
    Ref00503fb0<Value01387dd0> unknown10; /* +0x10 */
    /* +0x20: four 16-byte aligned vectors (FUN_00a092d0 copies an element
     * lane by lane at +0x20 to +0x5c, 0xa09ee0 to 0xa09f53, and assigns the 64 bytes
     * from +0x20 as one block, `vmovups ymm` at 0xa0a33d; the array's block
     * asked for with alignment 16, `mov ecx, 0x10` at 0x9f5906) */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    Float4A unknown40; /* +0x40 */
    Float4A unknown50; /* +0x50 */
};

#endif
