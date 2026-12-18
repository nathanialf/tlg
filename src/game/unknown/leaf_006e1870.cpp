/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7810.h"
#include "tlg_game_owner006e1870.h"
#include "tlg_types.h"

/* derived names: the entry taken out of each list it is in: the last entry
 * of the list told its new place (unless the list holds one entry, or the
 * entry's place equals the count), the entry replaced by the last and its
 * place cleared. The first list goes through Array05943280::removeSwap (the
 * place passed, so read before the count); the second is written out with
 * the last index taken first (`mov ecx, [rdi+0x30]; mov eax, [rsi+0x40]`
 * after the store: GVN's load PRE puts each reload at the end of the block
 * that stored, in the order the join reads them, GVN.cpp:1672 and :2398),
 * the test `last > place` (`cmp edx, eax; jbe`) and the last dropped by
 * removeLast(1) */
void FUN_006e1870(Owner006e1870<ControllerExt> *owner, ControllerExt *entry) /* derived name */
{
    if (entry->index3c >= 0) {
        const int count = owner->first.size();
        if (count > 1 && count != entry->index3c)
            owner->first.at(count - 1)->index3c = entry->index3c;
        owner->first.removeSwap(entry->index3c);
        entry->index3c = -1;
    }
    if (entry->index40 >= 0) {
        const int count = owner->second.size();
        if (count > 1 && count != entry->index40)
            owner->second.at(count - 1)->index40 = entry->index40;
        const unsigned last = owner->second.size() - 1;
        if (last > unsigned(entry->index40))
            owner->second[entry->index40] = owner->second[last];
        owner->second.removeLast(1);
        entry->index40 = -1;
    }
}

/* derived names: the same over the places at +0x38 and +0x3c */
void FUN_007b2350(Owner006e1870<Object016c78d0> *owner, Object016c78d0 *entry) /* derived name */
{
    if (entry->index38 >= 0) {
        const int count = owner->first.size();
        if (count > 1 && count != entry->index38)
            owner->first.at(count - 1)->index38 = entry->index38;
        owner->first.removeSwap(entry->index38);
        entry->index38 = -1;
    }
    if (entry->index3c >= 0) {
        const int count = owner->second.size();
        if (count > 1 && count != entry->index3c)
            owner->second.at(count - 1)->index3c = entry->index3c;
        const unsigned last = owner->second.size() - 1;
        if (last > unsigned(entry->index3c))
            owner->second[entry->index3c] = owner->second[last];
        owner->second.removeLast(1);
        entry->index3c = -1;
    }
}

/* derived names: the entry put in its owner's lists as FUN_007b2080 puts
 * the other class's, its places at +0x3c and +0x40 (called by the entry's
 * constructor FUN_0069b4c0) */
void FUN_006e15a0(Owner006e1870<ControllerExt> *owner, ControllerExt *entry) /* derived name */
{
    if (!entry->node) {
        entry->index40 = owner->second.add(entry);
        return;
    }
    Ref00503fb0<Object016b85e0> parent(entry->node);
    if (parent.get()->unknown24 & 1)
        entry->index3c = owner->first.add(entry);
    else
        entry->index40 = owner->second.add(entry);
}

/* derived names: the entry put in its owner's lists: the first when its
 * parent has bit 0 of its flags set, else the second, its place kept
 * (+0x38, +0x3c); the parent held by a reference meanwhile (called by the
 * entry classes' constructors, FUN_004233f0 and FUN_006d2bf0), as
 * FUN_006e15a0 puts ControllerExt's */
void FUN_007b2080(Owner006e1870<Object016c78d0> *owner, Object016c78d0 *entry) /* derived name */
{
    if (!entry->node) {
        entry->index3c = owner->second.add(entry);
        return;
    }
    Ref00503fb0<Object016b85e0> parent(entry->node);
    if (parent.get()->unknown24 & 1)
        entry->index38 = owner->first.add(entry);
    else
        entry->index3c = owner->second.add(entry);
}

/* derived names: the complete destructors: the entry taken out of its
 * owner's lists when there is an owner (the pointer at 0x57c9390 read once),
 * then the Name at +0x34 and the base's (Object016b9108's destructor,
 * inlined); FUN_006e1350 and FUN_007b1e30, slot 1, are the deleting ones.
 * Each destructor is its class's key function, so this file emits the
 * vtables. */
ControllerExt::~ControllerExt()
{
    if (Object057c9390 *object = D_57c9390) {
        if (object->unknown28)
            FUN_006e1870(object->unknown28, this);
    }
}

Object016c78d0::~Object016c78d0()
{
    if (Object057c9390 *object = D_57c9390) {
        if (object->unknown20)
            FUN_007b2350(object->unknown20, this);
    }
}

/* derived names: the owner's tick (called with the game's owner by
 * FUN_013320a0). The entries of the second list whose parent has bit 0 of
 * its flags set go to the first (its block grown through the owner the
 * block's header names, 0x7b2494), then each entry of the first list whose
 * parent is gone or has the bit clear goes back to the second, and every
 * other one is ticked through slot 11 with the game's rate (read once,
 * before the lists) unless bit 1 of its flags at +0x48 is set. */
// NONMATCHING: 214/216, 759 bytes for 759 (single unit, round 1729E, 4 compiles): one pair of
// instructions in the second loop's header is in the other order: the base widens the counter
// before it spills it (`movsxd rdi, esi; mov [rbp-0x30], esi` at 0x7b2577), the build spills
// first. The first loop's header is the base's (`movsxd r14, edi; mov [rbp-0x30], rdi`: a
// 64-bit slot there, a 32-bit one here). Settled by bytes: the counters unsigned and the
// elements read through at(int) (`movsxd` with `jb`: an int counter is widened to 64 bits,
// 14/216; operator[] zero-extends, 66/216); the first list's append through pushOwned with
// the place read before it; the second's through add(). Excluded: the second loop's branches
// in the other order (the same bytes). Where the order is made (1731E, the machine dumps of the
// single unit, two diagnostics): the greedy allocator puts the spill BEFORE the MOVSX in both
// loops' headers (`MOV32mr <fi>, %ESI; %RDI = MOVSX64rr32 %ESI` after the rewriter, and
// `MOV64mr <fi>, %RDI; %R14 = MOVSX64rr32 %EDI` in loop 1); the post-RA scheduler then moves
// the MOVSX up where it is free to (loop 1: it defines r14) and cannot here, because the
// MOVSX defines rdi, which the store's esi is part of (an anti-dependence). So the base's
// allocator left the spill AFTER the MOVSX in this header: the copy into the spilled interval
// placed after the block's last use (SplitKit's leaveIntvAfter: the block live-in in the
// register and live-out on the stack) where this build enters the spilled interval at the
// block's start. Next: what makes the header a live-in-register block of the split's region
// (the counter's interval over the two predecessors, 0x7b2575 and the latch at 0x7b26ce).
void FUN_007b23f0(Owner006e1870<Object016c78d0> *owner) /* derived name */
{
    const float rate = D_5938c40->unknown19c;
    for (unsigned i = 0; i < owner->second.size();) {
        Object016c78d0 *entry = owner->second.at(i);
        if (entry->node && (entry->node->unknown24 & 1)) {
            const unsigned index = owner->first.size();
            owner->first.pushOwned(entry);
            entry->index38 = index;
            const int count = owner->second.size();
            if (count > 1 && count != entry->index3c)
                owner->second.at(count - 1)->index3c = entry->index3c;
            const unsigned last = owner->second.size() - 1;
            if (last > unsigned(entry->index3c))
                owner->second[entry->index3c] = owner->second[last];
            owner->second.removeLast(1);
            entry->index3c = -1;
        } else {
            ++i;
        }
    }
    for (unsigned i = 0; i < owner->first.size();) {
        Object016c78d0 *entry = owner->first.at(i);
        if (!entry->node || !(entry->node->unknown24 & 1)) {
            entry->index3c = owner->second.add(entry);
            if (entry->index38 >= 0) {
                const int count = owner->first.size();
                if (count > 1 && count != entry->index38)
                    owner->first.at(count - 1)->index38 = entry->index38;
                owner->first.removeSwap(entry->index38);
                entry->index38 = -1;
            }
        } else {
            if (!(entry->flags48 & 2))
                entry->slot11(rate);
            ++i;
        }
    }
}
