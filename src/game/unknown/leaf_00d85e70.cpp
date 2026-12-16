/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16d2780 (config/vtables.base.txt,
 * stored by its creator FUN_00d85e70), registered as "GrassType" (0x48 bytes,
 * its type's record at 0x598a5f8; the fields' names are the registration's).
 * Its slots 0 and 1 are FUN_01386090 / FUN_01386110, the destructors of
 * Object016c7700, whose class has no members to destroy either: the
 * destructor is implicit. */
class Object016d2780 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the eight floats
     * from one 32-byte constant (0xd85f96), then a threshold of 3 for a name
     * holding "_ivy" (strstr at 0xd85fc6) */
    Object016d2780(const Name &name)
        : Object016b9108(name), accelStep(0.1f), accelMax(2.0f), accelDamping(0.98f),
          windToSpeed(0.4f), slowFrame(4.0f), skipFrame(4.0f), animThreshold(0.0f),
          animDamping(0.9f)
    {
        if (strstr(name.string(), "_ivy"))
            animThreshold = 3.0f;
    }

  private:
    float accelStep;     /* +0x24 */
    float accelMax;      /* +0x28 */
    float accelDamping;  /* +0x2c */
    float windToSpeed;   /* +0x30 */
    float slowFrame;     /* +0x34 */
    float skipFrame;     /* +0x38 */
    float animThreshold; /* +0x3c */
    float animDamping;   /* +0x40 */
};

/* derived name: the record of the class's type, left for the root's
 * constructor (`mov rax, [0x598a5f8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_598a5f8;

/* derived name: the creator of Object016d2780 (the creator shape: the first
 * argument is not used): its bytes allocated, the creation lock taken, the
 * type's record left, and the object constructed in place: the root's
 * constructor (0xcb6310) out of line, the rest inlined */
Object016b9108 *FUN_00d85e70(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2780));
    D_59458a4.lock();
    D_59458a8 = D_598a5f8;
    return new (memory) Object016d2780(name);
}
