/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_game_object058325c8.h"
#include "tlg_game_values0052c500.h"
#include "tlg_libc.h"

/* derived names: three functions on the file's own flag at 0x583262c (direct
 * RIP-relative accesses: internal linkage, docs/DECISIONS.md D17), which
 * FUN_00b127e0 also clears (0xb1296b). FUN_00b10ec0 stores the addresses of
 * FUN_00b108b0 and FUN_00b108c0 (lea at 0xb11f47 and 0xb11f64) and of
 * FUN_00b108d0 (lea at 0xb12037, stored at 0x5832398) into its records; none
 * of the three reads the guide. */
static bool D_583262c;

void clearFlag583262c()
{
    D_583262c = false;
}

void Guide00b10ec0::FUN_00b108b0() /* derived name */
{
    D_583262c = true;
}

void Guide00b10ec0::FUN_00b108c0() /* derived name */
{
    clearFlag583262c();
}

bool Guide00b10ec0::FUN_00b108d0() /* derived name */
{
    return D_583262c;
}

/* derived names: the value table at 0x58325d0 (tlg_game_values0052c500.h)
 * and the two names FUN_00b108e0 looks up in it */
extern Values0052c500 *D_58325d0;
extern const char D_15aba00[18];
extern const char D_15ab9ea[10];

extern bool D_58325e8; /* derived name: whether the guide catches no object (leaf_00875da0.cpp) */
extern const char D_15ab9c5[8];
extern const char D_15ab9cd[9];
extern const char D_15ab9d6[20];

/* derived names: a condition (no caller calls it directly; not traced to
 * its registration): with the word at +0x20a0 of the object at 0x58325c8
 * set, none of its bits at +0x20a4 but 0 to 2, 6 and 7, the flag at
 * 0x58325e8 clear and the word at +0x54c of the object at 0x58325c0 zero;
 * then, with the word at +0x1050 set, by the state at +0x67c of the object
 * at 0x58325d8: never in 5, always in 15, in 19 when the name at +0x20c of
 * the object at 0x58325c0 holds "_carry_" or "_ladder_", otherwise when the
 * object at 0x58325e0 holds nothing at +0x1e00 and the three values at
 * +0x20f8 are in their ranges; with it clear and the word at +0x2520 set,
 * always in state 21 and in 20 when the table at 0x58325d0 holds a value
 * that is not zero for its first static name in the scope of the second
 * (as FUN_00b108e0 asks it) */
// NONMATCHING: 661 bytes for 653 single-unit, 92/145 (round 1703E, 1 compile; was 668, 72/151): every
// no falls out of the tests to ONE last `return false;` and each yes is a `return true;` inside: the
// base's one `xor eax, eax` block (0xb104f1) is this build's now, every failure jumps to it, and the
// tests are in the base's order (state 5 first). Left: the yes. The base makes the 1 at each yes site
// in al (`mov al, 1; jmp` in a block of its own at 0xb1034f that state 15 and the first strstr reach,
// again after the second strstr, `mov al, 1` before state 21's compare, `mov al, 1; jb` at 0xb104ed);
// here the 1 is made once before state 15's compare in bl and held across the strstr calls (the 1s
// are inputs of one phi and MachineCSE joins them into the first, FUN_00deb490's residue), so the
// guard's address moves to r15. Rounds 1347C and 1352C (3 compiles): a switch, the if chain and every
// test as its own early return gave 668 and 683 bytes with `xor eax, eax` ahead of each compare.
bool Guide00b10ec0::FUN_00b10280() /* derived name */
{
    const Object058325c8 *object = D_58325c8;
    if (object->unknown20a0 != 0 && (object->unknown20a4 & ~0xc7) == 0 && !D_58325e8 &&
        D_58325c0->unknown54c == 0) {
        if (object->unknown1050 != 0) {
            const int state = D_58325d8->unknown67c;
            if (state != 5) {
                if (state == 15)
                    return true;
                if (state == 19) {
                    const char *name = D_58325c0->name20c.string();
                    if (strstr(name, D_15ab9c5) || strstr(name, D_15ab9cd))
                        return true;
                } else if (!D_58325e0->unknown1e00) {
                    if (object->unknown20f8 > -0.1f && object->unknown20f8 < 1.0f &&
                        object->unknown2100 > -0.1f && object->unknown2100 < 1.0f &&
                        object->unknown2104 > -45.0f && object->unknown2104 < 45.0f)
                        return true;
                }
            }
        } else if (object->unknown2520 != 0) {
            switch (D_58325d8->unknown67c) {
            case 21:
                return true;
            case 20: {
                const Values0052c500 *values = D_58325d0;
                static Name D_58325f8(D_15ab9d6, false);
                static Name D_5832608(D_15ab9ea, false);
                int found, value;
                FUN_0052c500(values, D_58325f8, D_5832608.index, &found, &value);
                return found && value;
            }
            }
        }
    }
    return false;
}

/* derived names: a condition FUN_00b10ec0 registers: with the word at
 * +0x20a0 of the object at 0x58325c8 set, whether the table at 0x58325d0
 * holds a value for its first static name in the scope of the second and
 * the value is not zero (FUN_0052c500); the table's pointer is read before
 * the names are made */
bool Guide00b10ec0::FUN_00b108e0() /* derived name */
{
    if (D_58325c8->unknown20a0 == 0)
        return false;
    const Values0052c500 *values = D_58325d0;
    static Name D_5832638(D_15aba00, false);
    static Name D_5832648(D_15ab9ea, false);
    int found, value;
    FUN_0052c500(values, D_5832638, D_5832648.index, &found, &value);
    return found && value;
}

/* derived names: two conditions FUN_00b10ec0 registers in its table, each
 * with a test-and-clear and a clear of its own beside it (the lea at
 * 0xb1218f, 0xb12196 and 0xb121b7; 0xb12278, 0xb1227f and 0xb1229c), and the
 * flags they share, which only these and FUN_00b127e0's clears (0xb12972 to
 * 0xb12987) touch: the program stores only 0 and 1 to them, so GlobalOpt
 * shrinks each to a bool (`movzx eax, byte; and eax, 1; cmp eax, 1`). Each
 * condition looks a name up in the names at +0x28f8 of the object at
 * 0x58325c8; the names are statics of the functions, interned once (as a
 * copy: the last argument of FUN_013baad0 0), each 8 bytes above its
 * guard. The states compared and the names' meaning are not traced. */
static bool D_583265c; /* derived name: FUN_00b10a30's name was seen in state 5 */
static bool D_583266c; /* derived name: FUN_00b10a30's second name was seen */
static bool D_583266d; /* derived name: FUN_00b10c20's state 3 was seen */
static bool D_583267c; /* derived name: FUN_00b10c20's name was seen */

extern const char D_15aba12[12];
extern const char D_15aba1e[19];
extern const char D_15aba31[15];

/* derived names: in state 5 (+0x67c of the object at 0x58325d8), whether the
 * name at 0x15aba12 is among the names and the int at +0x18a4 is set, which
 * marks it seen; out of it, once it was seen, whether the name at 0x15aba1e
 * is among them (the mark cleared either way) */
bool Guide00b10ec0::FUN_00b10a30() /* derived name */
{
    if (D_58325d8->unknown67c == 5) {
        const Object058325c8 *object = D_58325c8;
        static Name D_5832658(D_15aba12, false);
        if (object->names28f8.contains(D_5832658) && D_58325c8->unknown18a4 != 0) {
            D_583265c = true;
            return true;
        }
        return false;
    }
    if (!D_583265c)
        return false;
    const Object058325c8 *object = D_58325c8;
    D_583265c = false;
    static Name D_5832668(D_15aba1e, false);
    if (object->names28f8.contains(D_5832668)) {
        D_583266c = true;
        return true;
    }
    return false;
}

bool Guide00b10ec0::FUN_00b10bf0() /* derived name */
{
    if (D_583266c) {
        D_583266c = false;
        return true;
    }
    return false;
}

void clearFlags583265c()
{
    D_583265c = false;
    D_583266c = false;
}

void Guide00b10ec0::FUN_00b10c10() /* derived name */
{
    clearFlags583265c();
}

/* derived names: in state 3 (+0x1c18 of the object at 0x58325d8) true, which
 * marks it seen; out of it, once it was seen, whether the name at 0x15aba31
 * is among the names (the mark cleared either way) */
bool Guide00b10ec0::FUN_00b10c20() /* derived name */
{
    if (D_58325d8->unknown1c18 == 3) {
        D_583266d = true;
        return true;
    }
    if (!D_583266d)
        return false;
    const Object058325c8 *object = D_58325c8;
    D_583266d = false;
    static Name D_5832678(D_15aba31, false);
    if (object->names28f8.contains(D_5832678)) {
        D_583267c = true;
        return true;
    }
    return false;
}

bool Guide00b10ec0::FUN_00b10d20() /* derived name */
{
    if (D_583267c) {
        D_583267c = false;
        return true;
    }
    return false;
}

void clearFlags583266d()
{
    D_583266d = false;
    D_583267c = false;
}

void Guide00b10ec0::FUN_00b10d40() /* derived name */
{
    clearFlags583266d();
}
