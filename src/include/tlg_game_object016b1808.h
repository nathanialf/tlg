/* src/include/tlg_game_object016b1808.h: the class whose vtable is at 0x16b1808
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1808_H
#define TLG_GAME_OBJECT016B1808_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b1808
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b4050, where
 * its constructor is inlined, and by its destructor FUN_01385480), derived
 * from Object016b9108 (+0x24 is left as the base's constructor leaves it).
 * 0x58 bytes (`mov edi, 0x58` before operator new in the creator). Two
 * counted references at +0x28 and +0x30 and an array of them at +0x40,
 * released by the destructor; the int at +0x38 is not traced. */
class Object016b1808 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the
     * array and the references empty (16-byte stores from +0x40 and +0x28),
     * 0 at +0x38, the array's owner index from the thread's heap and its lock
     * free */
    Object016b1808(const Name &name) : Object016b9108(name), unknown38(0) {}

    /* the destructor is written in the class: the complete one, FUN_01384c20,
     * is a jump to the base-object one, FUN_01385480 (the array's destructor
     * FUN_0134f620 called, the references released, the last first, then the
     * root's destructor in line), and the deleting one, FUN_01384c30, calls
     * it. The class has no key function, so the creator's unit emits the
     * vtable with them. */
    virtual ~Object016b1808() {}

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    int unknown38;                      /* +0x38: 0 from the constructor; not traced */
    Array01343a80<Ref00503fb0<Object016b9108>> references40; /* +0x40 */
};

#endif
