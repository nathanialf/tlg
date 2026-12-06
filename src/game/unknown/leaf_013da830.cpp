/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collection00214e10.h"
#include "tlg_game_node.h"
#include "tlg_game_vector.h"

/* derived names: a query from a component or a second one, made into the
 * input of FUN_00f91500 and run into a result set (called by FUN_00f8d0c0,
 * FUN_010532f0 and FUN_010a2e90 with two vectors on their stack). The
 * component's kind is its type's: the classes the pointers at 0x5946a58 (1),
 * 0x5945e10 (3) and 0x5948180 (2) hold, tested in that order. Fields named
 * by offset where their meaning is not traced. */
extern Type00503fb0 *D_5946a58; /* derived name */
extern Type00503fb0 *D_5945e10; /* derived name */
extern Type00503fb0 *D_5948180; /* derived name */

struct Range013da830 { /* derived name: 8-aligned (copied with vmovups) */

    Range013da830() : unknown0(0), unknown8(0), unknownc(-1) {}

    u64 unknown0; /* +0x0 */
    int unknown8; /* +0x8 */
    int unknownc; /* +0xc */
};

/* derived name: the caller's description of the query */
struct QuerySource013da830 {
    Component00503fb0 *component;  /* +0x0: preferred */
    Component00503fb0 *component8; /* +0x8: used when there is no first */
    Range013da830 range;           /* +0x10: taken with the second */
    Vec4 unknown20;                /* +0x20 */
    Vec4 unknown30;                /* +0x30 */
    Vec4 unknown40;                /* +0x40: taken with the first */
    int unknown50;                 /* +0x50 */
    int unknown54;                 /* +0x54 */
    int unknown58;                 /* +0x58 */
};

/* derived name: FUN_00f91500's input */
struct Query013da830 {
    Query013da830()
        : valid(0), kind(0), component(0), node(0), unknown60(-1), unknown64(0), unknown68(0)
    {
    }

    int valid;                    /* +0x0 */
    int kind;                     /* +0x4 */
    Component00503fb0 *component; /* +0x8 */
    Object016b85e0 *node;         /* +0x10 */
    Range013da830 range;          /* +0x18 */
    Vec4 unknown30;               /* +0x30 */
    Vec4 unknown40;               /* +0x40 */
    Vec4 unknown50;               /* +0x50 */
    int unknown60;                /* +0x60 */
    int unknown64;                /* +0x64 */
    int unknown68;                /* +0x68 */
};

/* derived name: the results, a count and the set FUN_00214e10 empties */
struct Results013da830 {
    void clear()
    {
        count = 0;
        FUN_00214e10(&set);
    }

    void run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to);

    int count; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 set; /* +0x10 */
};

void FUN_00f91500(Results013da830 *results, const Query013da830 *query, const Vector4 *from,
                  const Vector4 *to, int mode); /* derived name */

// FUN_013da830
// NONMATCHING: in a mini with func_00503fb0.cpp (derivesFrom inlined) all but one class is
// equal: the three int copies (+0x50..+0x58) are sunk into the merge block here
// (InstCombine's store merge into a two-predecessor successor, after jump threading has
// taken the neither-component edge) where the base keeps them in each branch and retests
// the component in the merge (`mov rcx, rax; test rcx, rcx`). Single-unit adds the
// out-of-line derivesFrom calls.
void Results013da830::run(const QuerySource013da830 &source, const Vector4 &from, const Vector4 &to)
{
    clear();
    Query013da830 query;
    if (source.component) {
        query.valid = 1;
        query.component = source.component;
        query.unknown30 = source.unknown20;
        query.unknown40 = source.unknown30;
        query.unknown50 = source.unknown40;
        query.unknown60 = source.unknown50;
        query.unknown64 = source.unknown54;
        query.unknown68 = source.unknown58;
    } else if (source.component8) {
        query.valid = 1;
        query.component = source.component8;
        query.unknown30 = source.unknown20;
        query.unknown40 = source.unknown30;
        query.range = source.range;
        query.unknown60 = source.unknown50;
        query.unknown64 = source.unknown54;
        query.unknown68 = source.unknown58;
    }
    if (Component00503fb0 *component = query.component) {
        if (isA(component, D_5946a58)) {
            query.kind = 1;
            query.node = component->node;
        } else if (isA(component, D_5945e10)) {
            query.kind = 3;
            query.node = component->node;
        } else if (isA(component, D_5948180)) {
            query.kind = 2;
            query.node = component->node;
        }
    }
    FUN_00f91500(this, &query, &from, &to, source.component ? 2 : 1);
}
