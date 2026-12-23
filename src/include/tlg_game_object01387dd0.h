/* src/include/tlg_game_object01387dd0.h: an object holding three counted
 * references, whose destructor is 0x1387dd0 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT01387DD0_H
#define TLG_GAME_OBJECT01387DD0_H

#include "tlg_game_node.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016b1970.h"

/* derived names: the destructor of an object that holds counted references
 * at +0x0, +0x8, +0x10: each dropped, the last declared first. A function of its own in
 * the executable (no vtable pointer is stored: not a virtual destructor).
 * The object is 0x60 bytes (the element of FUN_009f5720's array: `lea rdi,
 * [rax+rax*2]; shl rdi, 5`), 16-byte aligned by its matrix; the referenced
 * class is not traced. */
class Value01387dd0 : public Object016b9108 /* derived name */
{
};

struct Object01387dd0 { /* derived name */
    ~Object01387dd0();

    /* +0x0: the component, an Object016b1970 (FUN_01333b70, 0x1333cb5),
     * assigned from the list of those to add, whose element it is (0xa09c5b) */
    Ref00503fb0<Object016b9108> attached;
    /* +0x8, +0x10: the component's own body and the one it is attached to
     * when the transform was last set (FUN_00a092d0 compares them with the
     * component's at 0xa0a627 and hands them to FUN_009f5c80) */
    Ref00503fb0<Object016b9108> own;
    Ref00503fb0<RigidBodyExt> body;
    /* +0x20: the component's transform relative to the body it is attached
     * to (FUN_01333b70 multiplies it by the body's node's, 0x1333da3 to
     * 0x1334058; FUN_00a092d0 copies an element float by float at +0x20 to
     * +0x5c, 0xa09ee0 to 0xa09f53, and assigns the 64 bytes from +0x20 as one
     * block, `vmovups ymm` at 0xa0a33d; the array's block asked for with
     * alignment 16, `mov ecx, 0x10` at 0x9f5906) */
    Matrix01343890 local;
};

#endif
