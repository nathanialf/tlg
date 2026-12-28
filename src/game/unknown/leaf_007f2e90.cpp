/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <immintrin.h>

#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016ae1c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_tokenizer00cbf480.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* the object FUN_00c8c290 finds put into the reference (leaf_00c91670.cpp) */
void FUN_00c91670(ArgumentReader00c8c290 *reader, AtomicRef0045c470<Object016b9108> *reference);

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived name: a script function called by its name with the arguments, its
 * int result through `result` when it is not null */
struct ScriptArgument00a2efa0 { /* derived name */
    int type;                   /* 1 an object */
    u8 unknown4[4];
    Object016b9108 *object; /* +0x8 */
};

int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

/* derived names: the game (0x57c9390) as far as the demo manager at +0x70 */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x70];
    Object016ae088 *demoManager; /* +0x70 */
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */
extern int D_5945a14;           /* derived name: a counter of the objects made */

/* the name the ready demos stand at (func_00805360.cpp) */
extern Name D_5819a00; /* derived name */
/* pairs of a word and the joint it names (func_00805360.cpp) */
extern Name D_581a250[4]; /* derived name */

/* derived names: the words of a name's string between colons, each made a
 * name (interned as a copy; an empty word names nothing), put in the array,
 * which is emptied first; the link passes the name's index by value */
static void FUN_007f2e90(Array05943280<Name> &names, const Name &name) /* derived name */
{
    const NameTableEntry017ac870 &entry = D_17ac870[name.index];
    Tokenizer00cbf480 words(entry.string0, entry.length14);
    names.clear(0);
    while (FUN_00cbf480(&words, ':'))
        names.push(Name(Name::intern(words.word)));
}

/* derived name: a copy of an object, none for no object or a type with flag
 * 2 (as leaf_00811730.cpp's) */
static inline Object016b9108 *copyOf(Object016b9108 *source)
{
    if (source && !(source->type->flags & 2))
        return FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return 0;
}

/* derived name: an argument that is a string or a number, which reads as one */
static inline bool isStringAt(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return false;
    const int type = value->type & 0xf;
    return type == 3 || type == 4;
}

/* derived name: an argument's string, none past the frame's top */
static inline const char *textAt(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* The commands of "DemoMngr_Command": each gives the count of values it
 * pushed, or -1 when it did nothing. derived names */

/* "GetAnimeTracks": the demo's graph copied into a new entity's animation,
 * its clip bound to the name given; a table of the names of the clip's
 * tracks, by index when the third argument is true, else of the indices by
 * name */
static inline int getAnimeTracks(Object016ae088 *manager, lua_State *state)
{
    int result = -1;
    if (argumentCount(state) < 2)
        return result;
    Name name(nameArgument(state, 2));
    const bool byIndex = toBoolean(state, 3);
    Object016b85e0 *node = static_cast<Object016b85e0 *>(D_5945a38->object(Name(), D_5939080));
    CharacterAnimationExt *animation = static_cast<CharacterAnimationExt *>(
        static_cast<Object01343880 *>(D_5945a38->object(Name(), D_57db090)));
    AnimationGraph *graph = static_cast<AnimationGraph *>(copyOf(manager->held108.get()));
    D_5938c40->world->lockWrite();
    node->addChild(animation);
    D_5938c40->world->unlockWrite();
    animation->graph.set(graph);
    CustomAnimationClip *clip = 0;
    for (unsigned i = 0; i < graph->nodes.size(); ++i) {
        if (isKindOf(graph->nodes.at(i).get()->type, D_57fbe40)) {
            clip = static_cast<CustomAnimationClip *>(graph->nodes.at(i).get());
            break;
        }
    }
    if (clip) {
        clip->animName = name;
        clip->slot9(node);
        if (Object016c7fb0 *bind = clip->dataBind.get()) {
            FUN_00d91880(state, 0, 0);
            const int count = bind->timing->count;
            for (int i = 0; i < count; ++i) {
                if (byIndex) {
                    pushInteger(state, i + 1);
                    pushString(state, bind->timing->name(i));
                } else {
                    pushString(state, bind->timing->name(i));
                    pushInteger(state, i + 1);
                }
                setTable(state);
            }
            result = 1;
        }
    }
    return result;
}

/* the node the manager keeps under a name */
static inline Object016b85e0 *nodeOf(Object016ae088 *manager, const Name &name)
{
    AtomicRef0045c470<Object016b85e0> node;
    if (Entry007f2ba0 *entry = manager->nodes.find(name.index))
        node = entry->node;
    return node.get();
}

/* "FindLightObj": the node kept under the name given */
static inline int findLightObj(Object016ae088 *manager, lua_State *state)
{
    if (argumentCount(state) < 2)
        return -1;
    Name name(nameArgument(state, 2));
    Object016b85e0 *node = nodeOf(manager, name);
    if (!node)
        return -1;
    FUN_00c89360(state, node);
    return 1;
}

/* "Reset": the demo of the name given, or every demo */
static inline int reset(Object016ae088 *manager, lua_State *state)
{
    const bool all = argumentCount(state) < 2 || !isStringAt(state, 2);
    if (all) {
        FUN_007f14a0(manager, 0);
    } else {
        Name name(nameArgument(state, 2));
        FUN_007f14a0(manager, &name);
    }
    return 0;
}

/* "UpdateEquipment": the table of the equipment made again from the list:
 * each "name:object" its object found and kept under the name */
static inline int updateEquipment(Object016ae088 *manager)
{
    manager->table9a8.clear();
    for (unsigned i = 0; i < manager->equipmentList.size(); ++i) {
        Array01343a80<Name> words;
        FUN_007f2e90(words, manager->equipmentList.at(i));
        if (words.size() == 2) {
            Object016b9108 *object = 0;
            FUN_00d44120(D_5938c40->unknown38, &object, words.at(1), 0);
            if (object)
                manager->table9a8.add(words.at(0).string(),
                                      AtomicRef0045c470<Object016b9108>(object));
        }
    }
    return 0;
}

/* "CalcWholeFrame": the length in frames of a demo's state kept in the
 * state */
static inline int calcWholeFrame(lua_State *state)
{
    if (argumentCount(state) < 3)
        return -1;
    int result = -1;
    AtomicRef0045c470<Object016b9108> demo;
    ArgumentReader00c8c290 reader(state, 1);
    FUN_00c91670(&reader, &demo);
    if (demo.get() && demo.get()->isKindOf(D_58199f8)) {
        AtomicRef0045c470<Object016b9108> step;
        ArgumentReader00c8c290 stepReader(state, 2);
        FUN_00c91670(&stepReader, &step);
        if (step.get() && step.get()->isKindOf(D_581a3b8)) {
            Object016ae1c0 *root = static_cast<Object016ae1c0 *>(demo.get());
            Step00802be0 *asked = static_cast<Step00802be0 *>(step.get());
            Step00802be0 *current = root->step320;
            root->step320 = asked;
            if (asked->wholeFrame < 0 || asked->wholeFrameCond != asked->transCond) {
                root->step320->wholeFrame = FUN_00804640(root);
                root->step320->wholeFrameCond = root->step320->transCond;
            }
            root->step320 = current;
            result = 0;
        }
    }
    return result;
}

/* "SkipToNext": a demo, by its name or itself, made to go on to the state
 * named, or to its next one */
static inline int skipToNext(lua_State *state)
{
    if (argumentCount(state) < 2)
        return -1;
    int result = -1;
    AtomicRef0045c470<Object016b9108> demo;
    if (isStringAt(state, 2)) {
        demo.set(usableNamed(Name(Name::intern(textAt(state, 2)))));
    } else {
        ArgumentReader00c8c290 reader(state, 1);
        FUN_00c91670(&reader, &demo);
    }
    if (demo.get() && demo.get()->isKindOf(D_58199f8)) {
        static_cast<Object016ae1c0 *>(demo.get())->FUN_008028b0(textAt(state, 3));
        result = 0;
    }
    return result;
}

/* "ResetUseInfo": every demo asked to make its use lists again */
static inline int resetUseInfo(Object016ae088 *manager)
{
    manager->lista0.block18.lock.lock();
    for (Object016b9108 *const *demo = manager->lista0.block18.begin(),
                               *const *last = manager->lista0.block18.end();
         demo != last; ++demo)
        static_cast<Object016ae1c0 *>(*demo)->funcs |= 2;
    manager->lista0.block18.lock.unlock();
    return 0;
}

/* "SetReadyAll": every demo put at the ready state */
static inline int setReadyAll(Object016ae088 *manager)
{
    manager->lista0.block18.lock.lock();
    for (Object016b9108 *const *demo = manager->lista0.block18.begin(),
                               *const *last = manager->lista0.block18.end();
         demo != last; ++demo)
        static_cast<Object016ae1c0 *>(*demo)->name268 = D_5819a00;
    manager->lista0.block18.lock.unlock();
    return 0;
}

/* derived name: the script function "DemoMngr_Command" (FUN_007ec700
 * registers it): the first argument names the command; pushes whether it was
 * carried out, over the values the command pushed */
// NONMATCHING: 6,966 of 7,003 bytes: the base's instructions but for registers, their copies and spill
// slots (the frame 0xe8 in the base), and one test: "Reset"'s `cmp eax, 1; jbe` at 0x7ed3b9 is
// `cmp 2; jb` here (its arms are in the base's order)
int FUN_007ecec0(lua_State *state) /* derived name */
{
    Object016ae088 *manager = D_57c9390->demoManager;
    if (manager && argumentCount(state) > 0) {
        const char *command = textAt(state, 1);
        int result = -1;
        if (strcmp(command, "Skip") == 0) {
            FUN_00c831d0(state, "DemoMngr_Command : Skip\n");
            result = 0;
        } else if (strcmp(command, "GetAnimeTracks") == 0) {
            result = getAnimeTracks(manager, state);
        } else if (strcmp(command, "FindLightObj") == 0) {
            result = findLightObj(manager, state);
        } else if (strcmp(command, "Release") == 0) {
            FUN_007f1290(manager);
            FUN_0138c3b0(&manager->lista0);
            result = 0;
        } else if (strcmp(command, "Reset") == 0) {
            result = reset(manager, state);
        } else if (strcmp(command, "UpdateEquipment") == 0) {
            result = updateEquipment(manager);
        } else if (strcmp(command, "CalcWholeFrame") == 0) {
            result = calcWholeFrame(state);
        } else if (strcmp(command, "SkipToNext") == 0) {
            result = skipToNext(state);
        } else if (strcmp(command, "ResetUseInfo") == 0) {
            result = resetUseInfo(manager);
        } else if (strcmp(command, "SetReadyAll") == 0) {
            result = setReadyAll(manager);
        }
        if (result != -1) {
            pushBoolean(state, true);
            return result + 1;
        }
    }
    pushBoolean(state, false);
    return 1;
}

/* derived name: the character of a name: the manager's, else the demo's own */
static inline Slot016ae1c0 *findChara(Object016ae1c0 *demo, const Name &name)
{
    const Object016ae088 *manager = demo->table260;
    for (unsigned i = 0; i < manager->DemoUseChara.size(); ++i)
        if (manager->DemoUseChara.at(i).get()->name == name)
            return Slot016ae1c0::of(manager->DemoUseChara.at(i).get());
    for (unsigned i = 0; i < demo->slots298.size(); ++i)
        if (demo->slots298.at(i).get()->name == name)
            return Slot016ae1c0::of(demo->slots298.at(i).get());
    return 0;
}

/* derived name: the equipment of a cue ("name:joint" each) made again: a
 * copy of the manager's object under the name put on the character's joint */
static inline void equip(Object016ae1c0 *demo, Cue00804df0 *cue)
{
    Slot016ae1c0 *chara = findChara(demo, cue->objName);
    if (!chara)
        return;
    Object016b85e0 *node = chara->unknown80.get();
    if (!node)
        return;
    node->unknown24 &= ~0x200;
    for (unsigned i = 0; i < chara->entities88.size(); ++i)
        chara->entities88.at(i)->unknown24 |= 0x80;
    chara->entities88.clearOwned();
    for (unsigned i = 0; i < cue->equipmentList.size(); ++i) {
        Array01343a80<Name> words;
        FUN_007f2e90(words, cue->equipmentList.at(i));
        if (words.size() != 2)
            continue;
        Object016b85e0 *item = 0;
        {
            AtomicRef0045c470<Object016b9108> source;
            if (demo->table260->table9a8.find(words.at(0).string(), &source))
                item = static_cast<Object016b85e0 *>(copyOf(source.get()));
        }
        if (!item)
            continue;
        const Name *joint = 0;
        for (int j = 0; j < 2; ++j) {
            if (D_581a250[j * 2] == words.at(1)) {
                joint = &D_581a250[j * 2 + 1];
                break;
            }
        }
        Skeleton0148a5e0 skeleton = {FUN_00ca2f80(node)};
        if (skeleton.model) {
            const s16 index = skeleton.jointIndex(*joint);
            if (index != -1)
                FUN_00c55dd0(item, skeleton.model->joints.at(index).get(), 0);
        }
        chara->entities88.add(Ref00503fb0<Object016b9108>(item));
    }
}

/* derived name: the demo manager's step (FUN_00612440 calls it): unless bit
 * 0 of its flags is set, for each demo that is loaded and has a state: the
 * characters the pass begins with marked and equipped, the state's scripts
 * called; then the command to the scripts and the characters' warps */
// NONMATCHING: two steps are not written: the clip each character plays followed (0x7eff72 to 0x7f00c2:
// the pointer at +0x120 of the character and bit 4 of +0x12c, inside what Slots0136efa0 has as its last
// words) and the hand-over of the demo's camera to the camera manager (0x7f00c8 to 0x7f0507: the
// records of 0x90 bytes at +0x720 of D_57c9390's +0x40, FUN_00615c90 and FUN_00616090, the message
// "Demo[%s] InputNextAnime -> %s")
void FUN_007efe90(Object016ae088 *self) /* derived name */
{
    if (!(self->flags & 1)) {
        const unsigned count = self->lista0.block18.size();
        for (unsigned i = 0; i != count; ++i) {
            const unsigned ahead = i + 8;
            if (ahead < count)
                _mm_prefetch(reinterpret_cast<const char *>(self->lista0.block18.at(ahead)),
                             _MM_HINT_NTA);
            Object016ae1c0 *demo = static_cast<Object016ae1c0 *>(self->lista0.block18.at(i));
            if (!demo->loaded || !demo->unknown410 || !demo->step320)
                continue;
            if (demo->unknown278 == 1) {
                for (unsigned j = 0; j < demo->slots298.size(); ++j) {
                    Slot016ae1c0 *chara = Slot016ae1c0::of(demo->slots298.at(j).get());
                    Object016b85e0 *node = chara->unknown80.get();
                    if (!node || !(chara->flags & 1))
                        continue;
                    Object01343880 *animation = node->component(D_57db090);
                    if (animation && demo->table260->entries550.find(animation) == -1)
                        chara->unknown80.get()->unknown24 |= 0x200;
                }
                for (unsigned j = 0; j < demo->step320->cues68.size(); ++j)
                    equip(demo, demo->step320->cues68.at(j).get());
            }
            for (unsigned j = 0; j < demo->slots298.size(); ++j)
                Slot016ae1c0::of(demo->slots298.at(j).get())->isWarp = 0;
            for (unsigned j = 0; j < demo->names3a8.size(); ++j) {
                const ScriptArgument00a2efa0 arguments[2] = {{1, {}, demo}, {1, {}, demo->step320}};
                FUN_00a2efa0(demo->names3a8.at(j).string(), 2, arguments, 0);
            }
        }
    }
    if (self->unknown2e7c != self->unknown2e80) {
        self->unknown2e7c = self->unknown2e80;
        if (self->unknown2e7c)
            self->cmdToScript |= 1;
        else
            self->cmdToScript |= 2;
    }
    for (unsigned i = 0; i < self->DemoUseChara.size(); ++i)
        Slot016ae1c0::of(self->DemoUseChara.at(i).get())->isWarp = 0;
}
