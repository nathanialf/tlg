/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_type.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: a script function of two names: the name of the node's
 * first component of the type the second names (or of one derived from it),
 * when the first names a node this thread may use; else the second name
 * itself. The name's string is pushed (nil for none) and 1 returned; 0 (no
 * results) for any other count of arguments. */
// NONMATCHING: 833 bytes for 835 in a mini with func_00503fb0.cpp and func_00cbb000.cpp (round 1561D, five
// compiles, 68/218): every block and test the base's (the two strings in slots of their own, the node's
// type walk as Object016b9108::isKindOf, the component's search under the node's reader lock, its root
// name at +0xc). Left: the result: the base holds it in ebx (0 at the entry, 1 set between the two
// names' releases), here eax at the shared return, so the registers differ throughout (the state in r13
// and the guard's pointer reloaded at the end in the base); the mini reads the thread's flag through
// __tls_get_addr where the base has the initial-exec load (a mini artifact, func_00cbb000.cpp)
int FUN_00e6c620(lua_State *state) /* derived name */
{
    int results = 0;
    if (argumentCount(state) == 2) {
        HashedString first;
        FUN_00e81bd0(&first, state, 1);
        Name nodeName(first);
        HashedString second;
        FUN_00e81bd0(&second, state, 2);
        Name typeName(second);
        Object016b85e0 *node = static_cast<Object016b85e0 *>(D_17ac870[nodeName.index].record18);
        Component00503fb0 *found = 0;
        if (node && ((node->flags16 & 4) || threadMayUse()) && node->isKindOf(D_5939080))
            found = node->component(D_5945a38->type(typeName));
        if (found) {
            /* held while its name is pushed */
            Ref00503fb0<Component00503fb0> component(found);
            pushString(state, component.get()->Object016b9108::name.string());
        } else {
            pushString(state, typeName.string());
        }
        results = 1;
    }
    return results;
}
