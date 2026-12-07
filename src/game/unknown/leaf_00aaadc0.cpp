/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

/* derived names: an entry of an instruction table of the interest system
 * (16 buckets, its next at +0x30): the three ints at +0x20 to +0x28, the
 * first two cleared when the third is set */
struct Instruction00aaadc0 { /* derived name */
    u32 hash;                /* +0x0 */
    Name name;               /* +0x4 */
    u8 unknown8[0x18];
    int unknown20;             /* +0x20 */
    int unknown24;             /* +0x24 */
    int unknown28;             /* +0x28 */
    Instruction00aaadc0 *next; /* +0x30 */
};

/* derived names: an entry of a level's table (64 buckets): the name of an
 * object and the table of its instructions */
struct Interest00aaadc0 {                             /* derived name */
    u32 hash;                                         /* +0x0 */
    Name name;                                        /* +0x4 */
    NameTable<Instruction00aaadc0, 16> *instructions; /* +0x8 */
    Interest00aaadc0 *next;                           /* +0x10 */
};

typedef NameTable<Interest00aaadc0, 64> Interests00aaadc0; /* derived name */

/* derived names: the object at +0x138 of an object of D_5829020's type
 * (leaf_00aae230.cpp): a table for each of two levels, 0x220 bytes apart */
struct System00aae230 { /* derived name */
    u8 unknown0[0x1988];
    Interests00aaadc0 level0; /* +0x1988 */
    Interests00aaadc0 level1; /* +0x1ba8 */
};

extern Type00503fb0 *D_582a300; /* derived name: the class asked for (tlg_game_links00aabe40.h) */

/* derived name: every instruction of every object of the level's table
 * whose name names a usable object of D_582a300's type (or one derived from
 * it) has its two ints at +0x20 and +0x24 cleared when its int at +0x28 is
 * set (the script function Ai2InterestSystem_ResetAllInstructionLevel,
 * FUN_00aae230, calls it for levels 0 and 1). The names are walked through
 * one Name each, assigned per entry. */
// NONMATCHING: in a probe with func_00503fb0.cpp and leaf_0139e0d0.cpp 679 bytes for 697: the first
// search of the buckets is leaf_008edad0.cpp's open residual (the base walks them with a pointer,
// `mov rax, rdi; ... mov r13, [rax]; add rax, 8`, from an entry of 0 tested after the loop; the build
// indexes the table and leaves on `ja` to the end), the frame 0x18 for 0x28 with it
void FUN_00aaadc0(System00aae230 *system, int level)
{
    Interests00aaadc0 &interests = level == 0 ? system->level0 : system->level1;
    Interests00aaadc0::Iterator it(interests);
    Name name;
    while (Interest00aaadc0 *interest = it.next()) {
        name = interest->name;
        if (findNamed<Object016b9108>(name, D_582a300)) {
            NameTable<Instruction00aaadc0, 16>::Iterator each(*interest->instructions);
            Name instructionName;
            while (Instruction00aaadc0 *instruction = each.next()) {
                instructionName = instruction->name;
                if (instruction->unknown28) {
                    instruction->unknown20 = 0;
                    instruction->unknown24 = 0;
                }
            }
        }
    }
}
