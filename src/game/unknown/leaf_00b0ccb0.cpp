/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_decalgroups.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_game_object016bda38.h"
#include "tlg_game_object016cebe8.h"
#include "tlg_game_object016cec20.h"
#include "tlg_game_object05945a38.h"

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

    /* slot 10 (FUN_00b0cd60) */
    virtual void update(float time);

  private:
    int flags; /* +0x270 */
    u8 unknown274[0x4];
    /* +0x278: the definitions of the footprints, references through the
     * layer (its push the layer's, FUN_00b0d400, here at its one caller) */
    RefArray0134f620<Object016cec20> DecalFootPrintDef;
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

/* derived names: the record of DecalFootPrintDef's type
 * ("DecalFootPrintDef", 0x38 bytes: regs.txt; leaf_00b0c950.cpp) */
extern Type059458a8 *D_5831530;

/* derived name: the object a name stands for, found or made through the
 * record at +0x38 of the object at 0x5938c40 (func_00805360.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived names: one size of footprint as the group first makes them: the
 * material's name and the definition's two values */
struct PrintSize00b0cd60 { /* derived name */
    Name material;
    float radius;
    float fadeTime;
};

/* the group's frame: with no definitions yet, one made for each of the four
 * crack materials ("game/materials/SM_decal_fp_crack_S", "_M", "_L", "_B",
 * strings at 0x15ab6c0, 0x15ab6e3, 0x15ab706 and 0x15ab729; radius 3, 3, 4
 * and 6, fade time 3) whose object is found, and appended; then, under the
 * decals' lock, the decals last first: each footprint's alpha lowered by the
 * frame's time; under its definition's flag bit 1 the alpha threshold rises
 * as the alpha falls (to 0.8) and flag 0x200 is set, under bit 0 its colour
 * fades from red to blue with the alpha and flags 2 and 8 are set; the
 * footprint is removed once its alpha is spent. The colour is the byte
 * colours' lerp (tlg_game_decal.h), returned in one register and converted
 * to the float colour in place */
void Object00b0ccb0::update(float time)
{
    if (DecalFootPrintDef.size() == 0) {
        PrintSize00b0cd60 sizes[4] = {
            {Name("game/materials/SM_decal_fp_crack_S", false), 3.0f, 3.0f},
            {Name("game/materials/SM_decal_fp_crack_M", false), 3.0f, 3.0f},
            {Name("game/materials/SM_decal_fp_crack_L", false), 4.0f, 3.0f},
            {Name("game/materials/SM_decal_fp_crack_B", false), 6.0f, 3.0f},
        };
        for (unsigned i = 0; i < 4; ++i) {
            Object016b9108 *found = 0;
            FUN_00d44120(D_5938c40->unknown38, &found, sizes[i].material, 0);
            if (found) {
                Object016cec20 *definition =
                    static_cast<Object016cec20 *>(D_5945a38->object(Name(), D_5831530));
                definition->MaterialDefinition.set(found);
                definition->radius = sizes[i].radius;
                definition->fadeTime = sizes[i].fadeTime;
                DecalFootPrintDef.push(Ref00503fb0<Object016cec20>(definition));
            }
        }
    }
    Decal.lock.lock();
    for (int i = int(Decal.size()) - 1; i >= 0; --i) {
        Object016cebe8 *print =
            Decal.size() > unsigned(i) ? static_cast<Object016cebe8 *>(Decal.at(i)) : 0;
        print->alpha -= time;
        const float alpha = print->alpha;
        if (print->definition.get()->flag & 2) {
            const float clamped = alpha < 0.0f ? 0.0f : (alpha < 1.0f ? alpha : 1.0f);
            const float threshold = 1.0f - clamped;
            print->alphathreshold = threshold < 0.0f ? 0.0f : (threshold < 0.8f ? threshold : 0.8f);
            print->flags |= 0x200;
        }
        if (print->definition.get()->flag & 1) {
            const float clamped = alpha < 0.0f ? 0.0f : (alpha < 1.0f ? alpha : 1.0f);
            print->color = Color016b8450(lerp(Color00c8abb0(0, 0, 255, 0, 1.0f),
                                              Color00c8abb0(255, 0, 0, 255, 1.0f), clamped));
            print->flags |= 0xa;
        }
        if (!(alpha > 0.0f))
            removeDecal(i);
    }
    Decal.lock.unlock();
}

/* derived name: the group of the foot prints made under the decals' node, in line in
 * FUN_001bd010 (0x1daef1 to 0x1daf7a); the type is read once the name is made */
void createDecalFootPrintGroup(Object016b85e0 *parent)
{
    Object016b85e0 *group = static_cast<Object016b85e0 *>(
        D_5945a38->object(Name("_decal_foot_print", false), D_5831538));
    FUN_00c55dd0(group, parent, 0);
}
