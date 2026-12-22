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
    int unknown60;   /* +0x60 */
    float unknown64; /* +0x64 */
    int object;      /* +0x68 */
    int ray;         /* +0x6c */
    int unknown70;   /* +0x70 */
    u8 unknown74[0xc];
};

/* derived names: two ints of a result copied as one: FUN_007204d0 reads a
 * result's back as a quad (0x722b75), and clear() below stores an empty one's
 * the same way */
struct Pair013685a0 { /* derived name */

    Pair013685a0() : unknown0(-1), unknown4(0) {}

    int unknown0; /* +0x0: the hit's int at +0x70 */
    int unknown4; /* +0x4: the hit's int at +0x60 */
};

/* derived names: what FUN_013685a0 builds, 0x70 bytes: whether a hit was
 * found, the object's kind, the object and the pointer it gives, then the
 * hit's point, its two vectors and three values */
struct Hits013685a0;

struct Result013685a0 { /* derived name */
    /* FUN_013685a0: the hit at `index` of the set, an empty result when
     * there are no hits; the object's kind and pointer only when it is of
     * one of the three classes */
    Result013685a0(const Hits013685a0 &hits, int index);

    Result013685a0()
        : found(0), kind(0), object(0), unknown10(0), unknown18(0), unknown20(0), unknown24(-1),
          unknown68(0.0f)
    {
    }

    /* made empty again: the first 0x24 bytes cleared (one 32-byte store and
     * one of 4), -1 at +0x24, the pair an empty one's copy (one quad,
     * 0x13685bb), the float zero */
    void clear() /* derived name */
    {
        found = 0;
        kind = 0;
        object = 0;
        unknown10 = 0;
        unknown18 = 0;
        unknown20 = 0;
        unknown24 = -1;
        pair60 = Pair013685a0();
        unknown68 = 0.0f;
    }

    int found;              /* +0x0 */
    int kind;               /* +0x4 */
    Object013685a0 *object; /* +0x8 */
    void *unknown10;        /* +0x10 */
    void *unknown18;        /* +0x18 */
    int unknown20;          /* +0x20 */
    int unknown24;          /* +0x24 */
    u8 unknown28[0x8];
    Float4 point;        /* +0x30 */
    Float4A unknown40;   /* +0x40 */
    Float4A unknown50;   /* +0x50 */
    Pair013685a0 pair60; /* +0x60 */
    float unknown68;     /* +0x68: FUN_007204d0 reads a float (0x722b6c) */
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

Result013685a0::Result013685a0(const Hits013685a0 &hits, int index)
{
    clear();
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
    pair60.unknown0 = entry.unknown70;
    pair60.unknown4 = entry.unknown60;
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
