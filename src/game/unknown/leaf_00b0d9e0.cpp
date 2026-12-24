/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_decalgroups.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_decalparticlespot.h"
#include "tlg_game_object016cec90.h"
#include "tlg_game_object05945a38.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16b4b68 (config/vtables.derived.base.txt): it stores the vtable, runs
 * 0x134f620 (the record's destructor) on its member at +0x278, then its
 * base Object00c29c00's destructor (leaf_00c29c00.cpp), inlined in the
 * module. FUN_00b0da30, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. The other members are
 * not traced. Registered as "DecalParticleSpotGroup" (type record
 * 0x58317d0, 0x290 bytes, parent "DecalGroup", its fields "flags" at +0x270
 * and "DecalParticleSpotDef" at +0x278: regs.txt). */
class Object00b0d9e0 : public Object00c29c00 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b0d7f0: DecalGroup's (a call in the
     * unit), the vptr, flags cleared, the array's three fields in one
     * 16-byte zero, its owner's index and its lock (0xb0d94e to 0xb0d9a4) */
    Object00b0d9e0(const Name &name) : Object00c29c00(name), flags(0) {}

    virtual ~Object00b0d9e0();

    /* slot 10 (FUN_00b0da90) */
    virtual void update(float time);

  private:
    int flags; /* +0x270 */
    u8 unknown274[0x4];
    /* +0x278: the definitions of the spots, references through the layer
     * (its push the layer's, FUN_00b0e040, here at its one caller) */
    RefArray0134f620<Object016cec90> DecalParticleSpotDef;
};

Object00b0d9e0::~Object00b0d9e0() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58317d0]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "DecalParticleSpotGroup" */
extern Type059458a8 *D_58317d0;

/* derived name: the creator of Object00b0d9e0, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x290 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place */
Object016b85e0 *FUN_00b0d7f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00b0d9e0));
    D_59458a4.lock();
    D_59458a8 = D_58317d0;
    return new (memory) Object00b0d9e0(name);
}

/* derived names: the record of DecalParticleSpotDef's type
 * ("DecalParticleSpotDef", 0x40 bytes: regs.txt; leaf_00b0d680.cpp) */
extern Type059458a8 *D_58317c8;

/* derived name: the object a name stands for, found or made through the
 * record at +0x38 of the object at 0x5938c40 (func_00805360.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: one size of spot as the group first makes them: the
 * material's name and the definition's four values */
struct SpotSize00b0da90 { /* derived name */
    Name material;
    float radius;
    float radiusRandWidth;
    float fadeTime;
    float fadeTimeRandWidth;
};

/* the group's frame: with no definitions yet, one made for each of the
 * three wet materials ("game/materials/SM_decal_ps_wet_S", "_M", "_L",
 * strings at 0x15ab7e4, 0x15ab805 and 0x15ab826; the values from 0x1540650,
 * 0x1540660 and 0x1540670) whose object is found, and appended; then, under
 * the decals' lock, the decals last first: each spot's alpha lowered by the
 * frame's time, its colour white with the alpha clamped to [0, 1] and
 * rounded to a byte's step, flags 2 and 8 set, and the spot removed once its
 * alpha is spent */
void Object00b0d9e0::update(float time)
{
    if (DecalParticleSpotDef.size() == 0) {
        SpotSize00b0da90 sizes[3] = {
            {Name("game/materials/SM_decal_ps_wet_S", false), 0.05f, 0.03f, 1.0f, 0.5f},
            {Name("game/materials/SM_decal_ps_wet_M", false), 0.1f, 0.05f, 2.0f, 0.5f},
            {Name("game/materials/SM_decal_ps_wet_L", false), 0.8f, 0.2f, 2.5f, 0.5f},
        };
        for (unsigned i = 0; i < 3; ++i) {
            Object016b9108 *found = 0;
            FUN_00d44120(D_5938c40->unknown38, &found, sizes[i].material, 0);
            if (found) {
                Object016cec90 *definition =
                    static_cast<Object016cec90 *>(D_5945a38->object(Name(), D_58317c8));
                definition->MaterialDefinition.set(found);
                definition->radius = sizes[i].radius;
                definition->radiusRandWidth = sizes[i].radiusRandWidth;
                definition->fadeTime = sizes[i].fadeTime;
                definition->fadeTimeRandWidth = sizes[i].fadeTimeRandWidth;
                DecalParticleSpotDef.push(Ref00503fb0<Object016cec90>(definition));
            }
        }
    }
    Decal.lock.lock();
    for (int i = int(Decal.size()) - 1; i >= 0; --i) {
        DecalParticleSpot *spot =
            Decal.size() > unsigned(i) ? static_cast<DecalParticleSpot *>(Decal.at(i)) : 0;
        spot->alpha -= time;
        const float alpha = spot->alpha;
        const float clamped = alpha < 0.0f ? 0.0f : (alpha < 1.0f ? alpha : 1.0f);
        float level = clamped * 255.0f + 0.5f;
        level = level < 0.0f ? 0.0f : (level < 255.0f ? level : 255.0f);
        spot->color = Color016b8450(1.0f, 1.0f, 1.0f, u8(level) * (1.0f / 255.0f));
        spot->flags |= 0xa;
        if (!(alpha > 0.0f))
            removeDecal(i);
    }
    Decal.lock.unlock();
}

/* derived name: the group of the particles' spots made under the decals' node, in line in
 * FUN_001bd010 (0x1daf7a to 0x1db003); the type is read once the name is made */
void createDecalParticleSpotGroup(Object016b85e0 *parent)
{
    Object016b85e0 *group = static_cast<Object016b85e0 *>(
        D_5945a38->object(Name("_decal_particle_spot", false), D_58317d0));
    FUN_00c55dd0(group, parent, 0);
}
