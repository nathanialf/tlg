/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af2d8.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016cc298.h"
#include "tlg_game_object016cc340.h"

void FUN_0087a660(Object016cc378 *entry,
                  const Vec2 *position);  /* derived name; leaf_0087aab0.cpp */
void FUN_0087aab0(Object016cc378 *entry); /* derived name; leaf_0087aab0.cpp */

/* derived name: the opening credit a reference of MenuManagerSetting's
 * arrays holds (the arrays hold the root class: see Object016cc340) */
static inline Object016cc298 *creditOf(const Ref00503fb0<Object016b9108> &reference)
{
    return static_cast<Object016cc298 *>(reference.get());
}

/* derived names: slot 18 of the vtable at 0x16af2d8 (MenuManager): the
 * entries of the state's case placed again: (1) the first group's, each at
 * its item's position (FUN_0087aab0); (2) the second group's entries given
 * the opening credits that name an entity, in turn: the credit's state
 * name and play time copied in, the entry placed at the credit's position
 * (a list of named references made and dropped around it, empty); (3) to
 * (5) the entries of the two records and of the elements at +0x178, each
 * at its item's position */
// NONMATCHING: the base calls the list's destructor (0x13730a0); with `extern template
// Array05943280<Entry013730a0>::~Array05943280();` here the call is made (47/159), but this unit then
// calls the D2 and the row FUN_013730a0 (its D1) becomes a jump to it in the module: held in
// scratch-archive/c1614/held/ until the row is re-pointed to the D2. As it stands the empty list is
// dropped (fewer instructions). With the call: every
// instruction's form the base's but the registers of case 2: the base keeps the menu in r12, the
// credits' count in rbx and the credit pointer in rsi (spilled around the name's release), this
// build the menu in r14 and the credit in rbx with the count spilled (greedy's choice; the 34
// bytes are r12's SIB bytes)
void FUN_00882f30(Object016af2d8 *self) /* derived name */
{
    switch (self->unknown20c) {
    case 1:
        for (unsigned i = 0; i < self->groupa0.entries.size(); ++i)
            FUN_0087aab0(&self->groupa0.entries.at(i).unknown10);
        break;
    case 2: {
        Array01343a80<Entry013730a0> list;
        unsigned next = 0;
        for (Ref00503fb0<Object016b9108> &reference :
             self->MenuManagerSetting.get()->openingCredits40) {
            if (creditOf(reference)->creditEntityName.index == 0)
                continue;
            if (next >= self->groupc0.entries.size())
                break;
            self->groupc0.entries.at(next).name0 = creditOf(reference)->startDemoStateName;
            self->groupc0.entries.at(next).playTime4 = creditOf(reference)->startDemoPlayTime;
            Vec2 position = creditOf(reference)->pos;
            FUN_0087a660(&self->groupc0.entries.at(next).unknown10, &position);
            ++next;
        }
        break;
    }
    case 3:
        for (unsigned i = 0; i < self->recorde0.elements.size(); ++i)
            FUN_0087aab0(&self->recorde0.elements.at(i));
        break;
    case 4:
        for (unsigned i = 0; i < self->record110.elements.size(); ++i)
            FUN_0087aab0(&self->record110.elements.at(i));
        break;
    case 5:
        for (unsigned i = 0; i < self->elements178.elements.size(); ++i)
            FUN_0087aab0(&self->elements178.elements.at(i));
        break;
    }
}
