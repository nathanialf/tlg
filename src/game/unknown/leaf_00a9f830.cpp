/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_math.h"

/* derived names: one entry of the 24-bucket table FUN_00a9f830 searches: the
 * name's hash and the name (`cmp dword [rcx], eax; cmp dword [rcx+4], eax`),
 * a float added to the level at +0x8, the bucket's next entry at +0x10 */
struct Entry00a9f830 /* derived name */
{
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    float value;         /* +0x8 */
    Entry00a9f830 *next; /* +0x10 */
};

/* derived names: the object FUN_00aa55a0 hands over with the table of its
 * name (+0x74, the outer table's key at 0xaa6dae): the level written at
 * +0xa0 from the base at +0xa4 and the offsets at +0x78 and +0x84, kept at 0
 * or above, and replaced by the fixed level at +0xc4 when that is not
 * negative. Only the fields read here are traced. */
struct Object00a9f830 /* derived name */
{
    u8 unknown0[0x74];
    Name name74;    /* +0x74 */
    float offset78; /* +0x78 */
    u8 unknown7c[0x8];
    float offset84; /* +0x84 */
    u8 unknown88[0x18];
    float levelA0; /* +0xa0 */
    float baseA4;  /* +0xa4 */
    u8 unknownA8[0x1c];
    float fixedC4; /* +0xc4 */
};

extern const char D_15a7380[10];

/* derived name: the level of an object from the table of its name: the
 * entry of the 9-character name D_15a7380 (a guarded static, interned with a
 * copy of its string, `xor ecx, ecx`) adds its value and the offset at +0x84,
 * no entry the offset at +0x78 (the sums keep the base's order once
 * reassociated: Reassociate ranks each load by its place in the block and
 * puts the last one read first, cookbook 13180) */
void FUN_00a9f830(Object00a9f830 *object, const NameTable<Entry00a9f830, 24> *table)
{
    static Name D_582a660(D_15a7380, false);
    const Entry00a9f830 *entry = table->find(D_582a660.index);
    if (entry)
        object->levelA0 = entry->value + object->baseA4 + object->offset84;
    else
        object->levelA0 = object->offset78 + object->baseA4;
    if (object->levelA0 < 0.0f)
        object->levelA0 = 0.0f;
    if (object->fixedC4 >= 0.0f)
        object->levelA0 = object->fixedC4;
}

/* derived names: the holder FUN_00a9efd0 reads the two points of through the
 * pointer at +0x28 of its object */
struct Owner00a9efd0 /* derived name */
{
    u8 unknown0[0x120];
    Float4A point120; /* +0x120 */
    u8 unknown130[0x10];
    Float4A point140; /* +0x140 */
};

/* derived names: the object FUN_00aa55a0 hands FUN_00a9efd0: its holder at
 * +0x28, two points at +0x50 and +0x60 taken from the holder's, the distance
 * at +0x70 and a flag byte at +0xad (bit 1 keeps the points). Only the
 * fields read here are traced. */
struct Object00a9efd0 /* derived name */
{
    u8 unknown0[0x28];
    Owner00a9efd0 *owner28; /* +0x28 */
    u8 unknown30[0x20];
    Float4A point50;  /* +0x50 */
    Float4A point60;  /* +0x60 */
    float distance70; /* +0x70 */
    u8 unknown74[0x39];
    u8 flagsAD; /* +0xad */
};

extern const char D_15a7326[16];

/* derived name: the points of an object taken from its holder unless the
 * entry of the 15-character name D_15a7326 (a guarded static, interned with
 * a copy of its string) holds a value that is not 0 and the object's flag
 * keeps them; then the distance from the first point to the given one */
void FUN_00a9efd0(Object00a9efd0 *object, const NameTable<Entry00a9f830, 24> *table,
                  const Float4A &point)
{
    static Name D_582a5e0(D_15a7326, false);
    const Entry00a9f830 *entry = table->find(D_582a5e0.index);
    if (!entry || entry->value == 0.0f || !(object->flagsAD & 2)) {
        object->point50 = object->owner28->point120;
        object->point60 = object->owner28->point140;
    }
    float x = object->point50.x - point.x;
    float y = object->point50.y - point.y;
    float z = object->point50.z - point.z;
    object->distance70 = sqrtf(x * x + y * y + z * z);
}
