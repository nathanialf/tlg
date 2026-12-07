/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the object the first argument names, as this function
 * reads it: two fields that must be set and the list of nodes at +0x188
 * the node is searched in */
class Object005f2150 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x3c];
    void *unknown60; /* +0x60 */
    void *unknown68; /* +0x68 */
    u8 unknown70[0x118];
    NodeList583950 *nodes; /* +0x188 */
};

/* derived names: the node (of D_58b62f8's type) whose value is set: its
 * value's ceiling at +0x44, a count */
class Node005f2150 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x20];
    int maximum; /* +0x44 */
};

extern Type00503fb0 *D_58b62f8; /* derived name: the node's type */

/* derived name: a script C function: the node the second argument names,
 * found in the first argument's list, has its value (a float at +4 of the
 * value found, from 0 to the node's maximum) set to the third argument, or
 * raised by it when the fourth is 1 (a negative value set gives the
 * maximum), and the float before it to the value over 30; pushes the
 * value, 0 when nothing was found; 1 result */
// NONMATCHING: 74 of 176 instructions against 178 (round 622D; round 1264D: single-unit 50/178 at 765 bytes, in a mini with func_00503fb0.cpp 49/178 at 786, base 798): the base tests the node again after the
// object (`test r15, r15` at 0x5f233b) where the unit folds it under `if (node)` (and the found zeroing is only
// on the node's path in the base, so that test is not the outer one); then the registers: the record kept in r15
// across the thread flag's call in the base, spilled here (frame 0xc8 against 0xb8)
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
        Found0057f430 found = {};
        if (owner && node && owner->unknown60 && owner->unknown68)
            FUN_0057f430(&found, owner->nodes, node);
        if (found.value) {
            float *current = reinterpret_cast<float *>(found.value + 4);
            if (mode == 1) {
                *current = value + *current;
            } else {
                if (value < 0.0f)
                    value = node->maximum;
                *current = value;
            }
            if (*current > node->maximum)
                *current = node->maximum;
            if (*current < 0.0f)
                *current = 0.0f;
            *reinterpret_cast<float *>(found.value) = *current / 30.0f;
            result = *current;
        }
    }
    pushNumber(state, result);
    return 1;
}
