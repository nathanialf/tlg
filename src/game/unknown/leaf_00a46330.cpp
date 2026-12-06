/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the node the script C function below makes: a scene node
 * with two names at +0x268 and +0x26c and two words at +0x258 (3, or 4 when
 * the sixth argument is true) and +0x25c (4). The class is not traced. */
class Node00a46330 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown28[0x258 - 0x28];
    int unknown258; /* +0x258 */
    int unknown25c; /* +0x25c */
    u8 unknown260[0x8];
    Name name268; /* +0x268 */
    Name name26c; /* +0x26c */
};

/* derived name: a new object of the type a name gives, under the empty name
 * (FUN_00cbc5a0, mode 0), or null when the name gives no type (the call is
 * skipped: `je` past it at 0xa46672) */
static inline Object016b9108 *makeOfType(Object05945a38 *registry, const Name &typeName)
{
    Type00503fb0 *type = registry->type(typeName);
    return type ? FUN_00cbc5a0(registry, type, Name(), 0) : 0;
}

/* derived name: hands the node a second node (not traced) */
void FUN_00b51aa0(Node00a46330 *node, Object016b85e0 *other);

extern Type00503fb0 *D_5939080; /* derived name: the nodes' type */
/* the name of the type the made node is of */
extern const char D_15adb15[17];

/* derived name: the script C function FUN_00a44ab0 registers (lea at
 * 0xa44ca9): the three nodes the first three arguments name (usable by this
 * thread, of the type D_5939080 points to); when all three exist a node of
 * the type the name D_15adb15 gives is made under the empty name, flagged,
 * given the fourth and fifth arguments' names and the sixth's truth (only
 * when there are six arguments), handed the second and third nodes
 * (FUN_00b51aa0) and put under the first (FUN_00c55dd0); its name's string
 * is pushed, 1 result, else none. */
// NONMATCHING: draft, not compiled against the base yet (written in round
// 1015B so FUN_00a44ab0's probe has every handler defined)
int FUN_00a46330(lua_State *state) /* derived name */
{
    Name first = nameArgument(state, 1);
    Name second = nameArgument(state, 2);
    Name third = nameArgument(state, 3);
    Name fourth = nameArgument(state, 4);
    Name fifth = nameArgument(state, 5);
    bool sixth = argumentCount(state) == 6 ? toBoolean(state, 6) : false;
    Object016b85e0 *parent = findNamed<Object016b85e0>(first, D_5939080);
    Object016b85e0 *a = findNamed<Object016b85e0>(second, D_5939080);
    Object016b85e0 *b = findNamed<Object016b85e0>(third, D_5939080);
    if (parent && a && b) {
        Node00a46330 *node = static_cast<Node00a46330 *>(makeOfType(D_5945a38, Name(D_15adb15)));
        if (node) {
            node->flags16 |= 1;
            node->unknown24 |= 0x800;
            node->unknown258 = sixth + 3;
            node->unknown25c = 4;
            node->name268 = fourth;
            node->name26c = fifth;
            FUN_00b51aa0(node, a);
            FUN_00b51aa0(node, b);
            FUN_00c55dd0(node, parent, 0);
            pushString(state, node->name.string());
            return 1;
        }
    }
    return 0;
}
