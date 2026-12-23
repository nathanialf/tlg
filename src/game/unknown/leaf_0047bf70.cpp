/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the kinds of a type's property the registrations give
 * (tlg_game_property00e78f90.h) and the bits of its flags read here */
enum PropertyKind0047bf70 /* derived name */
{
    PROPERTY_INT = 0,        /* derived name */
    PROPERTY_FLAGS = 1,      /* derived name */
    PROPERTY_KIND2 = 2,      /* derived name: not traced */
    PROPERTY_KIND3 = 3,      /* derived name: not traced */
    PROPERTY_FLOAT = 4,      /* derived name */
    PROPERTY_FLOAT2 = 5,     /* derived name */
    PROPERTY_FLOAT3 = 6,     /* derived name */
    PROPERTY_VECTOR = 7,     /* derived name: a vector or a rotation */
    PROPERTY_KIND8 = 8,      /* derived name: not traced */
    PROPERTY_COLOUR = 9,     /* derived name: a colour and its intensity */
    PROPERTY_NAME = 10,      /* derived name */
    PROPERTY_REFERENCE = 12, /* derived name */
    PROPERTY_NAME13 = 13     /* derived name: a name too (0x47c0ed) */
};

enum PropertyFlag0047bf70 /* derived name */
{
    PROPERTY_ROTATION = 0x20, /* derived name: the kind 7's second element type */
    PROPERTY_LOCKED = 0x400,  /* derived name: the array carries its lock */
    PROPERTY_ARRAY = 0x10000  /* derived name: "isArray" (FUN_00c8af90) */
};

/* derived name: an array of a kind's elements read for one name: none is
 * taken, the array's lock is taken and given back when it carries one */
template <class T> static inline void readArray(void *data, unsigned flags)
{
    Array01343a80<T> *array = static_cast<Array01343a80<T> *>(data);
    if (flags & PROPERTY_LOCKED)
        array->lock.lock();
    if (flags & PROPERTY_LOCKED)
        array->lock.unlock();
}

/* derived name: FUN_0047bf70: a property's value as a name: a name's own
 * (kinds 10 and 13) or the name of the object a reference holds (kind 12);
 * any other kind and an array leave `value` as it is. An array still has
 * its lock taken and given back, in an arm for each kind (the table at
 * 0x15583c4: the kind 11 has none, the kind 7 has two): the reader is
 * written over the element's type and FUN_00479ed0 is the one caller read
 * that asks it for a name. */
void FUN_0047bf70(int kind, unsigned flags, unsigned offset, Object016b9108 *object, Name *value)
{
    void *data = reinterpret_cast<u8 *>(object) + offset;
    if (flags & PROPERTY_ARRAY) {
        switch (kind) {
        case PROPERTY_INT:
            readArray<int>(data, flags);
            break;
        case PROPERTY_FLAGS:
            readArray<u32>(data, flags);
            break;
        case PROPERTY_KIND2:
            readArray<s64>(data, flags);
            break;
        case PROPERTY_KIND3:
            readArray<u64>(data, flags);
            break;
        case PROPERTY_FLOAT:
            readArray<float>(data, flags);
            break;
        case PROPERTY_FLOAT2:
            readArray<float[2]>(data, flags);
            break;
        case PROPERTY_FLOAT3:
            readArray<float[3]>(data, flags);
            break;
        case PROPERTY_VECTOR:
            if (flags & PROPERTY_ROTATION)
                readArray<Quaternion>(data, flags);
            else
                readArray<Float4A>(data, flags);
            break;
        case PROPERTY_KIND8:
            readArray<u8>(data, flags);
            break;
        case PROPERTY_COLOUR:
            readArray<Float4>(data, flags);
            break;
        case PROPERTY_NAME:
            readArray<Name>(data, flags);
            break;
        case PROPERTY_REFERENCE:
            readArray<Object016b9108 *>(data, flags);
            break;
        case PROPERTY_NAME13:
            readArray<Name>(data, flags);
            break;
        }
    } else {
        switch (kind) {
        case PROPERTY_NAME:
            *value = *static_cast<const Name *>(data);
            break;
        case PROPERTY_REFERENCE:
            if (const Object016b9108 *held = *static_cast<Object016b9108 **>(data))
                *value = held->name;
            break;
        case PROPERTY_NAME13:
            *value = *static_cast<const Name *>(data);
            break;
        }
    }
}
