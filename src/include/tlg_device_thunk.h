/* An object at +0xf0 of its owner whose first virtual method takes a pointer
 * and an int and returns a pointer (the handlers FUN_00599340, FUN_00599dc0
 * and FUN_00c02790 store through it); three matched thunks in src/game/unknown/ forward their own
 * second argument to it with a constant and return 0. derived names. */
#ifndef TLG_DEVICE_THUNK_H
#define TLG_DEVICE_THUNK_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

struct Device583950Vtable {
    void *(*method0)(void *self, void *arg, int mode);
};

struct Device583950 {
    Device583950Vtable *vtable;
};

struct Owner583950;
struct Table0135b360; /* tlg_game_table0135b360.h */

/* A value of three floats, as the owner holds one of type 7 and
 * FUN_0057fd20 copies one between its two lists. derived name */
struct Vector583950 {
    float x;
    float y;
    float z;
};

struct
    Machine005888f0; /* derived name: what the 'XAIT' owners hold at +0x1b0 (tlg_game_machine005888f0.h) */

/* An entry of the handler tables FUN_00525530 fills: the owner and a node. */
typedef int (*Handler583950)(Owner583950 *self, void *arg);

/* A node the handlers are given: the int at +0x24 indexes the owner's handler
 * table (0 is none); the handlers FUN_0057fc70 and its siblings dispatch the
 * node held at +0x28, +0x30, +0x38 or +0x58. derived names. */
struct Node583950 {
    u8 unknown0[0xc];
    Name name; /* +0xc: FUN_00c10330 appends it to the walker's names */
    u8 unknown10[0x14];
    int kind;            /* +0x24 */
    Node583950 *child;   /* +0x28 */
    Node583950 *child30; /* +0x30 */
    Node583950 *child38; /* +0x38 */
    u8 unknown40[8];
    int value48; /* +0x48, stored by FUN_00596780 */
    u8 unknown4c[0xc];
    Node583950 *child58; /* +0x58 */
    u8 unknown60[0x24];
    /* +0x84, derived name: bit 0 marks the ring's entry FUN_00c10210 keeps
     * at +0x1cc, bit 1 keeps it out of the ring while that entry stands */
    u8 flags84;
};

class Object016b9108;

/* derived name: the children's answers joined under the owner (mode 0 all,
 * 1 any), bit 0 of `invert` turning the answer round; the context is
 * handed to the owner's report (leaf_00c0f8b0.cpp) */
int FUN_00c0f8b0(Owner583950 *self, Object016b9108 **children, unsigned count, int mode, int invert,
                 void *context);

/* A node of the kind FUN_0058da20 and its two copies are given: the index of
 * its Name at +0x2c (the name table, tlg_game_name.h) and the node of the
 * list it refers to at +0x38. derived names. */
struct NamedNode583950 {
    u8 unknown0[0x2c];
    unsigned name; /* +0x2c */
    u8 unknown30[8];
    void *target; /* +0x38 */
};

/* The owner's list of nodes: a count and an array of pointers (read by
 * FUN_00583980 and its six copies). derived names. */
struct NodeList583950 {
    /* the storage of the node at an index: the first node's value is at the
     * start of the storage, each later one's at its offset (FUN_0057f430)
     * derived name */
    char *valueAt(unsigned index) const
    {
        const int offset = index != 0 && index < count ? offsets[index - 1] : 0;
        return values + offset;
    }

    u8 unknown0[8];
    unsigned count; /* +0x8 */
    void **items;   /* +0x10 */
    int *offsets;   /* +0x18: the byte offset of each node's value from the second on */
    u8 *states;     /* +0x20: a byte for each node (FUN_00583bb0) */
    char *values;   /* +0x28 */
};

/* A node of the kind FUN_00583bb0 is given: the flags at +0x28. derived names. */
struct StateNode583950 {
    u8 unknown0[0x28];
    u8 flags; /* +0x28 */
};

/* What a call is given: a node, and the node's value where the call needs
 * it (FUN_005995c0 copies both in one assignment: `mov [rcx+r11+0x18],
 * rsi; mov [rcx+r11+0x20], r8` with the queue read once). derived names */
struct CallArguments583950 {
    void *node;
    void *value; /* +0x8 */
};

/* A function the call queue holds: given the VM and the arguments it was
 * queued with (FUN_0059d280 and FUN_005997c0 read the node and the value
 * through the second argument); returns 0 (FUN_0059d280). derived name */
typedef int (*CallFunction583950)(void *vm, const CallArguments583950 *arguments);

struct Shape00c10900; /* derived name (leaf_00c10900.cpp) */
struct View00c10900;  /* derived name (leaf_00c10900.cpp) */

/* What a blend of the machine's calls is given (FUN_005888f0 and
 * FUN_00c10900 queue one; FUN_00c08630 reads the weight as a float,
 * 0xc08656): the weight, a pointer FUN_005888f0 takes from its node, the
 * target's and the source's parts, the count and the node. derived names */
struct Blend583950 {
    float weight;             /* +0x0 */
    void *unknown8;           /* +0x8 */
    Shape00c10900 *shape;     /* +0x10 */
    View00c10900 *view;       /* +0x18 */
    int sourceId;             /* +0x20 */
    View00c10900 *sourceView; /* +0x28 */
    int count;                /* +0x30 */
    int unknown34;            /* +0x34 */
    void *node;               /* +0x38 */
};

/* An entry of the call queue: the function at +0x0 and, from +0x10, what
 * it is given: a node and its value (FUN_0059d3f0 and its four copies), or
 * a blend (FUN_005888f0); 0x60 bytes. derived names */
struct Call583950 {
    CallFunction583950 function;
    u8 unknown8[8];

    union {
        CallArguments583950 arguments; /* +0x10 */
        Blend583950 blend;             /* +0x10 */
    };

    u8 unknown50[0x10];
};

/* A queue of calls: its capacity, its size and the entries from +0x8.
 * derived names */
struct CallQueue583950 {
    unsigned capacity;
    unsigned size;       /* +0x4 */
    Call583950 calls[1]; /* +0x8 */
};

/* The owner's frame at +0x110: a depth and the call queue (FUN_0059ab60,
 * FUN_00c0bc10 and FUN_00c0bcb0 append a call to it). derived names */
struct CallFrame583950 {
    /* appends a call when a slot after it is left (derived name) */
    bool push(CallFunction583950 function)
    {
        const unsigned next = queue->size + 1;
        if (next >= queue->capacity)
            return false;
        queue->calls[queue->size].function = function;
        queue->size = next;
        return true;
    }

    /* appends a call with the node it is given, the slot's index read once
     * (FUN_0059d3f0 and its four copies: `mov esi, [rcx+4]`, the function
     * and the node stored at that index, the queue read again before each
     * store). derived name */
    bool push(CallFunction583950 function, void *argument)
    {
        const unsigned size = queue->size;
        const unsigned next = size + 1;
        if (next >= queue->capacity)
            return false;
        queue->calls[size].function = function;
        queue->calls[size].arguments.node = argument;
        queue->size = next;
        return true;
    }

    /* appends a call with the node and its value, the same way
     * (FUN_005995c0); the arguments are a copy, read before the queue is
     * written (FUN_00c0e720 takes them from its node: `vmovups xmm0,
     * [rbx+0x28]` ahead of the function's store). derived name */
    bool push(CallFunction583950 function, CallArguments583950 arguments)
    {
        const unsigned size = queue->size;
        const unsigned next = size + 1;
        if (next >= queue->capacity)
            return false;
        queue->calls[size].function = function;
        queue->calls[size].arguments = arguments;
        queue->size = next;
        return true;
    }

    /* appends a call with a blend, the same way (FUN_005888f0's 0x588eb6:
     * the slot's index read once, the queue read again before the blend's
     * stores and the size's), one level deeper when there was room.
     * derived name */
    void pushDeeper(CallFunction583950 function, const Blend583950 &blend)
    {
        const unsigned size = queue->size;
        const unsigned next = size + 1;
        if (next >= queue->capacity)
            return;
        queue->calls[size].function = function;
        queue->calls[size].blend = blend;
        queue->size = next;
        ++depth;
    }

    /* appends a call one level deeper (FUN_00c0bc10, FUN_00c0bcb0). derived
     * name */
    void pushDeeper(CallFunction583950 function)
    {
        if (push(function))
            ++depth;
    }

    int depth;
    CallQueue583950 *queue; /* +0x8 */
};

/* A list of nodes with its current index: the owner has two, at +0x38 and
 * +0x190 (FUN_00af09d0 and its three copies search both). derived names */
struct NodeCursor583950 {
    /* the first node of a list current (derived name) */
    explicit NodeCursor583950(NodeList583950 *list_) : current(0), list(list_) {}

    /* finds a node of the list, searched from the current index to the
     * end, then from the start up to the current index: false when it is
     * not in the list, else its index in the argument (derived name) */
    bool find(void *node, unsigned &index) const
    {
        const NodeList583950 *nodes = list;
        unsigned at = current;
        bool found = false;
        for (unsigned i = current; i < nodes->count; ++i) {
            if (nodes->items[i] == node) {
                at = i;
                found = true;
                break;
            }
        }
        if (!found) {
            for (unsigned i = 0; i < current; ++i) {
                if (nodes->items[i] == node) {
                    at = i;
                    found = true;
                    break;
                }
            }
        }
        if (found)
            index = at;
        return found;
    }

    /* makes a node of the list the current one: false when it is not in
     * the list (derived name) */
    bool select(void *node)
    {
        unsigned index;
        if (!find(node, index))
            return false;
        current = index;
        return true;
    }

    /* the storage of the current node: the first node's value is at the
     * start of the list's storage, each later one's at its offset (derived
     * name) */
    char *value() const
    {
        const NodeList583950 *nodes = list;
        const int offset = current != 0 && current < nodes->count ? nodes->offsets[current - 1] : 0;
        return nodes->values + offset;
    }

    /* the state byte of the current node, null when the index is past the
     * list's end (derived name) */
    u8 *state() const
    {
        const NodeList583950 *nodes = list;
        return current < nodes->count ? &nodes->states[current] : 0;
    }

    /* makes a node of the list the current one and returns its state byte;
     * null when the node is not in the list (derived name) */
    u8 *selectState(void *node)
    {
        if (!select(node))
            return 0;
        return state();
    }

    unsigned current; /* the index of the current node in the list */
    u8 unknown4[4];
    NodeList583950 *list; /* +0x8 */
};

/* a four-character code as its characters lie in memory, the first at the
 * lowest address (derived name) */
inline unsigned fourCharCode(char a, char b, char c, char d)
{
    return (unsigned)(unsigned char)a | (unsigned)(unsigned char)b << 8 |
           (unsigned)(unsigned char)c << 16 | (unsigned)(unsigned char)d << 24;
}

/* The value a node of the walk keeps when the walk goes on below it: the
 * node to walk at +0x10, the list it walks over at +0x20 and the owner's
 * +0x100 at +0x28, each the owner's own where null (FUN_00c020e0,
 * FUN_0058c560; FUN_0057f430 searches the list of each node of the type at
 * 0x58b6258, registered as "AnimationBhvExtern", 0x50 bytes: this is the
 * node's value in the list's storage, not the node). derived names */
struct WalkValue583950 {
    u8 unknown0[0x10];
    Node583950 *node; /* +0x10 */
    u8 unknown18[8];
    NodeList583950 *list; /* +0x20 */
    void *unknown28;      /* +0x28 */
};

/* The value of a node that keeps a ring of 16 nodes to walk and the lists
 * each walks over (the owner's own where null), the first and the last
 * index taken and the last index walked (FUN_00c01cc0; FUN_0057f430
 * searches the lists of each node of the type at 0x58b6e80). derived names
 * The node is an "AnimationStateMachine" (the executable's type
 * registration: type record 0x58b6e80, 0x70 bytes, parent BhvNode, its
 * fields debugFlags at +0x28, the AnimationState references from +0x30 and
 * two floats at +0x68 and +0x6c); this is not that object but the value the
 * node keeps in the walked list's storage (NodeList583950::valueAt, the
 * cursor's value()), 0x1d8 bytes by its own reads (+0x1d4); the nodes of
 * the ring are "AnimationState" nodes (0x58b6970, whose registered "flags"
 * is Node583950's +0x84, FUN_005f2910). */
struct WalkRing583950 {
    Node583950 *nodes[16];     /* +0x0 */
    void *values[16];          /* +0x80, derived name: what FUN_00c10210 stores beside each node */
    NodeList583950 *lists[16]; /* +0x100 */
    /* +0x180, derived name: a float of each entry FUN_00c10330 clears as it
     * enters it (its store is not ordered against the int at +0x1cc: the
     * read of +0x1cc is taken above it, 0xc1067d) */
    float unknown180[16];
    unsigned first; /* +0x1c0 */
    unsigned last;  /* +0x1c4 */
    /* +0x1c8 and +0x1cc, derived names: the lesser of the last index plus
     * one and the next index (FUN_00c10210), and the index of the last entry
     * whose node has bit 0 of +0x84 set */
    unsigned unknown1c8;
    unsigned unknown1cc;
    unsigned walked; /* +0x1d0 */
    u16 unknown1d4;  /* +0x1d4, derived name: one bit per entry, cleared as it is stored */
};

/* Where FUN_0057f430 found a node: its value and its state byte. derived
 * names */
struct Found0057f430 {
    char *value;
    u8 *state; /* +0x8 */
};

/* finds a node in a list, then in the lists the list's walking nodes go
 * over, depth first; on success the node's value and state byte are stored
 * and 1 returned, else 0 (leaf_0057f430.cpp) */
int FUN_0057f430(Found0057f430 *found, NodeList583950 *list, void *node); /* derived name */

/* What every handler of the tables FUN_00525530, FUN_00be6da0 and their
 * callers fill is given: the list with its current index and the table of
 * handlers by kind. The owner is not the object that holds the tables: each
 * walk builds one on its stack, a four-character code at +0x0 ('XAOC',
 * 'XAER', 'XAIT', 'XAAS', 'XFIT'), with +0x48 pointing at one table of
 * FUN_00525530's object or at a table on the same stack (FUN_005269a0
 * builds them, then calls the handler with the stack object in rdi; a
 * handler that walks further builds the next one, FUN_00588200,
 * FUN_00591f30). What follows +0xf0 differs by code: an owner of each kind
 * derives from this one. derived name */
struct Owner583950 {
    /* an owner of the given codes over a list, with its handlers (the
     * 'XFIT' owners of FUN_00588200 and FUN_005890d0). derived name */
    Owner583950(unsigned code_, unsigned parentCode_, NodeList583950 *list, void *unknown18_,
                Handler583950 *table, Object016b9108 *unknown28_)
        : code(code_), parentCode(parentCode_), unknown8(-1), timeStep(0), unknown10(0),
          unknown18(unknown18_), unknown28(unknown28_), unknown30(0), cursor(list), handlers(table),
          unknownd8(0)
    {
    }

    /* runs a node's children in a mode (FUN_00c0f8b0): the mode is read
     * before the children (`mov ecx, [rbx+0x2c]; mov rsi, [rbx+0x30]; mov
     * edx, [rbx+0x38]` at all 14 callers). derived name */
    int runChildren(int mode, Object016b9108 **children, unsigned count)
    {
        return FUN_00c0f8b0(this, children, count, mode, 0, 0);
    }

    /* finds a node of the list (derived name) */
    bool find(void *node, unsigned &index) const
    {
        return cursor.find(node, index);
    }

    /* makes a node of the list the current one; nothing changes when the
     * node is not in it (FUN_00583980 and the six handlers of the same
     * body). derived name */
    void select(void *node)
    {
        cursor.select(node);
    }

    /* the storage of the current node: the first node's value is at the
     * start of the list's storage, each later one's at its offset
     * (FUN_0058da20 and its two copies; FUN_0057f9d0 and FUN_00584df0 read
     * the same fields). derived name */
    char *currentValue() const
    {
        return cursor.value();
    }

    /* the state byte of the current node, null when the index is past the
     * list's end. derived name */
    u8 *currentState() const
    {
        return cursor.state();
    }

    /* makes a node of the list the current one and returns its state byte;
     * null when the node is not in the list (FUN_00583bb0). derived name */
    u8 *selectState(void *node)
    {
        return cursor.selectState(node);
    }

    /* selectState's byte, 0 for a node not in the list (node_state.cpp): the
     * link inlines it at FUN_0059a680 and the executable keeps no copy.
     * derived name */
    u8 stateOf(void *node);

    /* clears the state byte of a node of the list, the current node put
     * back after it; nothing is stored for a node not in the list
     * (FUN_00584700, FUN_00584070). derived name */
    void clearState(void *node)
    {
        const unsigned current = cursor.current;
        if (cursor.select(node)) {
            cursor.list->states[cursor.current] = 0;
            cursor.current = current;
        }
    }

    /* hands a node to the handler of its kind, when it has a kind and the
     * kind a handler; the table is read first (FUN_00583d20 reads it before
     * each of its two nodes is tested). derived name */
    void dispatch(Node583950 *node)
    {
        Handler583950 *table = handlers;
        if (node && node->kind) {
            Handler583950 handler = table[node->kind];
            if (handler)
                handler(this, node);
        }
    }

    /* hands a node to the handler of its kind, as dispatch() does, the
     * current index kept across the handler; the table is read after the
     * kind (FUN_00c10330: `mov rcx, [rbp-0x578]` after the kind's test, the
     * index read and stored back around the call). derived name */
    void dispatchKeepingCursor(Node583950 *node)
    {
        if (node && node->kind) {
            Handler583950 handler = handlers[node->kind];
            if (handler) {
                const unsigned current = cursor.current;
                handler(this, node);
                cursor.current = current;
            }
        }
    }

    /* hands a node to the handler of the kind of the node it holds at
     * +0x38, when that node has a kind and the kind a handler (FUN_00594c10:
     * the node itself is the handler's argument). derived name */
    void dispatchHeld(Node583950 *node)
    {
        Handler583950 *table = handlers;
        Node583950 *held = node->child38;
        if (held && held->kind) {
            Handler583950 handler = table[held->kind];
            if (handler)
                handler(this, node);
        }
    }

    /* +0x0: the four-character codes of the owner and of the owner it was
     * built from ('XFIT' and 'XAIT', FUN_00588200). derived names */
    unsigned code;
    unsigned parentCode; /* +0x4 */
    int unknown8;        /* +0x8: -1 when built */
    float
        timeStep; /* +0xc: the builder's; the time the ease of FUN_00c65ce0 and FUN_00590420 advances by (derived name) */
    void *unknown10; /* +0x10: 0 when built */
    void *unknown18; /* +0x18: the builder's */
    u8 unknown20[8];
    /* +0x28: the builder's; what FUN_00be3040 is told of with a clip's key
     * (0x5868db) and a clip's slot 9 is called with (0x586892) */
    Object016b9108 *unknown28;
    void *unknown30;         /* +0x30: 0 when built */
    NodeCursor583950 cursor; /* +0x38: the current index, the list at +0x40 */
    Handler583950 *handlers; /* +0x48, indexed by a node's kind */
    u8 unknown50[0x10];
    /* OPEN: the owner is 16-byte aligned, and the member that makes it so
     * lies in +0x50..+0xd8, which no code of the base shown so far touches:
     * the builders (FUN_005269a0's five owners, FUN_00c06790, FUN_00c020e0,
     * FUN_00c01cc0) store +0x48 and then +0xd8, and none of the 292 handlers
     * the tables of FUN_00525530, FUN_00be6da0, FUN_005269a0, FUN_00aec5d0,
     * FUN_005f2b90 and FUN_0058c760 hold reads or writes the owner between
     * them. The alignment itself is the bytes': `vmovaps [rbp-0x1c0]` at
     * 0xc01e98 (+0x100 of FUN_00c01cc0's owner), `vmovaps [rsp+0x4240]` at
     * 0x528251 and `vmovdqa [rsp+0x42a0]` at 0x527e53 (+0x100 and +0x160 of
     * FUN_005269a0's 'XAIT' owner at +0x4140), and the places FUN_00c06790
     * (-0x130 under its guard at -0x28) and FUN_0058c560 (8 bytes under its
     * guard) give their owners, which an 8-byte owner does not take
     * (measured: with these 16 bytes as u8, FUN_00c06790 and FUN_00c01cc0
     * are no longer equal). Its type and place are not traced; a 16-byte
     * aligned member at +0x60 stands for it. derived name */
    Float4A unknown60;
    u8 unknown70[0x68];
    int unknownd8; /* +0xd8: the state FUN_00583bb0 leaves */
    u8 unknowndc[0x14];
};

/* An owner whose handlers call through a device at +0xf0: the handlers of
 * the tables at +0x5a0 and +0x7a0 of FUN_00be6da0's and FUN_00525530's
 * object, of FUN_0058c760's and of FUN_00be6da0's (FUN_00583950 and its
 * siblings). derived name */
struct FrameOwner583950;

struct DeviceOwner583950 : Owner583950 {
    /* an owner of the given codes over a list, with its handlers and the
     * device (the 'XAER' owner FUN_00c06790 builds). derived name */
    DeviceOwner583950(unsigned code_, unsigned parentCode_, NodeList583950 *list, void *unknown18_,
                      Handler583950 *table, Object016b9108 *unknown28_, Device583950 *device_)
        : Owner583950(code_, parentCode_, list, unknown18_, table, unknown28_), device(device_)
    {
    }

    Device583950 *device; /* +0xf0 */
};

/* derived names: the 'XAER' owner: 0x100 bytes on the walker's stack (the
 * frames of FUN_00c06790 and FUN_00c06460, 16-byte aligned) */
struct ErOwner00c06790 : DeviceOwner583950 { /* derived name */

    /* an owner built from another to walk the given list with its
     * handlers and its device, in a unit of its own (er_owner583950.cpp;
     * derived name) */
    ErOwner00c06790(const DeviceOwner583950 &builder, NodeList583950 *list);
};

/* An owner that keeps the nodes it has handed on, each once: the handlers
 * of the tables at +0x17a0 and +0x1ba0 of FUN_00525530's object
 * (FUN_00595220, FUN_00590910 and their siblings: the list at +0xf8
 * searched, then appended to). derived name */
struct NodesOwner583950 : DeviceOwner583950 {
    Array05943280<void *> nodes; /* +0xf8 */
};

/* A node of kind 17, FlowAbs by its message (FUN_00c65c00, the handler of
 * the 'XFIT' owners' default table): its Name at +0xc, bit 0 of +0x28
 * writes the message, the children at +0x30 (FUN_00c65750, FUN_00c65330).
 * derived names */
struct ParentNode583950Kind17 {
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags; /* +0x28 */
    u8 unknown2c[4];
    Node583950 **children; /* +0x30 */
    unsigned count;        /* +0x38 */
};

/* A node of kind 18, FlowEase by its message (FUN_00c65ce0), with a list
 * of children at +0x50 (FUN_00c658e0, FUN_00c65490): the owner's value
 * eased from where it was to where it goes over a duration along a cubic
 * curve through (0, 0), the two control points and (1, 1); a jump larger
 * than the threshold starts a new ease. derived names */
struct ParentNode583950Kind18 {
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags; /* +0x28: bit 0 writes the message */
    unsigned flags;      /* +0x2c: bit 0 the first ease starts from the initial value */
    float initialValue;  /* +0x30 */
    float duration;      /* +0x34 */
    float threshold;     /* +0x38 */
    u8 unknown3c[4];
    float control[4];      /* +0x40: the two control points, x and y of each */
    Node583950 **children; /* +0x50 */
    unsigned count;        /* +0x58 */
};

/* The value a node of kind 18 keeps in the owner's list: the eased value,
 * where the ease starts and where it goes, and the time into it
 * (FUN_00c65ce0). derived names */
struct EaseValue583950 {
    u8 unknown0[4];
    float value;  /* +0x4 */
    float target; /* +0x8 */
    float source; /* +0xc */
    float time;   /* +0x10 */
};

/* A node of kind 19, FlowNormalize by its message (FUN_00c65ff0), with a
 * list of children at +0x30 (FUN_00c65a70, FUN_00c655f0). The executable
 * registers "FlowNormalize" (type record 0x5a8caf8, 0x58 bytes, parent
 * BhvNode): debugFlags at +0x28, the FlowPlug references at +0x30 and a
 * BhvNode reference at +0x48. derived name */
struct ParentNode583950Kind19 {
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags; /* +0x28: bit 0 writes the message */
    u8 unknown2c[4];
    Node583950 **children; /* +0x30 */
    unsigned count;        /* +0x38 */
    u8 unknown3c[0xc];
    /* +0x48: the node whose value the input is divided by (dispatched with
     * an 'XAQL' owner, FUN_00c65ff0). derived name */
    Node583950 *divisor;
};

/* A node of kind 31 with a list of children at +0x50 (FUN_00594920, FUN_00594a80)
 * and a value of the kind at +0x2c that FUN_00594c10 hands each child while
 * bit 0 of +0x28 is set. derived names */
struct ParentNode583950Kind31 {
    u8 unknown0[0x28];
    unsigned flags;   /* +0x28 */
    int kind;         /* +0x2c: 0 a float, 1 an int, 2 a vector */
    float floatValue; /* +0x30 */
    int intValue;     /* +0x34 */
    u8 unknown38[8];
    Float4A vector;        /* +0x40 */
    Node583950 **children; /* +0x50 */
    unsigned count;        /* +0x58 */
};

/* A node of kind 32 with a list of children at +0x80 (FUN_0058fa80).
 * derived name */
struct ParentNode583950Kind32 {
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x18];
    unsigned debugFlags; /* +0x28: bit 0 writes a message (FUN_0058fc10) */
    /* +0x2c: bit 0 the record takes the default first, bit 1 it is kept
     * at the minimum or above, bit 2 at the maximum or below */
    unsigned flags;
    int kind;              /* +0x30: 0 a float, 1 an int, 2 a vector */
    float floatDefault;    /* +0x34 */
    float floatMinimum;    /* +0x38 */
    float floatMaximum;    /* +0x3c */
    int intDefault;        /* +0x40 */
    int intMinimum;        /* +0x44 */
    int intMaximum;        /* +0x48 */
    Float4A vectorDefault; /* +0x50 */
    Float4A vectorMinimum; /* +0x60 */
    Float4A vectorMaximum; /* +0x70 */
    Node583950 **children; /* +0x80 */
    unsigned count;        /* +0x88 */
};

/* A node of kind 33 with a list of children at +0x40 (FUN_00596360, FUN_005964c0).
 * derived name */
struct ParentNode583950Kind33 {
    u8 unknown0[0x40];
    Node583950 **children; /* +0x40 */
    unsigned count;        /* +0x48 */
};

/* A node of kind 34 with a list of children at +0x78 (FUN_00595990, FUN_00595af0).
 * derived name */
struct ParentNode583950Kind34 {
    u8 unknown0[0x78];
    Node583950 **children; /* +0x78 */
    unsigned count;        /* +0x80 */
};

/* A node of kind 35 with a list of children at +0x88 (FUN_00595dc0, FUN_00595f20).
 * derived name */
struct ParentNode583950Kind35 {
    u8 unknown0[0x88];
    Node583950 **children; /* +0x88 */
    unsigned count;        /* +0x90 */
};

/* A node of kind 36 with a list of children at +0x78 (FUN_00595220, FUN_00595380).
 * derived name */
struct ParentNode583950Kind36 {
    u8 unknown0[0x78];
    Node583950 **children; /* +0x78 */
    unsigned count;        /* +0x80 */
};

/* A node of kind 37 with a list of children at +0x30 (FUN_00594d90, FUN_00594ef0).
 * derived name */
struct ParentNode583950Kind37 {
    u8 unknown0[0x30];
    Node583950 **children; /* +0x30 */
    unsigned count;        /* +0x38 */
};

/* A node of kind 38 with a list of children at +0x68 (FUN_00592f10).
 * derived name */
struct ParentNode583950Kind38 {
    u8 unknown0[0x30];
    int unknown30; /* +0x30: copied to its record (FUN_00592d90) */
    int unknown34; /* +0x34 */
    u8 unknown38[8];
    int unknown40[4]; /* +0x40: copied to its record */
    u8 unknown50[0x18];
    Node583950 **children; /* +0x68 */
    unsigned count;        /* +0x70 */
};

/* A node of kind 39 with a list of children at +0x48 (FUN_005935c0, FUN_00593720).
 * derived name */
struct ParentNode583950Kind39 {
    u8 unknown0[0x48];
    Node583950 **children; /* +0x48 */
    unsigned count;        /* +0x50 */
};

/* A node of kind 40 with a list of children at +0x58 (FUN_00593ca0).
 * derived name */
struct ParentNode583950Kind40 {
    u8 unknown0[0x58];
    Node583950 **children; /* +0x58 */
    unsigned count;        /* +0x60 */
};

/* A node of kind 41 with a list of children at +0x50 (FUN_00594260, FUN_005943c0).
 * derived name */
struct ParentNode583950Kind41 {
    u8 unknown0[0x50];
    Node583950 **children; /* +0x50 */
    unsigned count;        /* +0x58 */
};

/* A node of kind 42 with a list of children at +0x50 (FUN_005907b0, FUN_00590910).
 * derived name */
struct ParentNode583950Kind42 {
    u8 unknown0[0x50];
    Node583950 **children; /* +0x50 */
    unsigned count;        /* +0x58 */
};

/* A node of kind 43 with a list of children at +0x60 (FUN_00591c40, FUN_00591da0).
 * derived name */
struct ParentNode583950Kind43 {
    u8 unknown0[0x60];
    Node583950 **children; /* +0x60 */
    unsigned count;        /* +0x68 */
};

/* A node of kind 44 with a list of children at +0x38 (FUN_00590290).
 * derived name */
struct ParentNode583950Kind44 {
    u8 unknown0[0x38];
    Node583950 **children; /* +0x38 */
    unsigned count;        /* +0x40 */
};

/* The records the device returns for a node of kinds 32, 38, 40 and 44 (the
 * handlers of the table at +0x17a0, FUN_0058f910, FUN_00592d90,
 * FUN_00593b30 and FUN_00590130: each asks the device for its record's size
 * and fills what it returns). derived names */
struct Record583950Kind32 {
    int unknown0;
    float floatValue; /* +0x4 */
    int unknown8;
    int intValue; /* +0xc */
    u8 unknown10[0x10];
    Float4A vector; /* +0x20: (0, 0, 0, 1) when made */
};

struct Record583950Kind38 {
    int unknown0;
    int unknown4; /* +0x4 */
    int unknown8; /* +0x8 */
    int unknownc;
    int unknown10[4]; /* +0x10 */
};

struct Record583950Kind40 {
    Float4 unknown0;  /* +0x0 */
    Float4 unknown10; /* +0x10 */
    int unknown20;    /* +0x20 */
    u8 unknown24[0xc];
    Float4 unknown30; /* +0x30 */
};

/* The owner's value as it lies: sixteen aligned bytes that a handler saves
 * and gives back whole, each a copy through the handler's stack with
 * aligned moves (FUN_005938b0, 0x593a3b and 0x593a8b). derived name */
struct alignas(16) Value583950 {
    float lanes[4];
};

struct FrameOwnerBase583950;

/* An owner with a current value ('XFIT', built by FUN_00588200 from an
 * 'XAIT' owner's +0x158), as far as FUN_00c0e250 and FUN_00c0ec50 build it
 * from an 'XAIT' owner without the machine at +0x1b0: 0x120 bytes on their
 * stacks (the owner at -0x550 under the table at -0x430), where FUN_00588200
 * and FUN_005890d0 have 0x130 (-0x560). The handlers of the tables at +0x42a0 and +0x44a0
 * of FUN_00525530's object (the value at +0xf0 read by its type at +0x100:
 * 0 an int, 4 a float, 7 three floats, FUN_0058fc10). derived name */
struct ValueOwnerBase583950 : Owner583950 {
    /* an owner built from an 'XAIT' one, to walk its nodes with the given
     * handlers. derived name */
    inline ValueOwnerBase583950(const FrameOwnerBase583950 &builder, Handler583950 *table,
                                int depth);

    union {
        int intValue;
        float floatValue;
        Float4A vector;    /* a copy of it is one aligned 16-byte move (FUN_0058fc10) */
        Value583950 value; /* the whole of it, whatever its type (derived name) */
    }; /* +0xf0 */

    int valueType; /* +0x100 */
    u8 unknown104[4];
    void *unknown108;                /* +0x108: the 'XAIT' builder's +0x100 */
    Array05943280<Name> *unknown110; /* +0x110: the 'XAIT' builder's +0x120 */
    int unknown118;                  /* +0x118: 0 when built */
    int depth; /* +0x11c: the count the builder's node value keeps (derived name) */
};

/* The same owner with the two pointers of a builder that has the machine
 * (FUN_00588200, FUN_005890d0). derived name */
struct ValueOwner583950 : ValueOwnerBase583950 {
    /* an owner built from an 'XAIT' one, to walk its nodes with the given
     * handlers (FUN_00588200, FUN_005890d0). derived name */
    inline ValueOwner583950(const FrameOwner583950 &builder, Handler583950 *table, int depth);

    /* runs a node's conditions in the node's mode under an 'XAIT' owner
     * built back from this one, which lives for the run only: the node's
     * mode, conditions and their count are read after the owner is built
     * (0x5939f1, 0x59403c), and FUN_005938b0 keeps the value it saves
     * after the run in the owner's place on its stack (-0x210). Two
     * sites, FUN_005938b0 and FUN_00593e30, whose nodes hold the three at
     * different places. Defined below the 'XAIT' owner. derived name */
    template <class Node> inline int runConditions(const Node *node) const;

    void *unknown120;            /* +0x120: the 'XAIT' builder's +0x180 */
    Machine005888f0 *unknown128; /* +0x128: the 'XAIT' builder's +0x1b0 */
};

/* The handlers of the default table of the 'XFIT' owners (FUN_00525530
 * stores the same at +0x42a0 of its object). derived names */
int FUN_00c05e90(ValueOwner583950 *self, void *arg);
int FUN_00c65c00(ValueOwner583950 *self, void *arg);
int FUN_00c65ce0(ValueOwner583950 *self, void *arg);
int FUN_00c65ff0(ValueOwner583950 *self, void *arg);
int FUN_00c05d90(ValueOwner583950 *self, void *arg);
int FUN_00c05e10(ValueOwner583950 *self, void *arg);

/* A table of handlers by kind, cleared when made; the walk handlers make
 * one on their stack (FUN_00588200, FUN_005890d0: the stores the 16 bytes
 * at a time to it are unaligned, so it is not the bare array). derived name */
struct HandlerTable583950 {
    HandlerTable583950()
    {
        memset(handlers, 0, sizeof(handlers));
    }

    /* the default table of the 'XFIT' owners, used when the 'XAIT' owner
     * has none (derived name) */
    void setValueDefaults()
    {
        memset(handlers, 0, sizeof(handlers));
        handlers[17] = reinterpret_cast<Handler583950>(FUN_00c65c00);
        handlers[18] = reinterpret_cast<Handler583950>(FUN_00c65ce0);
        handlers[19] = reinterpret_cast<Handler583950>(FUN_00c65ff0);
        handlers[38] = reinterpret_cast<Handler583950>(FUN_00c05d90);
        handlers[39] = reinterpret_cast<Handler583950>(FUN_00c05e10);
        handlers[1] = reinterpret_cast<Handler583950>(FUN_00c05e90);
    }

    Handler583950 handlers[128];
};

/* An owner with the call frame and a second list ('XAIT', FUN_005269a0
 * builds it with -1.0f at +0xf0 and +0xf4 and -1 at +0xf8, its +0x100 a
 * pointer the 'XFIT' owners it builds keep at +0x108): the handlers of the
 * tables at +0x9a0 and +0xba0 of FUN_00525530's object (the frame
 * FUN_0059ab60 appends to), of the table FUN_005269a0 builds on its stack
 * (the copies between the two lists, FUN_005839e0) and of FUN_00aec5d0's and
 * FUN_005f2b90's. derived name */
/* The 'XAIT' owner as the handlers that walk below a node build it again on
 * their stack, 0x188 bytes (FUN_00c020e0, FUN_0058c560, FUN_00c01cc0): the
 * builder's codes, handlers and fields from +0xf0 to +0x188, each copied by
 * itself (the stores skip +0xfc and +0x174), over the list the node's value
 * names or the builder's; +0x188 is not set (the owner is 0x190 bytes on
 * those stacks). derived name */
struct FrameOwnerBase583950 : Owner583950 {
    /* an owner like the builder over another list and with another +0x100,
     * each the builder's where null; out of line in frame_owner583950.cpp,
     * inlined by the link (derived name) */
    FrameOwnerBase583950(const FrameOwnerBase583950 &builder, NodeList583950 *list,
                         void *unknown100_);

    /* an owner of the given codes over a list, with its handlers: -1.0f at
     * +0xf0 and +0xf4 and -1 at +0xf8, the rest cleared up to +0x188 but
     * for the frame at +0x110 and the four bytes at +0x174, which are left
     * as they lie (FUN_005938b0: the stores at 0x59394e to 0x593990).
     * derived name */
    FrameOwnerBase583950(unsigned code_, unsigned parentCode_, NodeList583950 *list,
                         void *unknown18_, Handler583950 *table, Object016b9108 *unknown28_)
        : Owner583950(code_, parentCode_, list, unknown18_, table, unknown28_), unknownf0(-1.0f),
          unknownf4(-1.0f), unknownf8(-1), unknown100(0), unknown108(0), table118(0), unknown120(0),
          unknown128(0), unknown130(0), unknown138(0), unknown140(0), unknown148(0), unknown150(0),
          valueHandlers(0), unknown160(0), unknown168(0), unknown170(0), unknown178(0),
          unknown180(0)
    {
    }

    float unknownf0; /* +0xf0 */
    float unknownf4; /* +0xf4: -1 when FUN_0059ab60 is done */
    int unknownf8;   /* +0xf8 */
    u8 unknownfc[4];
    void *unknown100; /* +0x100: kept by the 'XFIT' owners it builds at +0x108 */
    void *unknown108;
    CallFrame583950 *frame; /* +0x110 */
    /* +0x118: the table FUN_00c09c50 adds a walked node's name to */
    Table0135b360 *table118;
    Array05943280<Name> *unknown120; /* +0x120: the names FUN_00c10330 appends a walked node's to */
    void *unknown128;
    void *unknown130;
    void *unknown138;
    void *unknown140;
    void *unknown148;
    void *unknown150;
    /* +0x158: the handlers of the 'XFIT' owners it builds (the table at
     * +0x42a0 of FUN_00525530's object); when null, FUN_00588200 makes the
     * default table on its stack. derived name */
    Handler583950 *valueHandlers;
    void *unknown160;
    void *unknown168;
    int unknown170; /* +0x170 */
    u8 unknown174[4];
    void *unknown178;
    void *unknown180; /* +0x180 */
    /* +0x188: the list of the second cursor's nodes, which a node's ring is
     * copied into (FUN_00aeffb0: read, kept across the replay of the ring's
     * entries and stored back; each owner of the replay has its own here,
     * the list FUN_00c0e890 made for its entry, the one its cursor190 goes
     * over). Not set by the constructor. derived name */
    NodeList583950 *secondList;
};

/* An owner like the builder with a second cursor: 0x1a0 bytes on
 * FUN_00aeffb0's stack (the owner at -0x350, the array the loop before
 * fills at -0x1b0), the handlers that copy a node from the first list to
 * the second given one (FUN_00c03ee0). derived name */
struct SecondCursorOwner583950 : FrameOwnerBase583950 {
    /* an owner like the builder over another list, with a second list and
     * the cursor at +0x190 over it (FUN_00aeffb0's replay). derived name */
    SecondCursorOwner583950(const FrameOwnerBase583950 &builder, NodeList583950 *list,
                            NodeList583950 *second)
        : FrameOwnerBase583950(builder, list, 0), cursor190(second)
    {
        secondList = second;
    }

    /* +0x190: a second list of the same nodes with its own current index,
     * whose state byte FUN_00af09d0 and its three copies set from the
     * first's. derived name */
    NodeCursor583950 cursor190;
};

struct FrameOwner583950 : SecondCursorOwner583950 {
    u8 unknown1a0[0x10];
    Machine005888f0 *unknown1b0; /* +0x1b0 */
    u8 unknown1b8[0x20];
    /* +0x1d8: a flag the handler FUN_00589500 raises from its node's bit
     * while +0x1dc is set, then restores. derived names */
    int unknown1d8;
    int unknown1dc; /* +0x1dc */
};

static_assert(__builtin_offsetof(FrameOwnerBase583950, secondList) == 0x188,
              "FrameOwnerBase583950: FUN_00aeffb0's second list");
static_assert(sizeof(FrameOwnerBase583950) == 0x190,
              "FrameOwnerBase583950: 0x190 bytes on the walk handlers' stacks");
static_assert(sizeof(SecondCursorOwner583950) == 0x1a0,
              "SecondCursorOwner583950: 0x1a0 bytes on FUN_00aeffb0's stack");

inline ValueOwnerBase583950::ValueOwnerBase583950(const FrameOwnerBase583950 &builder,
                                                  Handler583950 *table, int depth_)
    : Owner583950(fourCharCode('X', 'F', 'I', 'T'), fourCharCode('X', 'A', 'I', 'T'),
                  builder.cursor.list, builder.unknown18, table, builder.unknown28),
      unknown118(0), depth(depth_)
{
    timeStep = builder.timeStep;
    unknown108 = builder.unknown100;
    unknown110 = builder.unknown120;
}

static_assert(sizeof(ValueOwnerBase583950) == 0x120,
              "ValueOwnerBase583950: 0x120 bytes on FUN_00c0e250's stack");

inline ValueOwner583950::ValueOwner583950(const FrameOwner583950 &builder, Handler583950 *table,
                                          int depth_)
    : ValueOwnerBase583950(builder, table, depth_)
{
    unknown120 = builder.unknown180;
    unknown128 = builder.unknown1b0;
}

/* The 'XAIT' owner a handler of an 'XFIT' owner builds back on its stack to
 * run a node's conditions (FUN_005938b0, FUN_00593e30: 0x1e0 bytes, the
 * owner at -0x210 under the guard at -0x30): the builder's list, handlers,
 * +0x18 and +0x28 and no parent code, the four pointers the 'XFIT' owner
 * keeps put back, and two (0, 0, 0, 1) vectors at +0x190 (one 32-byte copy
 * of the constant at 0x14e4420: the eight floats are the 17th to 24th
 * stores of the owner, after the base's). Where FUN_00aeffb0's owner has
 * its second cursor this one has the first vector. derived names */
struct XaitOwner583950 : FrameOwnerBase583950 {
    explicit XaitOwner583950(const ValueOwner583950 &builder)
        : FrameOwnerBase583950(fourCharCode('X', 'A', 'I', 'T'), 0, builder.cursor.list,
                               builder.unknown18, builder.handlers, builder.unknown28),
          unknown190(0.0f, 0.0f, 0.0f, 1.0f), unknown1a0(0.0f, 0.0f, 0.0f, 1.0f),
          unknown1b0(builder.unknown128)
    {
        unknown120 = builder.unknown110;
        unknown100 = builder.unknown108;
        unknown180 = builder.unknown120;
    }

    Float4A unknown190;          /* +0x190 */
    Float4A unknown1a0;          /* +0x1a0 */
    Machine005888f0 *unknown1b0; /* +0x1b0: the builder's +0x128 */
    u8 unknown1b8[0x28];
};

static_assert(sizeof(XaitOwner583950) == 0x1e0,
              "XaitOwner583950: 0x1e0 bytes on FUN_005938b0's stack");

template <class Node> inline int ValueOwner583950::runConditions(const Node *node) const
{
    XaitOwner583950 owner(*this);
    return owner.runChildren(node->mode, node->conditions, node->conditionCount);
}

/* The owner FUN_00c65ff0 builds on its stack ('XAQL', 0x4c514158 at
 * 0xc66074) from an 'XFIT' one, the builder's list, +0x18 and +0x28 and no
 * parent code, whose table holds FUN_00e03100 at kind 39 and FUN_00e034e0
 * at kind 40 (0xc66040): a stack of sixteen floats at +0xf0, the index of
 * its top at +0x130 (-1 when empty, 0xc660e2). A pop of an empty stack
 * gives 0; a push past the sixteenth is dropped. derived names */
struct QlOwner00e03100 : Owner583950 {
    QlOwner00e03100(const ValueOwner583950 &builder, Handler583950 *table)
        : Owner583950(fourCharCode('X', 'A', 'Q', 'L'), 0, builder.cursor.list, builder.unknown18,
                      table, builder.unknown28),
          top(-1)
    {
    }

    float pop()
    {
        float value = 0.0f;
        if (top >= 0) {
            value = values[top];
            --top;
        }
        return value;
    }

    void push(float value)
    {
        if (top < 15)
            values[++top] = value;
    }

    float values[16]; /* +0xf0 */
    int top;          /* +0x130 */
};

#endif
