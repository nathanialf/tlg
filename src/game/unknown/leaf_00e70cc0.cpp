/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_simd.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the GUI (leaf_00e71080.cpp's Gui00c67ff0) FUN_00c67c10
 * appends an entry to (0x90 bytes: a name at +0x80 assigned from the first
 * argument, counted references at +0x48 and +0x50 set from the two
 * objects); not traced further */
class Gui00c67ff0; /* derived name */

void FUN_00c67c10(Gui00c67ff0 *list, const Name &name, Object016b9108 *first,
                  Object016b9108 *second, const Float4A &third,
                  const Float4A &fourth); /* derived name */

/* derived names: the record at +0x38 of the object the pointer at 0x5938c40
 * holds, its node at +0x30 the default; the object's lists from +0x78, one
 * chosen by the index at +0x90 */
struct Member05938c40_38 { /* derived name */
    u8 unknown0[0x30];
    Object016b85e0 *unknown30; /* +0x30 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x38];
    Member05938c40_38 *unknown38; /* +0x38 */
    u8 unknown40[0x38];
    Gui00c67ff0 *lists[3]; /* +0x78: the extent not traced */
    unsigned current;      /* +0x90 */
};

extern Object05938c40 *D_5938c40;

/* derived name: appends a node twice, with an empty name and two zero
 * vectors, to the current list */
static void append(Object016b85e0 *node)
{
    FUN_00c67c10(D_5938c40->lists[D_5938c40->current], Name(), node, node,
                 Float4A(0.0f, 0.0f, 0.0f, 0.0f), Float4A(0.0f, 0.0f, 0.0f, 0.0f));
}

/* derived name: a script function: appends the node its first argument
 * names when this thread may use it, else the default node; returns no
 * values */
// NONMATCHING: the thread's flag: here its address is computed before the
// node's flag 4 is tested and the byte tested in place (`test byte [rax],
// 1; jne`); the base tests flag 4 first, then `mov al, [rax]; and al, 1;
// je` to the default node, with the node's own call laid out first.
int FUN_00e70cc0(lua_State *state) /* derived name */
{
    HashedString string;
    FUN_00e81bd0(&string, state, 1);
    Name name(string);
    Object016b85e0 *node = static_cast<Object016b85e0 *>(D_17ac870[name.index].record18);
    if (node && isUsable(node))
        append(node);
    else
        append(D_5938c40->unknown38->unknown30);
    return 0;
}

/* derived names: the reader of one argument of the frame (as
 * tlg_game_command003e4440.h's, whose game record this file types
 * otherwise) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_, int argument = 0)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index = argument - (int)((unsigned long)((char *)state_->top - (char *)state_->base) /
                                 sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

extern Type00503fb0 *D_5989e80; /* derived name: the nodes' type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8edb0(ArgumentReader00c8c290 *reader, Float4A *vector);         /* derived name */

/* derived name: a script function: appends to the current list an entry
 * named by its first argument, of its second and third arguments when they
 * are nodes of the type D_5989e80 points to (else null), and its fourth
 * and fifth read as vectors; returns no values */
// NONMATCHING: 137/151, 662 bytes against 659 in a mini with func_00503fb0.cpp (round 1587B): the
// casts are the base's; left the frame (the base puts the string at -0xb8 and the name at -0xa8,
// this build the string at -0xb0 and the name at -0xb8) and the name's release reading the index
// twice (`mov eax` then `mov edi`, the base once into edi). A cast helper (cookbook 16862) gives
// the same bytes (one compile).
// Round 1778D (one compile, a measurement, taken back): the name initialised from a HashedString temporary
// filled by FUN_00e81bd0 gives the base's frame (string -0xb8, name -0xa8): 143/151 in the same mini,
// 662 bytes for 659; left only the release at the end (instruction 127: the base `mov edi, [rbp-0xa8];
// test rdi, rdi; mov rax, rdi; ... shl rax, 5`, the build `mov eax`, the shift, then `mov edi` again).
// The form needs FUN_00e81bd0 declared as HashedString's constructor (the shared header): not made here.
int FUN_00e70a20(lua_State *state) /* derived name */
{
    HashedString string;
    FUN_00e81bd0(&string, state, 1);
    Name name(string);
    Object016b9108 *first = 0;
    ArgumentReader00c8c290 firstReader(state, 1);
    FUN_00c8c290(&firstReader, &first);
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 secondReader(state, 2);
    FUN_00c8c290(&secondReader, &second);
    Float4A third;
    ArgumentReader00c8c290 thirdReader(state, 3);
    FUN_00c8edb0(&thirdReader, &third);
    Float4A fourth;
    ArgumentReader00c8c290 fourthReader(state, 4);
    FUN_00c8edb0(&fourthReader, &fourth);
    FUN_00c67c10(D_5938c40->lists[D_5938c40->current], name,
                 first && first->isKindOf(D_5989e80) ? static_cast<Object016b85e0 *>(first) : 0,
                 second && second->isKindOf(D_5989e80) ? static_cast<Object016b85e0 *>(second) : 0,
                 third, fourth);
    return 0;
}
