/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_math.h"

/* derived names: the values of the kinds Vec2, Vec3, Mat4x4 and Color (the
 * kinds' names are the table's at 0x16b9f00); the layouts are read from the
 * names, not traced */
struct PropertyVec2 {
    f32 x, y;
};

struct PropertyVec3 {
    f32 x, y, z;
};

struct PropertyMat4x4 {
    Float4A rows[4];
};

struct PropertyColor {
    f32 r, g, b, a;
};

/* derived name: the properties of a type and of its parents, each at the
 * index the property keeps, put in `properties` (its count the type's
 * count of properties at +0x58) */
void FUN_00cb89b0(const Type00503fb0 *type, Array01343a80<const Property00e78f90 *> *properties);

/* derived name: constructs the properties of an object just made of its
 * type (FUN_00e82750 and its two siblings call it after the object's
 * constructor, over the block they cleared): every array property an empty
 * array of its kind, a String an empty name and an Object held by counted
 * reference an empty reference. The other values keep the block's zeros. */
// NONMATCHING: 398 bytes for 414 in a mini with leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp, all but
// one block as the base: the base keeps the Object array's flag test as a block of its own (`vxorps;
// test eax, 0x20000; jmp` into the shared construction, placed before the loop's head), its two arms
// distinct in the IR until BranchFolding merged them; here they are one before code generation (the
// test gone, the registers of the loop's body move with it). Arms of two array classes (+0x14 volatile
// against plain) tried: 462 bytes, reverted
void FUN_00e81fb0(Object016b9108 *object) /* derived name */
{
    const Type00503fb0 *type = object->type;
    Array01343a80<const Property00e78f90 *> properties;
    FUN_00cb89b0(type, &properties);
    const unsigned count = properties.size();
    for (unsigned i = 0; i < count; ++i) {
        const Property00e78f90 *property = properties.at(i);
        void *field = reinterpret_cast<char *>(object) + property->offset;
        if (property->isArray) {
            switch (property->kind) {
            case 0:
                new (field) Array01343a80<s32>;
                break;
            case 1:
                new (field) Array01343a80<u32>;
                break;
            case 2:
                new (field) Array01343a80<s64>;
                break;
            case 3:
                new (field) Array01343a80<u64>;
                break;
            case 4:
                new (field) Array01343a80<f32>;
                break;
            case 5:
                new (field) Array01343a80<PropertyVec2>;
                break;
            case 6:
                new (field) Array01343a80<PropertyVec3>;
                break;
            case 7:
                new (field) Array01343a80<Float4A>;
                break;
            case 8:
                new (field) Array01343a80<PropertyMat4x4>;
                break;
            case 9:
                new (field) Array01343a80<PropertyColor>;
                break;
            case 10:
                new (field) Array01343a80<Name>;
                break;
            case 12:
                if (property->unknown17 & 1)
                    new (field) Array01343a80<Object016b9108 *>;
                else
                    new (field) Array01343a80<AtomicRef0045c470<Object016b9108>>;
                break;
            }
        } else {
            switch (property->kind) {
            case 10:
                new (field) Name();
                break;
            case 12:
                if (!(property->unknown17 & 1))
                    new (field) AtomicRef0045c470<Object016b9108>();
                break;
            }
        }
    }
}
