/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object005f2150.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the node (of D_58b62f8's type) whose value is set: its
 * value's ceiling at +0x44, a count */
class Node005f2150 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x20];
    int maximum; /* +0x44 */
};

/* derived names: the value of such a node: its time, in seconds and in frames */
struct NodeTime005f2150 {
    float seconds;
    float frame; /* +0x4 */
};

extern Type00503fb0 *D_58b62f8; /* derived name: the node's type */

/* derived name: a script C function: the node the second argument names,
 * found in the first argument's list, has its value (a float at +4 of the
 * value found, from 0 to the node's maximum) set to the third argument, or
 * raised by it when the fourth is 1 (a negative value set gives the
 * maximum), and the float before it to the value over 30; pushes the
 * value, 0 when nothing was found; 1 result */
int FUN_005f2150(lua_State *state)
{
    Object016b9108 *object;
    Name name;
    float value;
    int mode;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &value);
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8c570(&fourth, &mode, 0);
    float result = 0.0f;
    Node005f2150 *node = findNamed<Node005f2150>(name, D_58b62f8);
    if (node) {
        Object005f2150 *owner = static_cast<Object005f2150 *>(object);
        Found0057f430 found;
        nodeState(&found, owner, node);
        if (found.value) {
            NodeTime005f2150 *time = reinterpret_cast<NodeTime005f2150 *>(found.value);
            if (mode == 1) {
                time->frame = value + time->frame;
            } else {
                if (value < 0.0f)
                    value = node->maximum;
                time->frame = value;
            }
            if (time->frame > node->maximum)
                time->frame = node->maximum;
            if (time->frame < 0.0f)
                time->frame = 0.0f;
            time->seconds = time->frame / 30.0f;
            result = time->frame;
        }
    }
    pushNumber(state, result);
    return 1;
}
