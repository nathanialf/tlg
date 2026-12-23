/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016c1640.h"
#include "tlg_game_object016cde08.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_registry00cb8240.h"
#include "tlg_hks.h"
#include "tlg_types.h"

/* derived names: the types of Object016c1640 (its instances' first, leaf_01100360.cpp) and of Object016cdd18 */
extern Tables00c1ac70 D_5ad2ae8;
extern Type00503fb0 *D_5822428;

/* derived name: "AddPivot": the pivot the last argument holds is looked up by its name in the five lists of the set in
 * use (the one at +0x2e0, else the one at +0x2d0), and a new pivot put between it and the one behind it (the one ahead
 * for a list's last), half way between the two; -1 for a failure.
 * The lists are gone through until one has the pivot: the ways out of a list without it meet the found one's in one test
 * of the neighbour, asked ahead of the count (0x112af50, 0x112af60 and 0x112b2df to 0x112b2f0, then 0x112b2fc).
 * INFERRED as a function of its own: its reader (-0x50), its object (-0x88) and its reference (-0x98)
 * share their slots with "CheckPivotSet"'s, and its failures meet ahead of the test of -1 (0x112ae78, 0x112bc24). The
 * object has no local of its own: its settings are read behind the new pivot's making, where the link, which knows that
 * FUN_00c8c290 does not keep the slot's address, takes the value read for the search (0x112af03). The new pivot is made
 * in the command itself, here and in "CheckPivotSet": its empty Name stands behind the object in the frame (-0x90,
 * -0x88), as a temporary of the same function does. */
inline int Command016c1640::addPivot(lua_State *state)
{
    if (argumentCount(state) < 2)
        return -1;
    int result = -1;
    Object016c1640 *gaze = owner;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    reader.index = -1;
    FUN_00c8c290(&reader, &object);
    if (object) {
        unsigned i = 0;
        Object016cdd18 *beside = 0;
        while (!beside && i < 5) {
            Object016cde08 *set = gaze->ref2e0.get() ? gaze->ref2e0.get() : gaze->ref2d0.get();
            RefArray0134f620<Object016cdd18> &list = set->references28[i];
            for (unsigned j = 0; j < list.size(); ++j) {
                if (list.at(j)->name == object->name) {
                    unsigned place = j;
                    unsigned neighbour = j - 1;
                    if (j + 1 != list.size()) {
                        neighbour = j + 1;
                        place = j + 1;
                    }
                    beside = list.at(neighbour);
                    Object016cdd18 *between = static_cast<Object016cdd18 *>(
                        FUN_00cbc5a0(D_5945a38, D_5822428, Name(), 0));
                    between->param =
                        static_cast<Object016cdd18 *>(object)->param.lerp(beside->param, 0.5f);
                    list.insertOwned(place, Ref00503fb0<Object016b9108>(between));
                    result = 0;
                    break;
                }
            }
            ++i;
        }
    }
    return result;
}

/* derived name: "DeletePivot": the pivot the last argument holds is looked up as above and taken out; -1 for a
 * failure.
 * INFERRED as a function of its own: its reader (-0x80) and its object (-0x50) stand in slots "AddPivot" uses for other
 * values. The list is the shared array to it, as FUN_00618dc0's (row) are where it takes volumes out: the block is
 * found by one address for the search and for the taking out (0x112b38c, read again at 0x112bbf6). */
inline int Command016c1640::deletePivot(lua_State *state)
{
    if (argumentCount(state) < 2)
        return -1;
    Object016c1640 *gaze = owner;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    reader.index = -1;
    FUN_00c8c290(&reader, &object);
    if (object) {
        for (unsigned i = 0; i < 5; ++i) {
            Object016cde08 *set = gaze->ref2e0.get() ? gaze->ref2e0.get() : gaze->ref2d0.get();
            Object0134f620 &list = set->references28[i];
            for (unsigned j = 0; j < list.size(); ++j) {
                if (list.at(j).get()->name == object->name) {
                    list.removeAt(j);
                    return 0;
                }
            }
        }
    }
    return -1;
}

/* derived name: "CheckPivotSet": the set the last argument holds is repaired: the six angles made again where there
 * are not six, and each of the three middle lists that has one pivot or none filled from the lists on either side,
 * half way between them; -1 always (0x112bbe5 goes to the false push).
 * INFERRED as a function of its own: its reader (-0x50), its object (-0x88) and its reference (-0x98) stand in the slots
 * of "AddPivot"'s. The lists are counted unsigned as in the other two: the index of the list ahead is kept as 32 bits
 * and widened without a sign (0x112b7a6, 0x112b903). */
inline int Command016c1640::checkPivotSet(lua_State *state)
{
    if (argumentCount(state) < 2)
        return -1;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    reader.index = -1;
    FUN_00c8c290(&reader, &object);
    Object016cde08 *set = static_cast<Object016cde08 *>(object);
    if (set) {
        if (set->pitchBorder.size() != 6) {
            set->pitchBorder.clearOwned();
            for (int i = 0; i < 6; ++i)
                set->pitchBorder.pushOwned(i * 36.0f + -90.0f);
        }
        for (unsigned i = 0; i < 5; ++i) {
            if (i >= 1 && i <= 3 && set->references28[i].size() <= 1) {
                set->references28[i].clearOwned();
                for (unsigned j = 0; j < set->references28[i - 1].size(); ++j) {
                    Object016cdd18 *between = static_cast<Object016cdd18 *>(
                        FUN_00cbc5a0(D_5945a38, D_5822428, Name(), 0));
                    between->param = set->references28[i - 1].at(j)->param.lerp(
                        set->references28[i + 1].at(j)->param, 0.5f);
                    set->references28[i].push(Ref00503fb0<Object016b9108>(between));
                }
            }
        }
    }
    return -1;
}

/* derived name: the script function of the bird's head: its commands, by the texts they are known by, on the first
 * instance there is; pushes whether a pivot was added or taken out.
 * A member for the owner it reads: the class's destructor, right ahead of it (0x112a9b0), gives the script's name
 * "BirdHead_Command" back. The arguments are counted ahead of the test of the command, as FUN_00618dc0's (row) are: the
 * command, null where there is no instance, is tested again after its null has been kept (0x112ace6 to 0x112acf7). */
// NONMATCHING: 4,205 bytes of 4,208, 926 of 943 instructions aligned, ten of the others the thread-local reads the linker
// relaxes. The head, "AddPivot" and "DeletePivot" are the base's to the register. Open: "CheckPivotSet", where no
// instruction is missing or added: its registers from 0x112b760 (0xdeadc0de r12 for r15, the count's address and the new
// pivot r14 for r12, both j r15 for r14) and the interpolation's (from 0x112b988), with the places of five loads.
int Command016c1640::FUN_0112ac60(lua_State *state)
{
    int result = -1; /* the values a command has pushed, -1 for a failure */
    Array01343a80<Object016b9108 *> objects;
    FUN_00cb8240(D_5ad2ae8.first, &objects);
    Command016c1640 *command = 0;
    if (objects.size() != 0) {
        Object016c1640 *instance = static_cast<Object016c1640 *>(objects.at(0));
        command = instance ? &instance->command1ac0 : 0;
    }
    const int arguments = argumentCount(state);
    if (command && arguments > 0) {
        HksObject *value = state->base;
        const char *text = value < state->top ? FUN_00db6b20(state, value, 0) : 0;
        if (strcmp(text, "AddPivot") == 0)
            result = command->addPivot(state);
        else if (strcmp(text, "DeletePivot") == 0)
            result = command->deletePivot(state);
        else if (strcmp(text, "CheckPivotSet") == 0)
            result = command->checkPivotSet(state);
    }

    if (result == -1) {
        pushBoolean(state, false);
        return 1;
    }
    pushBoolean(state, true);
    return result + 1;
}
