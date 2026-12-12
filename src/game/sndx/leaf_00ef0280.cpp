/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

/* derived name: a ramp and the ramps started on top of it put on the list
 * `free` */
static inline void rampFree(RampLink00ef0280 *free, Ramp00ef0280 *ramp) /* derived name */
{
    while (Ramp00ef0280 *child = ramp->children.prev->ramp)
        linkMove(free, &child->link);
    linkMove(free, &ramp->link);
}

/* derived names: starts a ramp of a parameter of the player (the kinds and
 * ids FUN_00ef0050 sets) from its value now to `to`. 'F' to 'I' are 'B' to
 * 'E' as a ramp on top of the one in progress, which takes its place on
 * that ramp's list; with none in progress they are 'B' to 'E'. A ramp in
 * progress for the same parameter is used again, a new one comes from the
 * free list of the object at 0x5a8e0a8. For 'D', 'E', 'H' and 'I' the id's
 * low half is the key of a node and is replaced by the node's id. With
 * neither time above zero 'B' to 'E' set the parameter at once. The value
 * the ramp starts from: 'B' the track's, 'D' the node's, 'F' and 'H' where
 * the first ramp on top of the parent (or the parent) ends, 'P' by the
 * id's third byte as FUN_00ef0050 writes it, 'R' 1 unless the id's bit is
 * set; any other kind starts from `value`. */
// NONMATCHING: 1397 bytes for 1401, the blocks in the base's order; two classes left.
// (1) Both copies of rampFree's loop: the base's guard block reads the first child and
// then the free list (0xef0322: `mov rax, [r13+0x20]; mov rcx, [rax+0x10]; mov rax,
// [0x5a8e0a8]; add rax, 0x18; jmp` to the test at 0xef035d) and the latch reads the next
// child itself (0xef0355); here the list comes first and the guard jumps into the
// latch's two loads (two instructions short at 0xef0322 and at 0xef043c). The list as a
// parameter, as a local declared after the child, and a for or a while give this same
// code; D_5a8e0a8 read at each linkMove is read again in the loop (1313 bytes). Lead,
// not shown: the read of D_5a8e0a8 hoisted to before the guard's branch from both
// sides (a definition of D_5a8e0a8 added to this unit as a diagnostic changed nothing).
// (2) Case 'D': the base stores the 0 by itself where no node is found (0xef05d5, `mov
// dword [rbp-0x34], 0`) and a found node's value by the tail it shares with 'B'
// (0xef0657..0xef066d, an integer copy); here the two stores are one (a phi named
// storemerge in the loop's exit, the value through xmm0), with `if (node) ... else` as
// with the two breaks. With that, the stores of 'R' and of 'P' 0x40000 and 0x50000
// (each `vmovss [rbp-0x34], xmm0; jmp` in the base: 0xef04dd, 0xef0632, 0xef07b0) are
// one tail here.
void FUN_00ef0280(Player00ef0800 *player, int kind, u32 id, u8 flag, float value, float to,
                  float unknown3c, float unknown40) /* derived name */
{
    int base = kind;
    if (kind >= 'F' && kind <= 'I')
        base = kind - 4;
    Ramp00ef0280 *parent = 0;
    Ramp00ef0280 *ramp;
    for (ramp = player->ramps.prev->ramp; ramp; ramp = ramp->link.prev->ramp) {
        if (ramp->kind == base && ramp->id == id)
            break;
    }
    if (ramp) {
        if (kind >= 'F' && kind <= 'I') {
            parent = ramp;
            ramp = D_5a8e0a8->freeRamps.prev->ramp;
            if (!ramp)
                return;
        }
        if (kind >= 'B' && kind <= 'E')
            rampFree(&D_5a8e0a8->freeRamps, ramp);
    } else {
        ramp = D_5a8e0a8->freeRamps.prev->ramp;
        if (!ramp)
            return;
        kind = base;
    }
    switch (kind) {
    case 'D':
    case 'E':
    case 'H':
    case 'I': {
        Node00ef0050 *node = player->nodes.next->node;
        for (;; node = node->link.next->node) {
            if (!node)
                return;
            if (node->key == (id & 0xffff))
                break;
        }
        id = (id & 0xffff0000) | node->id;
        break;
    }
    }
    if (unknown3c <= 0.0f && unknown40 <= 0.0f && kind >= 'B' && kind <= 'E') {
        rampFree(&D_5a8e0a8->freeRamps, ramp);
        FUN_00ef0050(player, kind, id, to);
        return;
    }
    switch (kind) {
    case 'B':
        value = player->tracks[id & 0xff].values.read(id >> 16);
        break;
    case 'D': {
        Node00ef0050 *node = player->nodes.prev->node;
        for (;; node = node->link.prev->node) {
            if (!node) {
                value = 0.0f;
                break;
            }
            if (node->id == (u16)id) {
                value = node->values.read(id >> 16);
                break;
            }
        }
        break;
    }
    case 'F':
    case 'H': {
        const Ramp00ef0280 *first = parent->children.next->ramp;
        if (!first)
            first = parent;
        value = first->to;
        break;
    }
    case 'P': {
        const u32 place = id & 0xff0000;
        const u32 index = id & 0xffff;
        switch (place) {
        case 0x50000:
            value = index < 32 ? D_5a8e0a8->levels[index] : 0.0f;
            break;
        case 0x20000:
            FUN_00f0a840(index, &value);
            break;
        case 0x40000:
            value = index < 8 ? player->levels[index] : 0.0f;
            break;
        default:
            FUN_00f0a510(&player->owner->scope, player->object, index, &value);
            break;
        }
        break;
    }
    case 'R':
        value = (player->silent[id >> 5] & (1u << (id & 31))) ? 0.0f : 1.0f;
        break;
    }
    const bool child = kind >= 'F' && kind <= 'I';
    if (child)
        kind -= 4;
    ramp->kind = kind;
    ramp->id = id;
    ramp->from = value;
    ramp->to = to;
    ramp->elapsed = 0.0f;
    ramp->unknown3c = unknown3c;
    ramp->unknown40 = unknown40;
    ramp->flag = flag;
    if (child)
        linkMove(&parent->children, &ramp->link);
    else
        linkMove(&player->ramps, &ramp->link);
}
