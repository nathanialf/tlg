/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"

/* derived names: slot 1 of the vtable at 0x16d3428 (also at 0x16d3488 and
 * 0x16d3590), the deleting destructor of a 16-byte class derived from
 * hkReferencedObject (slots 2 to 4 hkReferencedObject's 0x270, 0x42d0 and
 * 0x69a0) whose destructor is empty (slot 0 the shared empty body 0x1af750):
 * the class allocator's delete of the reference-counted classes, the game's
 * own copy of the library's 16-byte body 0x4060 (freeReferencedObject). The
 * class is not traced further. */
class Object013cca40 : public hkReferencedObject /* derived name */
{
  public:
    virtual ~Object013cca40();

    static void operator delete(void *object, unsigned long numBytes)
    {
        const hkReferencedObject *referenced = static_cast<hkReferencedObject *>(object);
        D_16dc070->temp58->blockFree(object, (referenced->memSizeAndRefCount >> 16) == 0xffff
                                                 ? int(numBytes)
                                                 : int(referenced->memSizeAndRefCount >> 16));
    }
};

/* FUN_013cca40: Havok's class allocator macro spelled out in the class: the
 * thread's router (the heap's object expression) is read before the size
 * argument */
Object013cca40::~Object013cca40() {}
