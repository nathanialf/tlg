/* src/include/tlg_game_object013baac0.h: an array of counted references with
 * a lock after it in the array's tail padding, three of them the file-scope
 * objects of FUN_00d667c0's unit, the shape of tlg_game_object013c9e50.h's
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013BAAC0_H
#define TLG_GAME_OBJECT013BAAC0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016baa48.h"

/* derived name: the typed layer over the locked array of the root class's
 * references (tlg_game_array01343a80.h's RefArray0134f620), over the
 * stream buffers (FUN_00d662a0 and FUN_00d665c0 append the buffer they
 * are given). The lock at +0x14 is made free by the constructor (the
 * stores to 0x59497e4, 0x5949814 and 0x59497fc after each array's owner
 * index) and taken around each append (FUN_00d662a0 takes 0x59497e4 at
 * 0xd66396, FUN_00d665c0 0x5949814 at 0xd6661d). The destructor
 * (0x13baac0) has an empty body: the array's destructor, 0x134f620, runs as
 * a tail call. */
class Object013baac0 : public RefArray0134f620<Object016baa48> /* derived name */
{
  public:
    ~Object013baac0();

    /* the index of the reference to `value`'s object, or -1, the elements
     * indexed unsigned (`cmp [rdx+rcx*8], r15; je; inc rcx; cmp ecx, eax;
     * jb`, 0xd652b0, 0xd65460). Out of line beside the destructor: the link
     * inlines it in both places of FUN_00d65170, where the caller's
     * reference is asked for null again before its drop (`test r15, r15` at
     * 0xd652c2 and 0xd65472); with the body in the caller's sight the first
     * test's answer is kept in a register instead */
    int indexOf(const Ref00503fb0<Object016b9108> &value) const; /* derived name */
};

/* the three arrays (func_00d667c0.cpp): the buffers of kinds 1 and 2
 * (FUN_00d662a0), the large buffers with data of their own (FUN_00d665c0),
 * and the array FUN_00d66cb0 fills from the second */
extern Object013baac0 D_59497d0;
extern Object013baac0 D_5949800;
extern Object013baac0 D_59497e8;

/* derived name: the references of the array at 0x5949800 appended to the one
 * at 0x59497e8 (func_00d667c0.cpp; its callers hold both locks, 0xd65e4f,
 * 0xd6623f) */
void FUN_00d66cb0();

/* the append over the stream buffers is compiled once, in its own unit
 * (FUN_00d66d70), and called from the four functions that use it, each
 * forming the reference's address again after the call (0xd66463 and
 * 0xd66494 in FUN_00d662a0): its body is out of their sight */
extern template void RefArray0134f620<Object016baa48>::push(const Ref00503fb0<Object016b9108> &);

#endif
