/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af2d8.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object016ae1c0.h"
#include "tlg_game_object016cc298.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_58199f8; /* derived name: the demo roots' type (leaf_007f50d0.cpp) */
extern Type00503fb0 *D_581e420; /* derived name: the type "UiPartsInfoParam" (leaf_0087afb0.cpp) */

/* 0x8799e0: an entry given its item and the nodes of the item's entity;
 * leaf_008799e0.cpp. The item comes by value: the callers make a reference
 * of their own for it (0x885d6c, 0x89cab2) */
Object016cc378 *FUN_008799e0(Object016cc378 *entry, Ref00503fb0<Object016cc308> item,
                             bool unknown3); /* derived name */

/* derived name: the opening credit a reference of MenuManagerSetting's
 * arrays holds (the arrays hold the root class: see Object016cc340) */
static inline Object016cc298 *creditOf(const Ref00503fb0<Object016b9108> &reference)
{
    return static_cast<Object016cc298 *>(reference.get());
}

/* derived name: the demo's root a name names, when this thread may use it and
 * it is of the type or of one derived from it, as findNamed (tlg_game_node.h)
 * finds it; handed back as the walk does, the root class: state 100 only asks
 * whether it is there, state 200 casts it. The two functions' four searches
 * show it (0x8858d4, 0x885e77, 0x886394, 0x886937). With findNamed, which
 * casts the walk's result back itself, state 100's two searches take other
 * registers (r13 and r15 exchanged, 10 instructions each): the cast leaves
 * the walk's exit a block of its own there */
static inline Object016b9108 *demoRootNamed(const Name &name, const Type00503fb0 *type)
{
    if (type) {
        Object016ae1c0 *object = static_cast<Object016ae1c0 *>(D_17ac870[name.index].record18);
        if (object && ((object->flags16 & 4) || D_16dc098))
            return kindOf(object, type);
    }
    return 0;
}

/* derived name: the first user datum of the state the entry's panel plays,
 * the empty name for none */
static inline Name playingData(const Object016cc378 &entry)
{
    if (Object016b85e0 *panel = entry.panel.get()) {
        CharacterAnimationExt *animation =
            static_cast<CharacterAnimationExt *>(panel->component(D_57db090));
        if (animation && animation->parts.size()) {
            const AnimationState *state = static_cast<const AnimationState *>(
                animation->parts.at(animation->parts.size() - 1));
            if (state->userData.size())
                return state->userData.at(0);
        }
    }
    return Name();
}

/* derived name: the entry's text set: its panel's CharacterAnimationExt takes
 * it as its userdata (func_0088b4e0.cpp has the same) */
static inline void setEntryText(Object016cc378 *entry, Name text)
{
    if (Object016b85e0 *panel = entry->panel.get()) {
        if (Object01343880 *widget = panel->component(D_57db090))
            static_cast<CharacterAnimationExt *>(widget)->userdata = text;
    }
}

/* 0x87fe50: the base made, the members made in order (the groups, records
 * and elements each emptied as they are made), then slot 7 called */
// NONMATCHING: with its members' resets of this file (clear(0), 0x1372960, stays a call: the file has
// five call sites of it) the rest up to the tail is the base's; the tail's byte stores merge in pairs
// (+0x220/+0x221, +0x228/+0x229) where the base stores each byte in order.
Object016af2d8::Object016af2d8(const Name &name)
    : Object016c81c0(name, 0xffffffff, 0, 0), forceDisableTriDock(0), unknown9c(0), unknown208(0),
      unknown20c(0), unknown210(-1), unknown214(false), unknown218(0), unknown21c(0),
      unknown220(true), unknown221(false), unknown222(false), unknown224(0),
      colorSprayDebugColor{0, 0, 0, 0xff, 1.0f}, unknown230(false), firstPowerOnGame(1),
      guideProgressNumber(0), unknown248(0)
{
    slot7();
}

/* derived names: slot 11 of the game menu: the mode at +0x210 set to the
 * case plus one (cases 0 to 4, a jump table) and, when asked, that case's
 * member reset (the groups at +0xa0 and +0xc0, the records at +0xe0 and
 * +0x110, the elements at +0x178); then +0x218 and +0x214 cleared */
void FUN_00882c10(Object016af2d8 *self, int mode, bool reset)
{
    switch (mode) {
    case 0:
        self->unknown210 = 1;
        if (reset)
            self->groupa0.reset();
        break;
    case 1:
        self->unknown210 = 2;
        if (reset)
            self->groupc0.reset();
        break;
    case 2:
        self->unknown210 = 3;
        if (reset)
            self->recorde0.reset();
        break;
    case 3:
        self->unknown210 = 4;
        if (reset)
            self->record110.reset();
        break;
    case 4:
        self->unknown210 = 5;
        if (reset)
            self->elements178.reset();
        break;
    }
    self->unknown218 = 0;
    self->unknown214 = false;
}

/* derived names: FUN_00885840, slot 19: the first group's opening
 * credits (MenuManagerSetting's array at +0x28) stepped through the
 * group's states: 0, the credits that name an entity collected, each with a
 * menu item made for it, and the group's entries made from them; 100, until
 * the demo's root is loaded; 200, the entries whose state is the demo's and
 * whose time has come told to start, once each ("ready", then "reqStart").
 * When asked (+0x214) the group's entries are given back. */
bool FUN_00885840(Object016af2d8 *self) /* derived name */
{
    for (;;) {
        switch (self->groupa0.state) {
        case 0: {
            Array01343a80<Credit008a9640> list;
            for (Ref00503fb0<Object016b9108> &reference :
                 self->MenuManagerSetting.get()->openingCredits28) {
                if (creditOf(reference)->creditEntityName.index == 0)
                    continue;
                Credit008a9640 credit;
                credit.stateName = creditOf(reference)->startDemoStateName;
                credit.playTime = creditOf(reference)->startDemoPlayTime;
                credit.item.set(
                    static_cast<Object016cc308 *>(D_5945a38->object(Name(), D_581e420)));
                credit.item.get()->reset();
                credit.item.get()->entityName = creditOf(reference)->creditEntityName;
                credit.item.get()->initPos.x = creditOf(reference)->pos.x;
                credit.item.get()->initPos.y = creditOf(reference)->pos.y;
                credit.item.get()->pivotPos.x = 0.0f;
                credit.item.get()->pivotPos.y = 0.0f;
                credit.item.get()->aligment = 0;
                list.push(credit);
            }
            const unsigned count = list.size();
            self->groupa0.entries.setSize(count);
            for (unsigned i = 0; i < count; ++i) {
                Entry01372960 &entry = self->groupa0.entries.at(i);
                entry.credit = list.at(i);
                FUN_008799e0(&entry.entry, entry.credit.item, true);
            }
            self->groupa0.state = 100;
            continue;
        }
        case 100:
            if (demoRootNamed(Name("game/stages/s01_OpeningA/demo/opA_010"), D_58199f8)) {
                self->groupa0.state = 200;
                self->groupa0.unknown4 = 0;
                continue;
            }
            break;
        case 200:
            if (Object016ae1c0 *demo = static_cast<Object016ae1c0 *>(
                    demoRootNamed(Name("game/stages/s01_OpeningA/demo/opA_010"), D_58199f8))) {
                for (Entry01372960 &entry : self->groupa0.entries) {
                    if (entry.credit.stateName == demo->stateName() &&
                        entry.credit.playTime <= demo->time3c0) {
                        if (playingData(entry.entry) == Name("ready", false))
                            setEntryText(&entry.entry, Name("reqStart"));
                    }
                }
            }
            break;
        }
        break;
    }
    if (self->unknown214) {
        self->groupa0.entries.clear(0);
        self->unknown214 = false;
        self->unknown210 = 0;
    }
    return false;
}

/* derived names: FUN_00886300, slot 20: the second group's opening
 * credits (MenuManagerSetting's array at +0x40) stepped through the
 * group's states: 0, the credits that name an entity collected, each with a
 * menu item made for it, and the group's entries made from them; 100, until
 * the demo's root is loaded; 200, the entries whose state is the demo's and
 * whose time has come told to start, once each ("ready", then "reqStart").
 * When asked (+0x214) the group's entries are given back. */
bool FUN_00886300(Object016af2d8 *self) /* derived name */
{
    for (;;) {
        switch (self->groupc0.state) {
        case 0: {
            Array01343a80<Credit008a9640> list;
            for (Ref00503fb0<Object016b9108> &reference :
                 self->MenuManagerSetting.get()->openingCredits40) {
                if (creditOf(reference)->creditEntityName.index == 0)
                    continue;
                Credit008a9640 credit;
                credit.stateName = creditOf(reference)->startDemoStateName;
                credit.playTime = creditOf(reference)->startDemoPlayTime;
                credit.item.set(
                    static_cast<Object016cc308 *>(D_5945a38->object(Name(), D_581e420)));
                credit.item.get()->reset();
                credit.item.get()->entityName = creditOf(reference)->creditEntityName;
                credit.item.get()->initPos.x = creditOf(reference)->pos.x;
                credit.item.get()->initPos.y = creditOf(reference)->pos.y;
                credit.item.get()->pivotPos.x = 0.0f;
                credit.item.get()->pivotPos.y = 0.0f;
                credit.item.get()->aligment = 0;
                list.push(credit);
            }
            const unsigned count = list.size();
            self->groupc0.entries.setSize(count);
            for (unsigned i = 0; i < count; ++i) {
                Entry01372960 &entry = self->groupc0.entries.at(i);
                entry.credit = list.at(i);
                FUN_008799e0(&entry.entry, entry.credit.item, true);
            }
            self->groupc0.state = 100;
            continue;
        }
        case 100:
            if (demoRootNamed(Name("game/stages/s18_EndingE/demo/ed_E_010"), D_58199f8)) {
                self->groupc0.state = 200;
                self->groupc0.unknown4 = 0;
                continue;
            }
            break;
        case 200:
            if (Object016ae1c0 *demo = static_cast<Object016ae1c0 *>(
                    demoRootNamed(Name("game/stages/s18_EndingE/demo/ed_E_010"), D_58199f8))) {
                for (Entry01372960 &entry : self->groupc0.entries) {
                    if (entry.credit.stateName == demo->stateName() &&
                        entry.credit.playTime <= demo->time3c0) {
                        if (playingData(entry.entry) == Name("ready", false))
                            setEntryText(&entry.entry, Name("reqStart"));
                    }
                }
            }
            break;
        }
        break;
    }
    if (self->unknown214) {
        self->groupc0.entries.clear(0);
        self->unknown214 = false;
        self->unknown210 = 0;
    }
    return false;
}
