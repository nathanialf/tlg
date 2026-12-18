/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_holder0139d9f0.h"
#include "tlg_game_node.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16b82c8
 * (config/vtables.derived.base.txt, stored by FUN_00c1f3b0 FUN_00c1f5e0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its type registers as
 * "CascadeSettings" (FUN_00e10cd0 at 0xe2f125: 0x120 bytes, the root as its
 * parent); the field names are the registration's (the two at +0x70 and
 * +0x78 registered as "Texture"). */
class Object016b82c8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c1f3b0 (0xc1f4bd to 0xc1f5a7): the two
     * references null, then the registered fields set in the body, the
     * value of the game's holder at +0x110, the matrix at +0x80 made the
     * identity, the edit mode cleared and the minimum distance set */
    Object016b82c8(const Name &name) : Object016b9108(name)
    {
        enableSunShadow = 1;
        splitDistances = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        biasAdd = Float4A(0.19796f, 0.59388f, 1.0f, 1.0f);
        biasMul = Float4A(0.0f, 0.0f, 3e-9f, 0.0f);
        numCascades = 3;
        behindRange = 0.2f;
        useGlobalShadow = 0;
        createGlobalShadow = 1;
        globalShadowRadius = 330.0f;
        globalShadowCenter = Float4A(40.0f, 230.0f, -180.0f, 0.0f);
        globalShadowBehindDistance = 530.0f;
        useGlobalShadow2 = 0;
        globalShadowCenter2 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        globalShadowRadius2 = 0.0f;
        createGlobalShadow2 = 0;
        globalShadowBehindDistance2 = 0.0f;
        unknown110 = D_5938c40->unknown48->unknown130->unknown44;
        const Row016b85e0 axisX = {1.0f, 0.0f, 0.0f, 0.0f};
        const Row016b85e0 axisY = {0.0f, 1.0f, 0.0f, 0.0f};
        const Row016b85e0 axisZ = {0.0f, 0.0f, 1.0f, 0.0f};
        const Row016b85e0 axisW = {0.0f, 0.0f, 0.0f, 1.0f};
        matrix[0] = axisX;
        matrix[1] = axisY;
        matrix[2] = axisZ;
        matrix[3] = axisW;
        cascadeEditMode = 0;
        minDistance = 10.0f;
    }

    virtual ~Object016b82c8();

  private:
    int enableSunShadow; /* +0x24 */
    u8 unknown28[0x8];
    Float4A splitDistances; /* +0x30 */
    Float4A biasAdd;        /* +0x40 */
    Float4A biasMul;        /* +0x50 */
    int numCascades;        /* +0x60 */
    float minDistance;      /* +0x64 */
    float behindRange;      /* +0x68 */
    /* +0x70: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held70;
    /* +0x78: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held78;
    Row016b85e0 matrix[4];             /* +0x80: the identity from the constructor */
    int useGlobalShadow;               /* +0xc0 */
    Float4A globalShadowCenter;        /* +0xd0 */
    float globalShadowRadius;          /* +0xe0 */
    int createGlobalShadow;            /* +0xe4 */
    float globalShadowBehindDistance;  /* +0xe8 */
    int useGlobalShadow2;              /* +0xec */
    Float4A globalShadowCenter2;       /* +0xf0 */
    float globalShadowRadius2;         /* +0x100 */
    int createGlobalShadow2;           /* +0x104 */
    float globalShadowBehindDistance2; /* +0x108 */
    int cascadeEditMode;               /* +0x10c */
    int unknown110; /* +0x110: from the game's holder (+0x48, its +0x130's +0x44) */
};

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00c1f780, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b82c8::~Object016b82c8() {}

/* derived name: the type of Object016b82c8 (CascadeSettings) */
extern Type00503fb0 *D_59383c8;

/* derived name: the creator of Object016b82c8 (CascadeSettings), of
 * FUN_002188b0's signature (the first argument is not used): the object's
 * 0x120 bytes are allocated, the creation lock taken, the type left for
 * Object016b9108's constructor (`mov [0x59458a8], rax` at 0xc1f4b1) and the
 * object constructed in place. FUN_00e10cd0 passes its address to the type
 * registry (lea at 0xe2f109). */
Object016b9108 *FUN_00c1f3b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b82c8));
    D_59458a4.lock();
    D_59458a8 = D_59383c8;
    return new (memory) Object016b82c8(name);
}
