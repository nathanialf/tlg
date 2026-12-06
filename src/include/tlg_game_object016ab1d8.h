/* src/include/tlg_game_object016ab1d8.h: the class whose vtable is at 0x16ab1d8
 * (game region; docs/TARGETS.md), the scene node FUN_00516350 resets. Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016AB1D8_H
#define TLG_GAME_OBJECT016AB1D8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

/* derived names: an element of the array at +0x238, 0x50 bytes: a block at
 * +0x30 released when the element is destroyed (0x516290's loop, `mov rax,
 * [rcx+rax+0x30]` over a stride of 0x50); the rest not traced */
struct Entry00515fc0 { /* derived name */
    u8 unknown0[0x30];
    OwnedBlock05943280 block30; /* +0x30 */
    u8 unknown38[0x18];
};

/* derived names: the class whose vtable is at 0x16ab1d8
 * (config/vtables.derived.base.txt, stored by FUN_00515850 FUN_00515fc0), 0x430 bytes
 * (`mov edi, 0x430` before operator new in its creator FUN_00511380), a
 * scene node: its constructor FUN_00515850 first calls Object016b85e0's
 * (0xc55320), makes the arrays (each one's heap index read from the thread)
 * and stores -1 at +0x420; it is not written. FUN_00516350 resets it: values
 * at +0x270, +0x278, +0x2a0, +0x348 and +0x34c cleared and the child at
 * +0x290, read before the lock is taken (`mov r14, [rbx+0x290]` before `call
 * 0xd8f040`), taken out through slot 6 (`call [rax+0x30]`). Its complete
 * destructor FUN_00515fc0 is the reset, then the members' destructors, last
 * first, and the base's as a tail call; FUN_00516440, slot 1, is the
 * deleting one. The destructor is the class's key function, so its file
 * (leaf_00516350.cpp, with the reset) emits the vtable. */
class Object016ab1d8 : public Object016b85e0 /* derived name */
{
  public:
    Object016ab1d8(const Name &name); /* FUN_00515850 */
    virtual ~Object016ab1d8();

    Array05943280<Entry00515fc0> entries238; /* +0x238 */
    u8 unknown250[0x20];
    void *unknown270; /* +0x270 */
    int unknown278;   /* +0x278 */
    u8 unknown27c[0x14];
    Ref00503fb0<Object016b9108> child290; /* +0x290 */
    u8 unknown298[0x8];
    void *unknown2a0; /* +0x2a0 */
    u8 unknown2a8[0xa0];
    int unknown348;              /* +0x348 */
    int unknown34c;              /* +0x34c */
    Array05943280<int> array350; /* +0x350 */
    Array05943280<int> array368; /* +0x368 */
    u8 unknown380[0x80];
    Ref00503fb0<Object016b9108> reference400; /* +0x400 */
    Array05943280<int> array408;              /* +0x408 */
    u8 unknown420[0x10];
};

void FUN_00516350(Object016ab1d8 *part); /* derived name: the reset */

extern Type00503fb0 *D_57dad78; /* derived name: the path's type */

/* derived name: a path made under a name (FUN_00cbc5a0, mode 1): the type is
 * read after the name is made (`mov rsi, [rip]` at 0x109dd40 and 0x31dce3,
 * behind the interning) */
inline Object016ab1d8 *makePath(Object05945a38 *objects, const Name &name)
{
    return static_cast<Object016ab1d8 *>(FUN_00cbc5a0(objects, D_57dad78, name, 1));
}

/* the append to an array of references to them is compiled once, in its own
 * unit (FUN_002a8510), and called by FUN_002f9ed0, FUN_0031db80 and
 * FUN_00338370: FUN_0031db80 appends an empty reference and still calls it
 * (0x31dc4f) */
extern template void
Array05943280<Ref00503fb0<Object016ab1d8>>::push(const Ref00503fb0<Object016ab1d8> &);

#endif
