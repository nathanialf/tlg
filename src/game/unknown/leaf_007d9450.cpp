/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_lua_bindings.h"

/* derived name: the cooled colour's default, copied whole (an 8-byte copy:
 * one 64-bit immediate, `movabs rax, 0x3f80000000000000` at 0x7d93a0, stored
 * at +0x2bc); no copy of its own in the executable */
static const Color00c8abb0 coolColorDefault(0x00, 0x00, 0x00, 0x00, 1.0f);

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16ae020 (config/vtables.derived.base.txt; its constructor FUN_007d9220):
 * it stores the vtable, releases its counted reference at +0x278, then its
 * base Object00c29c00's destructor (leaf_00c29c00.cpp), inlined in the
 * module. FUN_007d9520, slot 1, is the deleting one. The other members are
 * not traced. */
class Object016ae020 : public Object00c29c00 /* derived name */
{
  public:
    /* inlined in the creator FUN_007d9220: DecalGroup's constructor (a call
     * at the unit stage, so this one's store chunk starts at its vptr), the
     * vptr, then the members in order (radius to coolingAlphaTime one 32-byte
     * vector store of the constant 0x14e4ce0; hotColor byte by byte) */
    Object016ae020(const Name &name)
        : Object00c29c00(name), flags(2), MaterialDefinition(), unknown280(0), unknown288(0),
          unknown28c(1.0f), unknown290(-1), radius(1.0f), thickness(0.8f), occupancy(0.1f),
          heatRadius(0.8f), heatingColorTime(0.5f), heatingAlphaTime(0.1f), coolingColorTime(15.0f),
          coolingAlphaTime(10.0f), hotColor(0xf3, 0x09, 0x00, 0xff, 2.0f),
          coolColor(coolColorDefault), emissive(8.0f)
    {
    }

    virtual ~Object016ae020();

  private:
    /* registered as "DecalPulseRedhotGroup" (type record 0x58193a0, 0x2d0
     * bytes, parent "DecalGroup", the field names below: regs.txt) */
    u32 flags; /* +0x270 */
    /* +0x278: a counted reference, released by the destructor before the
     * base's */
    Ref00503fb0<Object016b9108> MaterialDefinition;
    void *unknown280;        /* +0x280: zero from the creator */
    int unknown288;          /* +0x288: zero from the creator */
    float unknown28c;        /* +0x28c: 1.0 from the creator */
    int unknown290;          /* +0x290: -1 from the creator */
    float radius;            /* +0x294 */
    float thickness;         /* +0x298 */
    float occupancy;         /* +0x29c */
    float heatRadius;        /* +0x2a0 */
    float heatingColorTime;  /* +0x2a4 */
    float heatingAlphaTime;  /* +0x2a8 */
    float coolingColorTime;  /* +0x2ac */
    float coolingAlphaTime;  /* +0x2b0 */
    Color00c8abb0 hotColor;  /* +0x2b4 */
    Color00c8abb0 coolColor; /* +0x2bc */
    float emissive;          /* +0x2c4 */
    u8 unknown2c8[0x8];      /* the rest of the 0x2d0 bytes; not traced */
};

Object016ae020::~Object016ae020() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58193a0]; mov [0x59458a8], rax` before the
 * constructor's call, 0x7d9310); registered as "DecalPulseRedhotGroup" */
extern Type059458a8 *D_58193a0;

/* derived name: the creator of Object016ae020, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x2d0 bytes
 * allocated, the creation lock taken, the type's record left, and the object
 * constructed in place (0xc55320 called, the rest inlined) */
Object016b85e0 *FUN_007d9220(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae020));
    D_59458a4.lock();
    D_59458a8 = D_58193a0;
    return new (memory) Object016ae020(name);
}
