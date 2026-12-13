/* src/include/tlg_game_request00912740.h: the request the navigation
 * mesh's search, FUN_00912740, works on, and the search itself (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_REQUEST00912740_H
#define TLG_GAME_REQUEST00912740_H

#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the navigation mesh FUN_00912740 searches
 * (tlg_game_mesh00912740.h) */
struct Mesh00912740;

/* derived names: the base of every request FUN_00912740 is handed, told
 * apart by its kind (`mov eax, [rdx + 8]; dec eax; cmp eax, 0xc` at
 * 0x912788, a table of thirteen cases): 1 (0x16c7328,
 * tlg_game_object0134a810.h), 2 (0x16c7368), 4 (0x16c7438,
 * tlg_game_object0134b370.h), 5 (0x16c7478), 8 (0x16d6528), 11 (0x16c7540)
 * and 0xc (0x16c7348). The kind is stored before the derived vptr (`mov
 * dword [rbx+8], 1; mov [rbx], rax` at 0x134b4f4), so the base's
 * constructor sets it; its destructor is empty and in line, and the derived
 * destructors store nothing for it. */
class Request00912740 /* derived name */
{
  public:
    explicit Request00912740(int kind) : kind(kind) {}

    virtual ~Request00912740() {}

    int kind; /* +0x8 */
};

/* derived names: the costs of the 64 areas of a navigation mesh, 1 each,
 * and a mask of the first 16 (one 16-byte store of (0xffff, 0) at 0xb36a9e,
 * the costs eight 32-byte stores of 1.0f; FUN_00b36600 and FUN_003e4c10) */
struct Filter00b36600 { /* derived name */

    Filter00b36600() : mask(0xffff), unknown108(0)
    {
        for (int i = 0; i < 64; ++i)
            costs[i] = 1.0f;
    }

    float costs[64]; /* +0x0 */
    u64 mask;        /* +0x100 */
    u64 unknown108;  /* +0x108 */
};

/* the search: the mesh's object at +0x240 called through its vtable (slot
 * 7, `call [rax+0x38]`), then the request's kind selects the case */
void FUN_00912740(Mesh00912740 *mesh, Request00912740 *request); /* derived name */

/* derived name: the area costs of a query (leaf_00b36600.cpp) */
struct Filter00b36600;

/* derived names: the query of kind 3, the vtable at 0x16c7458
 * (config/vtables.derived.base.txt), whose two slots are the shared empty
 * destructor and the shared deleting one: a point, a radius and the area
 * costs, the rest zero (0xb36ae0 to 0xb36b3d; FUN_00b36600, FUN_003a7c40;
 * FUN_003e4c10 builds two, the first with +0x30 set) */
class Object016c7458 : public Request00912740 /* derived name */
{
  public:
    Object016c7458(const Float4A &point, float radius, const Filter00b36600 *filter)
        : Request00912740(3), point(point), radius(radius), filter(filter), unknown30(0),
          unknown34(0), unknown38(0), unknown40(0.0f, 0.0f, 0.0f, 0.0f), unknown50(0), unknown54(0)
    {
    }

    /* from a four-byte aligned point, lane by lane (FUN_003a7c40: each lane
     * of the path's BasePos a 4-byte load and store in turn) */
    Object016c7458(const Float4 &point, float radius, const Filter00b36600 *filter)
        : Request00912740(3), point(point), radius(radius), filter(filter), unknown30(0),
          unknown34(0), unknown38(0), unknown40(0.0f, 0.0f, 0.0f, 0.0f), unknown50(0), unknown54(0)
    {
    }

    virtual ~Object016c7458() {}

    Float4A point;                /* +0x10 */
    float radius;                 /* +0x20 */
    const Filter00b36600 *filter; /* +0x28 */
    int unknown30;                /* +0x30 */
    int unknown34;                /* +0x34 */
    int unknown38;                /* +0x38 */
    Float4A unknown40;            /* +0x40 */
    int unknown50;                /* +0x50 */
    /* +0x54: read after the search with +0x38 (FUN_00a77b30: `mov edx,
     * [rbp-0x2bc]`, 0xa77f9f, the query at rbp-0x310) */
    int unknown54;
};

#endif
