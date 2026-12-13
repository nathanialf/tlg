/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_object00c29c00.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b4b00 (config/vtables.derived.base.txt): it stores the vtable, runs
 * 0x134f620 (the record's destructor) on its member at +0x278, then its
 * base Object00c29c00's destructor (leaf_00c29c00.cpp), inlined in the
 * module. FUN_00b0cd00, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. The other members are
 * not traced. Registered as "DecalFootPrintGroup" (type record 0x5831538,
 * 0x290 bytes, parent "DecalGroup", its fields "flags" at +0x270 and
 * "DecalFootPrintDef" at +0x278: regs.txt). */
class Object00b0ccb0 : public Object00c29c00 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b0cac0: DecalGroup's (a call in the
     * unit), the vptr, flags cleared, the array's three fields in one
     * 16-byte zero, its owner's index and its lock (0xb0cc1e to 0xb0cc74) */
    Object00b0ccb0(const Name &name) : Object00c29c00(name), flags(0) {}

    virtual ~Object00b0ccb0();

  private:
    int flags; /* +0x270 */
    u8 unknown274[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> DecalFootPrintDef; /* +0x278 */
};

Object00b0ccb0::~Object00b0ccb0() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5831538]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "DecalFootPrintGroup" */
extern Type059458a8 *D_5831538;

/* derived name: the creator of Object00b0ccb0, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x290 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place */
Object016b85e0 *FUN_00b0cac0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00b0ccb0));
    D_59458a4.lock();
    D_59458a8 = D_5831538;
    return new (memory) Object00b0ccb0(name);
}
