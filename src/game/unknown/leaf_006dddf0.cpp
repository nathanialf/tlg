/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"

/* derived names: an entry of the table of 32 buckets at +0x2868 of
 * FUN_006d9db0's object: a value by name (FUN_006ddc30 sets one, the hash
 * masked with 0x1f and the value stored at +0x8) */
struct Entry006ddc30 {   /* derived name */
    u32 hash;            /* +0x0 */
    Name name;           /* +0x4 */
    float value;         /* +0x8 */
    Entry006ddc30 *next; /* +0x10 */
};

typedef NameTable<Entry006ddc30, 32> Table006ddc30; /* derived name */

/* derived names: what FUN_006d9db0 hands it on its frame: the table's
 * address and a float (`mov [rbp-0x50], r14; vmovss [rbp-0x48], xmm1` at
 * 0x6da690), the float not read here */
struct Values006dddf0 {   /* derived name */
    Table006ddc30 *table; /* +0x0 */
    float unknown8;       /* +0x8 */
};

/* derived names: every value of the table that is not above zero is
 * negated, every value above zero (or not a number) is taken out by its
 * name (the name copied first, the table read again for each removal) */
// NONMATCHING: 523 bytes against 538, every block in the base's order; the iterator's first walk
// of the buckets (its constructor) comes out indexed (`mov eax, ebx; mov r13, [rsi+rax*8]`)
// where the base walks a pointer from the table (`mov rax, r8; ... add rax, 8`, LSR's other
// formula, as the walk in next() has in both) and clears the entry first (`xor r13d, r13d`);
// then registers only (the entry and its predecessor r14/r15 swapped, the name table's address
// r8 against rsi)
void FUN_006dddf0(Values006dddf0 *self) /* derived name */
{
    Table006ddc30::Iterator it(*self->table);
    Name name;
    while (Entry006ddc30 *entry = it.next()) {
        name = entry->name;
        if (entry->value <= 0.0f)
            entry->value = -entry->value;
        else
            self->table->remove(name.index);
    }
}
