/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016d15b0.h"

/* derived names: the class whose vtable is at 0x16bad98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d86010
 * and its destructor FUN_00d86290), derived from Object016d15b0
 * (tlg_game_object016d15b0.h). Its fields are traced where the destructor
 * tears them down: seven counted references from +0xb0 to +0xe0. */
class Object016bad98 : public Object016d15b0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d86010 after the root's (0xcb6310):
     * InstanceBuffer2's part, the vptr, the references, then the body: the
     * two words at +0x1f0 (0xf0ef0e each, +0x1f4 set first: 0xd86233), +0x220
     * and the registered fadeLength 50 and fadeValue 1 */
    Object016bad98(const Name &name) : Object016d15b0(name)
    {
        unknown1f0 = unknown1f4 = 0xf0ef0e;
        unknown220 = 0;
        fadeLength = 50.0f;
        fadeValue = 1.0f;
    }

    virtual ~Object016bad98();

  private:
    Ref00503fb0<Object016b9108> heldb0; /* +0xb0 */
    Ref00503fb0<Object016b9108> heldb8; /* +0xb8 */
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8; /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0; /* +0xd0 */
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
    Ref00503fb0<Object016b9108> helde0; /* +0xe0 */
    u8 unknowne8[0x108];
    u32 unknown1f0; /* +0x1f0: 0xf0ef0e from the constructor; not traced */
    u32 unknown1f4; /* +0x1f4: 0xf0ef0e from the constructor; not traced */
    u8 unknown1f8[0x28];
    u64 unknown220;   /* +0x220: zero from the constructor; not traced */
    float fadeLength; /* +0x228 */
    float fadeValue;  /* +0x22c */
    u8 unknown230[0x10];
};

/* registered as "SwingBuffer" (type record 0x598a600, 0x240 bytes, parent
 * "InstanceBuffer2", FUN_00e10cd0 0xe38f90): the references are its five
 * "StreamBuffer", then "SwingType" (+0xd8) and "GrassType" (+0xe0) */
static_assert(sizeof(Object016bad98) == 0x240, "Object016bad98: the registered size");

/* derived name: the complete destructor: the body is empty; the
 * references are released, last first, then the base's inline destructor
 * (its blocks at +0x88 and +0x70), and Object016ba268's as a tail call.
 * FUN_00d866c0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable, and with it the base's
 * vtable and its two destructors (0x13a9e60, 0x13a9f00), which this unit
 * uses. */
Object016bad98::~Object016bad98() {}

/* the record of the type "SwingBuffer" (regs.txt: 0x598a600), left for the
 * root's constructor (`mov rax, [0x598a600]; mov [0x59458a8], rax` at
 * 0xd86100) */
extern Type059458a8 *D_598a600;

/* derived name: the creator of SwingBuffer (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place, the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00d86010(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bad98));
    D_59458a4.lock();
    D_59458a8 = D_598a600;
    return new (memory) Object016bad98(name);
}
