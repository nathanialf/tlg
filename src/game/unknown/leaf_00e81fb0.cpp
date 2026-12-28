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

/* derived name: a type's properties listed by the index each keeps
 * (leaf_00cb89b0.cpp) */
void FUN_00cb89b0(const Type00503fb0 *type, Array05943280<const Property00e78f90 *> *properties);

/* derived name: constructs the properties of an object just made of its
 * type (FUN_00e82750 and its two siblings call it after the object's
 * constructor, over the block they cleared): every array property an empty
 * array of its kind, a String an empty name and an Object held by counted
 * reference an empty reference. The other values keep the block's zeros.
 * A field's address is the object's as an integer with the offset added, as
 * tlg_game_clipapply013f9e20.h:447 has it: the list's block is read again at
 * every property (0xe82040; 0xe821d0 in FUN_00e82150), as a store through
 * such an address may reach it.
 * FUN_00cb6720, which stores nothing through its fields, reads the block once
 * ahead of its loop (0xcb67dc) */
void FUN_00e81fb0(Object016b9108 *object) /* derived name */
{
    const Type00503fb0 *type = object->type;
    Array01343a80<const Property00e78f90 *> properties;
    FUN_00cb89b0(type, &properties);
    const unsigned count = properties.size();
    for (unsigned i = 0; i < count; ++i) {
        const Property00e78f90 *property = properties.at(i);
        void *field = reinterpret_cast<void *>(reinterpret_cast<u64>(object) + property->offset);
        if (property->bits.isArray) {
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
                if (property->bits.unknown17 & 1)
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
                if (!(property->bits.unknown17 & 1))
                    new (field) AtomicRef0045c470<Object016b9108>();
                break;
            }
        }
    }
}

/* derived name: the value at a field destroyed as what its property says */
template <class T> static inline void destroy(void *field) /* derived name */
{
    static_cast<T *>(field)->~T();
}

/* derived name: FUN_00e81fb0's other half: the properties of an object being
 * destroyed taken down by their kinds: every array's block given back (a
 * String array's names and an Object array's references dropped first), a
 * String's name and an Object's counted reference dropped. The destructors of
 * the three classes whose objects are made of their type alone call it
 * (leaf_00e82450.cpp, leaf_00e82570.cpp, leaf_00e825d0.cpp). */
void FUN_00e82150(Object016b9108 *object) /* derived name */
{
    const Type00503fb0 *type = object->type;
    Array01343a80<const Property00e78f90 *> properties;
    FUN_00cb89b0(type, &properties);
    const unsigned count = properties.size();
    for (unsigned i = 0; i < count; ++i) {
        const Property00e78f90 *property = properties.at(i);
        void *field = reinterpret_cast<void *>(reinterpret_cast<u64>(object) + property->offset);
        if (property->bits.isArray) {
            switch (property->kind) {
            case 0:
                destroy<Array01343a80<s32>>(field);
                break;
            case 1:
                destroy<Array01343a80<u32>>(field);
                break;
            case 2:
                destroy<Array01343a80<s64>>(field);
                break;
            case 3:
                destroy<Array01343a80<u64>>(field);
                break;
            case 4:
                destroy<Array01343a80<f32>>(field);
                break;
            case 5:
                destroy<Array01343a80<PropertyVec2>>(field);
                break;
            case 6:
                destroy<Array01343a80<PropertyVec3>>(field);
                break;
            case 7:
                destroy<Array01343a80<Float4A>>(field);
                break;
            case 8:
                destroy<Array01343a80<PropertyMat4x4>>(field);
                break;
            case 9:
                destroy<Array01343a80<PropertyColor>>(field);
                break;
            case 10:
                destroy<Array01343a80<Name>>(field);
                break;
            case 12:
                if (property->bits.unknown17 & 1)
                    destroy<Array01343a80<Object016b9108 *>>(field);
                else
                    destroy<Array01343a80<Ref00503fb0<Object016b9108>>>(field);
                break;
            }
        } else {
            switch (property->kind) {
            case 10:
                destroy<Name>(field);
                break;
            case 12:
                if (!(property->bits.unknown17 & 1))
                    destroy<Ref00503fb0<Object016b9108>>(field);
                break;
            }
        }
    }
}
