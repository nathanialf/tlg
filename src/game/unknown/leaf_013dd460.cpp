/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a record of four counted references and an int, made by
 * FUN_00fa2550 and FUN_012366d0 (their bodies not traced) */
struct Record013dd460 /* derived name */
{
    Record013dd460(const AtomicRef0045c470<Object016b9108> &first,
                   const AtomicRef0045c470<Object016b9108> &second,
                   const AtomicRef0045c470<Object016b9108> &third,
                   const AtomicRef0045c470<Object016b9108> &fourth);

    AtomicRef0045c470<Object016b9108> held0;  /* +0x0 */
    AtomicRef0045c470<Object016b9108> held8;  /* +0x8 */
    AtomicRef0045c470<Object016b9108> held10; /* +0x10 */
    AtomicRef0045c470<Object016b9108> held18; /* +0x18 */
    int unknown20;                            /* +0x20: 0 from the constructor */
};

// NONMATCHING: equal but for the register allocation: the base keeps the fourth argument in r14 from the entry and
// spills the first release's count address, the build spills the fourth argument (r8) around each release.
/* derived name: the four references taken, each by an exchange into the
 * empty member */
Record013dd460::Record013dd460(const AtomicRef0045c470<Object016b9108> &first,
                               const AtomicRef0045c470<Object016b9108> &second,
                               const AtomicRef0045c470<Object016b9108> &third,
                               const AtomicRef0045c470<Object016b9108> &fourth)
    : unknown20(0)
{
    held0 = first;
    held8 = second;
    held10 = third;
    held18 = fourth;
}
