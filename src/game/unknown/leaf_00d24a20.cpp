/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ba230
 * (config/vtables.derived.base.txt, stored by FUN_00d24840), derived from
 * Object016b9108: its slots 2 to 4 are the base's. The class is "RenderSettings" (regs
 * FUN_00e10cd0 0xe14de5: 0x48 bytes), its registered fields named as registered. */
class Object016ba230 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the name given is not used, the object is always named "_rcfg"
     * (the literal at 0x15b6b66 interned at 0xd2495c, the temporary released after the base's
     * constructor); then the vptr and the settings' defaults (0xd249b7 to 0xd249e2) */
    Object016ba230(const Name &)
        : Object016b9108(Name("_rcfg")), flags(3), normalMaxAniso(4), materialMaxAniso(4),
          normalLoadBias(0.0f), normalMaxLod(1000000000.0f), materialLoadBias(0.0f),
          materialMaxLod(1000000000.0f), particleAutoDecay(1.0f), shadowMapSize(2048)
    {
    }

    virtual ~Object016ba230();

  private:
    u32 flags;               /* +0x24 */
    u32 normalMaxAniso;      /* +0x28 */
    u32 materialMaxAniso;    /* +0x2c */
    float normalLoadBias;    /* +0x30 */
    float normalMaxLod;      /* +0x34 */
    float materialLoadBias;  /* +0x38 */
    float materialMaxLod;    /* +0x3c */
    float particleAutoDecay; /* +0x40 */
    u32 shadowMapSize;       /* +0x44 */
};

/* derived name: the complete destructor: the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00d24aa0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016ba230::~Object016ba230() {}

/* derived name: the type of Object016ba230 (RenderSettings) */
extern Type00503fb0 *D_59485d0;

/* derived name: the creator of Object016ba230 (RenderSettings), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x48 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xd24941)
 * and the object constructed in place: Object016b9108's constructor (0xcb6310) out of line,
 * the rest inlined */
Object016b9108 *FUN_00d24840(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ba230));
    D_59458a4.lock();
    D_59458a8 = D_59485d0;
    return new (memory) Object016ba230(name);
}
