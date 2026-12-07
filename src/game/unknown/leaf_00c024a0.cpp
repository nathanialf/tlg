/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_record00c03530.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the 12-byte slot the device gives FUN_00c03090 for its
 * node, as it gives FUN_00c02f80 (leaf_00c02f80.cpp): a float and two ints */
struct Slot00c02f80 { /* derived name */
    float unknown0;
    int unknown4;
    int unknown8;
};

/* derived names: an object counted by the references an array holds
 * (leaf_00c03470.cpp) and FUN_00c03470, which appends a reference to it */
struct Counted00c03470 : Counted00c14bc0 { /* derived name */
};

void FUN_00c03470(Array05943280<Ref00503fb0<Counted00c03470>> *array,
                  const Ref00503fb0<Counted00c03470> &value); /* derived name */

/* derived names: what the owner asks of each item FUN_00c024a0 is handed
 * (slot 0): zero when the item is to be kept */
struct Filter00c024a0 { /* derived name */
    virtual int test(Counted00c03470 *item, void *context) = 0;
};

/* derived names: the owner FUN_00c024a0 and FUN_00c03090 are handed: the
 * filter of the items at +0xf8, a table of handlers of its own at +0x100
 * for the 'XFOC' walk they build (the default one where null) and the
 * list the kept items are added to at +0x108 */
struct Owner00c03090 : DeviceOwner583950 {             /* derived name */
    Filter00c024a0 *filter;                            /* +0xf8 */
    Handler583950 *walkHandlers;                       /* +0x100 */
    Array05943280<Ref00503fb0<Counted00c03470>> *kept; /* +0x108 */
};

/* derived names: the node FUN_00c03090 handles: its children from +0xc8
 * (their count at +0xd0), each walking the node it holds at +0x38 */
struct Node00c03090 : Node583950 { /* derived name */
    u8 unknown88[0xc8 - 0x88];
    Node583950 **children; /* +0xc8 */
    unsigned count;        /* +0xd0 */
};

/* the handlers of the kinds 17 to 19 (leaf_00c65330.cpp, leaf_00c65490.cpp,
 * leaf_00c655f0.cpp) */
int FUN_00c65330(NodesOwner583950 *self, ParentNode583950Kind17 *node);
int FUN_00c65490(NodesOwner583950 *self, ParentNode583950Kind18 *node);
int FUN_00c655f0(NodesOwner583950 *self, ParentNode583950Kind19 *node);

/* derived name: the default table of the 'XFOC' walk: empty but for the
 * handlers of the kinds 17 to 19 */
static void setWalkDefaults(HandlerTable583950 &table)
{
    memset(table.handlers, 0, sizeof(table.handlers));
    table.handlers[17] = reinterpret_cast<Handler583950>(FUN_00c65330);
    table.handlers[18] = reinterpret_cast<Handler583950>(FUN_00c65490);
    table.handlers[19] = reinterpret_cast<Handler583950>(FUN_00c655f0);
}

/* derived names: a handler of the device owners: the node's three words
 * from the device made zero; when the node has children, an 'XFOC' walk
 * over the owner's own table (the default one where it has none) built on
 * the stack and each child's node at +0x38 handed to it; then the node's
 * child at +0x58 handed to the owner's handlers. Returns 0. */
int FUN_00c03090(Owner00c03090 *self, Node00c03090 *node) /* derived name */
{
    Slot00c02f80 *slot = static_cast<Slot00c02f80 *>(
        self->device->vtable->method0(self->device, node, sizeof(Slot00c02f80)));
    if (slot) {
        slot->unknown0 = 0.0f;
        slot->unknown4 = 0;
        slot->unknown8 = 0;
    }
    if (node->count) {
        HandlerTable583950 defaults;
        Handler583950 *handlers = self->walkHandlers;
        if (!handlers) {
            setWalkDefaults(defaults);
            handlers = defaults.handlers;
        }
        Record00c03530 walker(self->unknown18, self->device, handlers);
        Node583950 **end = node->children + node->count;
        for (Node583950 **child = node->children; child != end; ++child)
            walker.dispatch((*child)->child38);
    }
    self->dispatch(node->child58);
    return 0;
}

/* derived names: the node FUN_00c024a0 handles: its child at +0x28, its
 * items at +0x30 (their count at +0x38) and its children from +0x60 (their
 * count at +0x68), each walking the node it holds at +0x38 */
struct Node00c024a0 { /* derived name */
    u8 unknown0[0x28];
    Node583950 *child;       /* +0x28 */
    Counted00c03470 **items; /* +0x30 */
    unsigned itemCount;      /* +0x38 */
    u8 unknown3c[0x60 - 0x3c];
    Node583950 **children; /* +0x60 */
    unsigned count;        /* +0x68 */
};

/* derived names: a handler of the device owners: each item of the node the
 * owner's filter keeps added to the owner's list; the node's word from the
 * device made zero; when the node has children, an 'XFOC' walk over the
 * owner's own table (the default one where it has none) built on the stack
 * and each child's node at +0x38 handed to it; then the node's child at
 * +0x28 handed to the owner's handlers. Returns 0. */
// NONMATCHING: 177/178 in a mini (740 bytes as the base): the release's count compare reads
// [rbx+8] where the base reuses the raise's address (r14): the release's GEP is a second one,
// made when the temporary's pointer is forwarded across FUN_00c03470 at the link stage, too late
// for GVN (CodeGenPrepare folds it since the item is used in that block). In the base FUN_00c03470
// is this unit's (layout) and known at the unit stage. Defined here it comes out `jmp push` (5
// bytes, its row breaks): push costs 230 at the unit's inliner (threshold 225, remarks), so the
// four-line wrapper is inlined into this function at both sites at the unit stage and push keeps
// three callers at the link (no last-call bonus). Next: a push 5 cheaper (tlg_game_array.h, many users).
int FUN_00c024a0(Owner00c03090 *self, Node00c024a0 *node) /* derived name */
{
    Counted00c03470 **end = node->items + node->itemCount;
    for (Counted00c03470 **items = node->items; items != end; ++items) {
        Counted00c03470 *item = *items;
        if (!self->filter->test(item, self->unknown28) && self->kept)
            FUN_00c03470(self->kept, Ref00503fb0<Counted00c03470>(item));
    }
    void *slot = self->device->vtable->method0(self->device, node, sizeof(int));
    if (slot)
        new (slot) int(0);
    if (node->count) {
        HandlerTable583950 defaults;
        Handler583950 *handlers = self->walkHandlers;
        if (!handlers) {
            setWalkDefaults(defaults);
            handlers = defaults.handlers;
        }
        Record00c03530 walker(self->unknown18, self->device, handlers);
        Node583950 **end = node->children + node->count;
        for (Node583950 **child = node->children; child != end; ++child)
            walker.dispatch((*child)->child38);
    }
    self->dispatch(node->child);
    return 0;
}
