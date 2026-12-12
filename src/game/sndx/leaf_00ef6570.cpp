/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_part.h"
#include "tlg_types.h"

/* derived name: a stream (leaf_00f00860.cpp) */
struct Object00f00860;

/* derived names: a node of a circular doubly linked list, linked to itself
 * when on no list */
struct ListNode00ef6570 { /* derived name */
    ListNode00ef6570 *next;
    ListNode00ef6570 *prev; /* +0x8 */
};

struct Owner00ef6570 { /* derived name */
    u8 unknown0[0x4e8];
    void *shared; /* +0x4e8 */
};

struct Object00ef6570 { /* derived name */
    Owner00ef6570 *owner;
    u8 unknown8[0x3e8];
    SndxPart00f0b5d0 part; /* +0x3f0 */
    ListNode00ef6570 node; /* +0x538 */
    u8 unknown548[8];
    u32 state; /* +0x550 */
    u8 unknown554[0x14];
    Object00f00860 *resource; /* +0x568: a stream (leaf_00f00860.cpp) */
};

void FUN_00f00600(
    Object00f00860 *object); /* derived name: a stream given back (leaf_00f00860.cpp) */

/* derived name: lets go of the object's resource (off its list while the
 * state is 0 or 1, released unless it is the owner's shared one) and stops
 * its part when active or pending; 0 */
// NONMATCHING: the node's prev and the part's second flag addressed from self ([rbx+0x540],
// [rbx+0x4f1]); the base reaches both through the member's pointer ([rax+8], [rdi+0x101]): GEPs
// InstCombine did not merge into self (a node or part reached through another type: lead).
// Round 1794C (1 compile): `&node->prev` and `&part->pending` taken once at the top and used in
// the later blocks: unchanged (19/37; InstCombine merges them into self as before). In 3.7.1
// shouldMergeGEPs refuses only an all-zero GEP over a GEP of several uses ([rax] for node->next
// is that case); the base's [rax+8] and [rdi+0x101] want a GEP whose source is no GEP at the last
// InstCombine of either stage
int FUN_00ef6570(Object00ef6570 *self) /* derived name */
{
    ListNode00ef6570 *node = &self->node;
    SndxPart00f0b5d0 *part = &self->part;
    if (Object00f00860 *resource = self->resource) {
        if (self->state <= 1) {
            ListNode00ef6570 *next = node->next;
            if (next != node) {
                next->prev = node->prev;
                node->prev->next = next;
                node->prev = node;
                node->next = node;
            }
        }
        if (resource != self->owner->shared)
            FUN_00f00600(resource);
    }
    if (part->state || part->pending)
        FUN_00f0b5d0(part, 0);
    return 0;
}
