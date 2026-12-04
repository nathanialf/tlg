/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

struct Registry00c1c9f0;

/* derived names: an object a registry's arrays hold by counted reference,
 * which keeps the registry at +0x10 (FUN_00c1a320 and FUN_00c1a850 pass it
 * with the pointer they read there, `mov rdi, [rsi+0x10]` at 0xc1a46b); its
 * other fields are not traced */
struct Member00c1c9f0 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x4];
    Registry00c1c9f0 *registry; /* +0x10 */
};

/* derived names: an entry of the registry's buckets: the hash and the name
 * of NameTable's entries (tlg_game_nametable.h), the array of the members
 * filed under the name at +0x10 (held by pointer) and the next at +0x18 */
struct Entry00c1c9f0 { /* derived name */
    u32 hash;
    Name name;
    u8 unknown8[0x8];
    Array05943280<Ref00503fb0<Member00c1c9f0>> *members; /* +0x10 */
    Entry00c1c9f0 *next;                                 /* +0x18 */
};

/* derived names: 128 buckets from +0x8 (`mov r13, [rax+rcx*8+8]`, the
 * index up to 0x80 at 0xc1cbd7); what is at +0x0 is not traced */
struct Registry00c1c9f0 { /* derived name */
    u8 unknown0[0x8];
    Entry00c1c9f0 *buckets[0x80]; /* +0x8 */
};

/* derived names: the member taken out of every array of the registry that
 * holds it (looked up with a temporary reference), its registry cleared
 * where it is found */
// NONMATCHING: 205 against 140 instructions; the build unswitches the temporary Ref's null test out
// of both loops, the base keeps it inside, and the loop entry differs.
void FUN_00c1c9f0(Registry00c1c9f0 *self, Member00c1c9f0 *member) /* derived name */
{
    for (unsigned i = 0; i < 0x80; ++i)
        for (Entry00c1c9f0 *entry = self->buckets[i]; entry; entry = entry->next) {
            Array05943280<Ref00503fb0<Member00c1c9f0>> *members = entry->members;
            const int index = members->indexOf(Ref00503fb0<Member00c1c9f0>(member));
            if (index >= 0) {
                member->registry = 0;
                members->removeAt(index);
            }
        }
}
