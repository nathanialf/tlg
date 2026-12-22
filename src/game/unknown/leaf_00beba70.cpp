/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_property00e78f90.h"

class Object016b85e0; /* tlg_game_object016b85e0.h: the scene node */

/* derived names: an object whose name (+0x28) is the path of a property
 * (FUN_005269a0 hands each one of a list to FUN_00bebd10 with a node) */
struct Entry00bebd10 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Name name; /* +0x28 */
};

/* derived names: a property's path made from a name and a node (FUN_00bec050,
 * the constructor, not written: the name and the element first, then the
 * text): the text, the path's name, and an element, -1 for the whole value.
 * 0x40c bytes. */
class PropertyPath00bec050 /* derived name */
{
  public:
    PropertyPath00bec050(const Name &from, Object016b85e0 *node); /* FUN_00bec050 */

    char text[0x400];
    Name name;           /* +0x400 */
    unsigned unknown404; /* +0x404 */
    int element;         /* +0x408 */
};

/* the names markers and layerMarkers (func_00bebe90.cpp), and two more */
extern Name D_58b65e8;
extern Name D_58b65ec;
extern Name D_594996c;
extern Name D_5949970;

/* derived names: the object and the property a dotted path names
 * (leaf_00e73510.cpp) */
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found);

/* derived names: the size of a property's value (FUN_00bec760, not written):
 * the element asked for in, the bytes out */
struct ValueSize00bec760 { /* derived name */
    unsigned bytes;        /* +0x0 */
    int element;           /* +0x4 */
};

void FUN_00bec760(const Property00e78f90 *property, Object016b9108 *object,
                  ValueSize00bec760 *size); /* derived name */

/* derived names: parallel arrays, one entry per column: the entry it was
 * made for (+0x8), an int (+0x10, -1), its name (+0x18), the object holding
 * its value (+0x20), its property (+0x28), its end offset in the values
 * (+0x30), a byte (+0x38: the path's element) and the values themselves
 * (+0x40) */
struct Columns00beba70 { /* derived name */
    u8 unknown0[0x8];
    const Entry00bebd10 **entries; /* +0x8 */
    int *unknown10;                /* +0x10 */
    Name *names;                   /* +0x18 */
    Object016b9108 **objects;      /* +0x20 */
    Property00e78f90 *properties;  /* +0x28 */
    u32 *ends;                     /* +0x30 */
    s8 *flags;                     /* +0x38 */
    u8 *values;                    /* +0x40 */
};

/* derived names: the class whose vtable is at 0x16b7c08
 * (config/vtables.derived.base.txt; built by FUN_005269a0 and others), which
 * fills the columns at +0x10, the current one at +0x8. Slot 1 (0xbeba70)
 * starts the current column with a name: the name assigned, the object
 * cleared, the kind 4, the end four bytes after the previous column's (four
 * for the first) and the byte -1. The arrays are read again after each
 * store. Slot 0 (0xbeb3b0) adds an entry's column. */
class Object016b7c08 /* derived name */
{
  public:
    virtual int FUN_00beb3b0(const Entry00bebd10 *entry, Object016b85e0 *node);
    virtual void FUN_00beba70(const Name &name);

  private:
    u32 current;              /* +0x8 */
    Columns00beba70 *columns; /* +0x10 */
};

void Object016b7c08::FUN_00beba70(const Name &name)
{
    const unsigned i = current;
    columns->names[i] = name;
    columns->objects[i] = 0;
    columns->properties[i].kind = 4;
    columns->ends[i] = i != 0 ? columns->ends[i - 1] + 4 : 4;
    columns->flags[i] = -1;
}

/* derived name: whether an entry's name is a property of the node, or one
 * of the four names the columns know without one (markers and layerMarkers
 * answered before the path is made) */
// NONMATCHING: the second test (after the property lookup fails) is `or` of
// two sete in the build, `setne; setne; and; xor 1` in the base (the and of
// the two inequalities inverted to an int): the branch polarity of the name
// test not found; 373 against 377 bytes, the rest the base's (3 compiles,
// round 1037E). Round 1040E: beb050's chain (`else if (A || B) known = 1;
// else known = 0;`) keeps the short-circuit branch (`je; cmp; sete`, 370
// bytes) and moves `found` above the property in the frame; the base's
// zext-then-xor is InstCombine's form of `zext (xor i1 (and ne ne), true)`,
// a negated and of two inequalities made before the zext (1 compile)
int FUN_00bebd10(const Entry00bebd10 *entry, Object016b85e0 *node)
{
    int known = 1;
    if (!(D_58b65e8 == entry->name || D_58b65ec == entry->name)) {
        PropertyPath00bec050 path(entry->name, node);
        Object016b9108 *found = 0;
        Property00e78f90 property;
        if (FUN_00cbc910(path.name.string(), &property, &found))
            known = 1;
        else
            known = D_594996c == entry->name || D_5949970 == entry->name;
    }
    return known;
}

/* derived names: the class whose vtable is at 0x16b7be8
 * (config/vtables.derived.base.txt; built by FUN_005269a0 beside
 * Object016b7c08), which counts the columns (+0x8) and the bytes their
 * values take (+0xc) before Object016b7c08 fills them. Slot 1 (0xbeb220)
 * counts a column started with a name, four bytes (Object016b7c08's slot 1
 * fills it). */
class Object016b7be8 /* derived name */
{
  public:
    virtual int FUN_00beb050(const Entry00bebd10 *entry, Object016b85e0 *node);
    virtual void FUN_00beb220(const Name &name);

  private:
    unsigned count; /* +0x8 */
    unsigned bytes; /* +0xc */
};

/* derived name: an entry's column counted: a property of the node takes its
 * value's size, aligned to 16 bytes from 16 bytes up; one of the two names
 * known without a property takes four bytes. Answers whether it counted
 * (markers and layerMarkers answer 1 and are not counted). */
int Object016b7be8::FUN_00beb050(const Entry00bebd10 *entry, Object016b85e0 *node)
{
    int counted = 1;
    if (!(D_58b65e8 == entry->name || D_58b65ec == entry->name)) {
        PropertyPath00bec050 path(entry->name, node);
        Property00e78f90 property;
        Object016b9108 *found = 0;
        if (FUN_00cbc910(path.name.string(), &property, &found)) {
            ++count;
            ValueSize00bec760 size;
            size.bytes = 0;
            size.element = path.element;
            FUN_00bec760(&property, found, &size);
            if (size.bytes >= 16)
                bytes = (bytes + 15) & ~15u;
            bytes += size.bytes;
            counted = 1;
        } else if (D_594996c == entry->name || D_5949970 == entry->name) {
            ++count;
            bytes += 4;
            counted = 1;
        } else {
            counted = 0;
        }
    }
    return counted;
}

/* derived name: an entry's column added: a property of the node with its
 * object, its value's room (aligned to 16 bytes from 16 bytes up, the
 * previous column's end moved with it) and the value cleared (128 bytes for
 * an enumeration of kind 1 or an array of kind 10, four for kinds 0 and 3
 * and a single kind 10); one of the two names known without a property
 * gets a property of kind 4 and four bytes. Answers whether a column was
 * added (markers and layerMarkers answer 1 and add none). */
int Object016b7c08::FUN_00beb3b0(const Entry00bebd10 *entry, Object016b85e0 *node)
{
    int added = 1;
    if (!(D_58b65e8 == entry->name || D_58b65ec == entry->name)) {
        PropertyPath00bec050 path(entry->name, node);
        Property00e78f90 property;
        Object016b9108 *found = 0;
        if (FUN_00cbc910(path.name.string(), &property, &found)) {
            const unsigned i = current;
            columns->unknown10[i] = -1;
            columns->entries[i] = entry;
            columns->names[i] = path.name;
            columns->objects[i] = found;
            columns->properties[i] = property;
            ValueSize00bec760 size;
            size.bytes = 0;
            size.element = path.element;
            FUN_00bec760(&property, found, &size);
            unsigned start = i != 0 ? columns->ends[i - 1] : 0;
            if (size.bytes >= 16) {
                start = (start + 15) & ~15u;
                if (i != 0)
                    columns->ends[i - 1] = start;
            }
            columns->ends[i] = start + size.bytes;
            columns->flags[i] = path.element;
            if (const Enumeration00e78f90 *enumeration = property.enumeration) {
                switch (enumeration->kind) {
                case 0:
                    *reinterpret_cast<u32 *>(columns->values + start) = 0;
                    break;
                case 1:
                    memset(columns->values + start, 0, 0x80);
                    break;
                case 3:
                    *reinterpret_cast<float *>(columns->values + start) = 0.0f;
                    break;
                }
            } else if (property.kind == 10) {
                u8 *value = columns->values + start;
                if (property.isArray)
                    memset(value, 0, 0x80);
                else
                    *reinterpret_cast<u32 *>(value) = 0;
            }
            current = i + 1;
            added = 1;
        } else if (D_594996c == entry->name || D_5949970 == entry->name) {
            property.kind = 4;
            property.unknown4 = 0;
            property.unknown9 = 0;
            property.unknown10 = 0;
            property.isArray = 0;
            property.unknown17 = 0;
            property.unknown8 = 0;
            property.index = 0;
            property.offset = 0;
            property.name14.release();
            property.className.release();
            property.enumeration = 0;
            const unsigned i = current;
            columns->unknown10[i] = -1;
            columns->entries[i] = entry;
            columns->names[i] = path.name;
            columns->objects[i] = 0;
            columns->properties[i] = property;
            columns->ends[i] = i != 0 ? columns->ends[i - 1] + 4 : 4;
            columns->flags[i] = -1;
            current = i + 1;
            added = 1;
        } else {
            added = 0;
        }
    }
    return added;
}

void Object016b7be8::FUN_00beb220(const Name &)
{
    ++count;
    bytes += 4;
}
