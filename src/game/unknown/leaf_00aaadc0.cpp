/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00aabe40.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the instruction a name names, of the interest of the
 * object the node's name links to (a usable object of D_582a300's type or
 * one derived from it), in the table of level 0 or 1, given the four
 * values (both made when missing: a new instruction cleared, its value -1
 * and its int at +0x28 given); 1 when it is set, else 0 (FUN_00aad0c0
 * calls it) */
int FUN_00aaa750(Links00aabe40 *links, Object016b85e0 *node, const Name *name, float unknown8,
                 float unknownc, int unknown10, float unknown14, int unknown28, int level)
{
    if (!node)
        return 0;
    Interests00aaadc0 &interests = level == 0 ? links->level0 : links->level1;
    const Link00aabe40 *link = links->find(node->name);
    if (!link)
        return 0;
    Object00aabe40 *object = findNamed<Object00aabe40>(link->value, D_582a300);
    if (!object)
        return 0;
    Interest00aaadc0 *interest = interests.find(object->name.index);
    if (!interest) {
        interest = interests.add(object->name, object->name.index);
        interest->instructions = new NameTable<Instruction00aaadc0, 16>;
    }
    NameTable<Instruction00aaadc0, 16> &instructions = *interest->instructions;
    if (Instruction00aaadc0 *instruction = instructions.find(name->index)) {
        InstructionData00aaadc0 &data = instruction->data;
        data.unknown8 = unknown8;
        data.unknownc = unknownc;
        data.unknown10 = unknown10;
        data.unknown14 = unknown14;
        data.unknown18 = 0.0f;
        data.unknown1c = 0;
    } else {
        InstructionData00aaadc0 &data = instructions.add(*name, name->index)->data;
        data = InstructionData00aaadc0();
        data.unknown8 = unknown8;
        data.unknownc = unknownc;
        data.unknown10 = unknown10;
        data.unknown14 = unknown14;
        data.value = -1.0f;
        data.unknown24 = 0.0f;
        data.unknown18 = 0.0f;
        data.unknown1c = 0;
        data.unknown28 = unknown28;
    }
    return 1;
}

/* derived name: the value of the instruction a name names, of the interest
 * of the object the node's name links to (a usable object of D_582a300's
 * type or one derived from it), in the table of level 0 or 1, set; 1 for
 * any node, 0 without one (the script function FUN_00aad580 and
 * Object016a9518's slot 7 call it) */
int FUN_00aaac60(Links00aabe40 *links, Object016b85e0 *node, const Name *name, int level,
                 float value)
{
    if (!node)
        return 0;
    if (const Link00aabe40 *link = links->find(node->name)) {
        if (Object00aabe40 *object = findNamed<Object00aabe40>(link->value, D_582a300)) {
            Interests00aaadc0 &interests = level == 0 ? links->level0 : links->level1;
            if (Interest00aaadc0 *interest = interests.find(object->name.index)) {
                if (Instruction00aaadc0 *instruction = interest->instructions->find(name->index))
                    instruction->data.value = value;
            }
        }
    }
    return 1;
}

/* derived name: every interest of a level's table handed to a function object
 * with its name, copied into one Name assigned per entry (FUN_00aaadc0 and
 * FUN_00aab080). A function given the object by reference: the walk's last
 * release of the name is a plain call in both (0xaab065, 0xaab763) though no
 * local of theirs has an address, as in a function whose caller hands it the
 * address of a local */
template <class Function>
void forEachInterest(const Interests00aaadc0 &interests, const Function &function)
{
    Interests00aaadc0::Iterator it(interests);
    Name name;
    while (Interest00aaadc0 *interest = it.next()) {
        name = interest->name;
        function(name, interest);
    }
}

/* derived name: the instructions of an interest whose object, named by
 * `name`, is a usable one of D_582a300's type (or one derived from it): the
 * hold time and the time held cleared where the int at +0x28 is
 * set */
struct ResetInstructions00aaadc0 {
    void operator()(const Name &name, Interest00aaadc0 *interest) const
    {
        if (!findNamed<Object00aabe40>(name, D_582a300))
            return;
        Name instructionName;
        NameTable<Instruction00aaadc0, 16>::Iterator each(*interest->instructions);
        while (Instruction00aaadc0 *instruction = each.next()) {
            instructionName = instruction->name;
            if (instruction->data.unknown28) {
                instruction->data.value = 0.0f;
                instruction->data.unknown24 = 0.0f;
            }
        }
    }
};

/* derived name: every instruction of every object of the level's table
 * whose name names a usable object of D_582a300's type (or one derived from
 * it) has its hold time and the time held cleared when its int at
 * +0x28 is set (the script function
 * Ai2InterestSystem_ResetAllInstructionLevel, FUN_00aae230, calls it for
 * levels 0 and 1) */
void FUN_00aaadc0(Links00aabe40 *links, int level)
{
    forEachInterest(level == 0 ? links->level0 : links->level1, ResetInstructions00aaadc0());
}

/* derived name: the instructions of an interest moved on by `elapsed`: one
 * whose hold time, time or number of updates is reached taken out, the
 * values of those past their delay summed into the object's event level of
 * the level's kind; the first time one with its int at +0x28 set counts,
 * its object's name is kept in the links. An interest whose object is gone
 * is taken out of its table. */
struct UpdateInstructions00aab080 {
    void operator()(const Name &name, Interest00aaadc0 *interest) const
    {
        Object00aabe40 *object = findNamed<Object00aabe40>(name, D_582a300);
        if (!object) {
            interests.remove(name.index);
            return;
        }
        float eventLevel = 0.0f;
        Name instructionName;
        NameTable<Instruction00aaadc0, 16>::Iterator each(*interest->instructions);
        while (Instruction00aaadc0 *instruction = each.next()) {
            instructionName = instruction->name;
            InstructionData00aaadc0 &data = instruction->data;
            data.unknown18 += elapsed;
            const int updates = data.unknown1c++;
            if (data.value >= 0.0f)
                data.unknown24 += elapsed;
            const float delay = data.unknown14 < 0.0f ? 0.0f : data.unknown14;
            const float end = data.unknownc < 0.0f ? -1.0f : delay + data.unknownc;
            if ((data.value < 0.0f || data.unknown24 <= data.value) &&
                (end < 0.0f || data.unknown18 <= end) &&
                (data.unknown10 < 0 || updates < data.unknown10)) {
                if (delay <= 0.0f || data.unknown18 > delay) {
                    eventLevel += data.unknown8;
                    if (data.unknown28 && !data.unknown2c) {
                        links->unknowne0 = object->name;
                        data.unknown2c = 1;
                    }
                }
            } else {
                interest->instructions->remove(instructionName.index);
            }
        }
        if (level)
            object->gazeEventLevel = eventLevel;
        else
            object->eventLevel = eventLevel;
    }

    Links00aabe40 *links;
    Interests00aaadc0 &interests;
    int level;
    float elapsed;
};

/* derived name: every instruction of a level's table moved on by the time
 * elapsed (FUN_00aa55a0 calls it for levels 0 and 1, 0xaa5b5e and 0xaa5b73).
 * The level comes last, as FUN_00aaa750's does: the entry keeps its arguments
 * from the last to the first (0xaab0a1, 0xaab0a4, 0xaab0a9) */
void FUN_00aab080(Links00aabe40 *links, float elapsed, int level)
{
    Interests00aaadc0 &interests = level == 0 ? links->level0 : links->level1;
    UpdateInstructions00aab080 update = {links, interests, level, elapsed};
    forEachInterest(interests, update);
}
