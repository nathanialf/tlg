/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the three classes a hit's object is told apart by
 * (kinds 1, 3 and 2, tested in that order) */
extern Type00503fb0 *D_5946a58; /* derived name */
extern Type00503fb0 *D_5945e10; /* derived name */
extern Type00503fb0 *D_5948180; /* derived name */

/* derived names: an object a hit can name: of the root class, with a
 * pointer at +0x28 the result takes once its kind is known */
class Object013685a0 : public Object016b9108 /* derived name */
{
  public:
    void *unknown28; /* +0x28 */
};

/* derived names: a ray of the hits: its origin and its direction, the hit's
 * point the origin plus the direction scaled by the hit's distance */
struct Ray013685a0 {  /* derived name */
    Float4 origin;    /* +0x0 */
    Float4 direction; /* +0x10 */
};

/* derived names: one hit, 0x80 bytes: two vectors (the first's w the
 * distance along the ray), three ints, the object's and the ray's indices
 * and an int at +0x70 */
struct Entry013685a0 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    u8 unknown20[0x40];
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */
    int object;    /* +0x68 */
    int ray;       /* +0x6c */
    int unknown70; /* +0x70 */
    u8 unknown74[0xc];
};

/* derived names: what FUN_013685a0 builds, 0x70 bytes: whether a hit was
 * found, the object's kind, the object and the pointer it gives, then the
 * hit's point, its two vectors and three ints. The constructor clears the
 * first 0x24 bytes (one 32-byte store and one of 4) and sets the ints at
 * +0x24 and +0x60 to -1 */
struct Hits013685a0;

struct Result013685a0 { /* derived name */
    /* FUN_013685a0: the hit at `index` of the set, an empty result when
     * there are no hits; the object's kind and pointer only when it is of
     * one of the three classes */
    Result013685a0(const Hits013685a0 &hits, int index);

    Result013685a0()
        : found(0), kind(0), object(0), unknown10(0), unknown18(0), unknown20(0), unknown24(-1),
          unknown60(-1), unknown64(0), unknown68(0)
    {
    }

    int found;              /* +0x0 */
    int kind;               /* +0x4 */
    Object013685a0 *object; /* +0x8 */
    void *unknown10;        /* +0x10 */
    void *unknown18;        /* +0x18 */
    int unknown20;          /* +0x20 */
    int unknown24;          /* +0x24 */
    u8 unknown28[0x8];
    Float4 point;      /* +0x30 */
    Float4A unknown40; /* +0x40 */
    Float4A unknown50; /* +0x50 */
    int unknown60;     /* +0x60 */
    int unknown64;     /* +0x64 */
    int unknown68;     /* +0x68 */
};

/* derived names: a set of hits: the rays at +0x10, the objects at +0x28 and
 * the hits at +0x58 (arrays of 0x18 bytes) */
struct Hits013685a0 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<Ray013685a0> rays;         /* +0x10 */
    Array05943280<Object013685a0 *> objects; /* +0x28 */
    u8 unknown40[0x18];
    Array05943280<Entry013685a0> entries; /* +0x58 */
};

// NONMATCHING: 74/83 in a module with func_00503fb0.cpp (isKindOf inlined), size equal. The one
// residual is the constructor's stores: the base merges +0x60 and +0x64 (-1, 0) into one qword
// (`mov eax, 0xffffffff; mov [rdi+0x60], rax`). DAGCombiner's MergeConsecutiveStores walks up
// from the last store of the sequence only (+0x68) and stops at a store of another type or
// alignment; here the i32 -1 at +0x24 joins the walk and the run starts there, so nothing
// merges. Measured: +0x24 as two shorts merges +0x60/+0x64 (the walk stops at the i16) but
// leaves two word stores; as four bytes, MemCpyOpt's 0xff memset takes +0x60 into its scan and
// lands after it. The base's +0x24 is one dword store of another type or alignment ahead of +0x60.
Result013685a0::Result013685a0(const Hits013685a0 &hits, int index)
    : found(0), kind(0), object(0), unknown10(0), unknown18(0), unknown20(0), unknown24(-1),
      unknown60(-1), unknown64(0), unknown68(0)
{
    if (hits.entries.size() == 0)
        return;
    found = 1;
    const Entry013685a0 &entry = hits.entries.at(index);
    const Ray013685a0 &ray = hits.rays.at(entry.ray);
    Object013685a0 *hit = hits.objects.at(entry.object);
    object = hit;
    const float distance = entry.unknown0.w;
    point =
        Float4(ray.origin.x + ray.direction.x * distance, ray.origin.y + ray.direction.y * distance,
               ray.origin.z + ray.direction.z * distance, ray.origin.w);
    unknown40 = entry.unknown0;
    unknown50 = entry.unknown10;
    unknown60 = entry.unknown70;
    unknown64 = entry.unknown60;
    unknown68 = entry.unknown64;
    if (hit) {
        if (hit->isKindOf(D_5946a58))
            kind = 1;
        else if (hit->isKindOf(D_5945e10))
            kind = 3;
        else if (hit->isKindOf(D_5948180))
            kind = 2;
        else
            return;
        unknown10 = hit->unknown28;
    }
}
