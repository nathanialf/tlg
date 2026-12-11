/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: where a text first holds another, -1 when it does not */
static inline int find(const String01331840 &text, const char *other)
{
    const char *found = strstr(text.text, other);
    return found ? found - text.text : -1;
}

/* derived name: a text cut to at most `length` characters */
static inline void truncate(String01331840 &text, unsigned length)
{
    text.length = (unsigned)text.length < length ? (unsigned)text.length : length;
    text.text[(unsigned)text.length] = 0;
}

/* derived name: the 32-bit FNV-1a hash of `length` characters, each signed */
static inline u32 hashOf(const char *text, u32 length)
{
    u32 hash = 0x811c9dc5;
    for (; length != 0; --length)
        hash = (hash ^ *text++) * 0x1000193;
    return hash;
}

/* derived names: a name made for an object and a number: the object's own
 * name up to its "_#", then "_#" and the eight hexadecimal digits of the
 * 32-bit FNV-1a hash of the number, the game's name at +0x160, its int at
 * +0x15c and the object's address written out. FUN_00cb8ac0 makes one on
 * its frame (0xcb8ae4) and reads it as a name. */
// NONMATCHING: 95/96 single-unit: all equal but the result's address returned (`mov rax, r14` before the epilogue, which
// the base does not have). Round 1713E (one diagnostic: the unit's linked IR with `sret` taken off the result and its
// `noalias` kept, through the code generator alone: every instruction the base's): the base's function is a Name
// returned by value whose `sret` the link replaced by `noalias` (ArgumentPromotion.cpp:248-261 of 3.7.1), which it
// does only for a function with local linkage whose every use is a direct call (:209, :232). Round 1717E: its one
// caller FUN_00cb8ac0 is written below (the only call in the base's text is 0xcb8af5), and with `static` here the
// inliner takes this body into it (InlineCost.cpp:1114, a local function with one use: FUN_00cb8ac0 927 bytes for
// 648, this function gone), where the base keeps the call. So the base's function is local AND refused by the
// inliner with one direct caller: the never-inline question (held for the maintainer); it is left external here so
// that both bodies stay measurable.
Name FUN_00cbabf0(const Object016b9108 *object, int number) /* derived name */
{
    String01331840 text;
    FUN_01331840(&text, "%s", object->name.string());
    const int mark = find(text, "_#");
    if (mark >= 0)
        truncate(text, mark);
    String01331840 key;
    FUN_01331840(&key, "%d%s%d%p", number, D_5938c40->unknown160.string(), D_5938c40->unknown15c,
                 object);
    FUN_01346a00(&text, "_#%08x", hashOf(key.text, key.length));
    return Name(text);
}

void FUN_00cb8d50(const Type00503fb0 *type, int unknown1, Object016b9108 *object,
                  Object016b9108 *source, int serial, int unknown5,
                  int unknown6); /* derived name */
void FUN_00cba350(Type00503fb0 *type, Object016b9108 *source,
                  Object016b9108 *made); /* derived name */

/* derived name: what an object made from another takes from it: its second name (the
 * source's own name when it has no second one) unless the type's flag 0x10 is set, and
 * flag 1, set as the source's or its type's is */
static inline void inherit(const Type00503fb0 *type, Object016b9108 *made,
                           const Object016b9108 *source)
{
    if (!(type->flags & 0x10))
        made->name10 = source->name10.index != 0 ? source->name10 : source->name;
    bool fixed = true;
    if (!(source->flags16 & 1) && source->type)
        fixed = source->type->flags & 1;
    made->flags16 = (made->flags16 & ~1) | fixed;
}

/* derived names: the object made from a source under the name FUN_00cbabf0 builds for it
 * and a number: the object that name already names takes the source's second name and
 * flag; else one is made of the type (FUN_00cbc5a0, mode 1), takes them, is filled from
 * the source (FUN_00cb8d50, between the source's slots 3 and 4) unless the type's flag 1
 * is set, the type's listeners are told (FUN_00cba350) and its flag 2 is set. Null when
 * none can be made. */
// NONMATCHING: 633 bytes for 648 single-unit, 647 in a mini with leaf_00cbc5a0.cpp (a draft) and func_00cbb000.cpp
// (33/176; round 1717E, 4 compiles): every block is the base's (the lookup, the made object's name and flag on both
// paths, the fill between the source's slots 3 and 4, the listeners, flag 2, the name's release). Left: (1) the null
// result of FUN_00cbc5a0 is a block of its own in the base (`xor ebx, ebx; jmp` at 0xcb8b92, the made object in rbx
// on both paths), here the result is zeroed before the test; (2) the base keeps the name's index in r15d from its
// first load (0xcb8afa) across FUN_00cbc5a0 and every later call to the release (0xcb8cee), reads it again only after
// the found path (0xcb8c17) and shifts it again at the release; here the shifted index is kept and the index spilled;
// (3) the registers: the base assigns rbx to the made object, then r14 the source, r15 the index, r12 the type, r13
// the number, and spills the second argument at the entry (0xcb8ade); here the number takes rbx; (4) the flag's `or`
// is tied to the flags word in the base (`or ecx, eax`, 0xcb8c11), to the bit here. (2) needs FUN_00cbc5a0's body
// (what the link infers of its name argument), a draft; and FUN_00cbabf0's call above.
Object016b9108 *FUN_00cb8ac0(Type00503fb0 *type, int unknown1, Object016b9108 *source,
                             int serial) /* derived name */
{
    const Name name = FUN_00cbabf0(source, serial);
    Object016b9108 *made = usableNamed(name);
    if (!made) {
        made = FUN_00cbc5a0(D_5945a38, type, name, 1);
        if (made) {
            inherit(type, made, source);
            if (!(type->flags & 1)) {
                source->slot3();
                FUN_00cb8d50(type, unknown1, source, made, serial, 0, 0);
                source->slot4();
            }
            FUN_00cba350(type, source, made);
            made->flags16 |= 2;
        }
    } else {
        inherit(type, made, source);
    }
    return made;
}
