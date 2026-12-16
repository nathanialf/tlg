/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16a8d18
 * (config/vtables.derived.base.txt, stored by FUN_00379fe0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. The class is
 * "CondorAi2AssumedGaze_SpEdge" (regs FUN_002370b0 0x267f5d: 0x50 bytes), its registered
 * fields named as registered. */
class Object016a8d18 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator (0x37a0ff to 0x37a11a): the vptr, the two parameters, then the
     * flag and the point cleared (the point's zero an aligned 16-byte store, the last) */
    Object016a8d18(const Name &name)
        : Object016b9108(name), param_viewRayHitDelayTime(2.0f), param_frontAngleXZ(170.0f)
    {
        active = 0;
        gazePos.set(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016a8d18();

  private:
    int active;                      /* +0x24 */
    Float4A gazePos;                 /* +0x30 */
    float param_viewRayHitDelayTime; /* +0x40 */
    float param_frontAngleXZ;        /* +0x44 */
};

/* derived name: the complete destructor: the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_0037a1e0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016a8d18::~Object016a8d18() {}

/* derived name: the type of Object016a8d18 (CondorAi2AssumedGaze_SpEdge) */
extern Type059458a8 *D_57d0828;

/* derived name: the creator of Object016a8d18 (CondorAi2AssumedGaze_SpEdge), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x50 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0x37a0e1) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined */
Object016b9108 *FUN_00379fe0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a8d18));
    D_59458a4.lock();
    D_59458a8 = D_57d0828;
    return new (memory) Object016a8d18(name);
}
