/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01347c00.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_581d9e8; /* derived name: the emitter's type */

/* derived names: an object of the type at 0x581d9e8 that FUN_009485a0 asks
 * for the names it puts out: an array of names with its lock at +0x40
 * (the data at +0x40, the count at +0x48, the lock at +0x54, 0x948892 to
 * 0x948910) and its first own slot (slot 5, `call [rax+0x28]` at
 * 0x948a8b) handed a context. Its other fields are not traced. */
class Emitter009485a0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(Object01347c00 *context); /* derived name; not traced */

    u8 unknown24[0x1c];
    Array01343a80<Name> names40; /* +0x40 */
};

/* FUN_009485a0, the script function "PutParticlePM" (FUN_00949e10
 * registers it): with two arguments, the emitter the first names and the
 * node the second names; the emitter's names emptied under its lock, then
 * the emitter run with a context that holds the node and the emitter, and
 * a table of the names it put out, from 1, pushed; 0 when the first name
 * is empty, else 1 */
// NONMATCHING: 1536 bytes for 1606 in a mini with func_00503fb0.cpp (round 2118S, one compile, the node of
// its registered class); its divergences not worked
int FUN_009485a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) < 2)
        return 1;
    Name emitterName = nameArgument(state, 1);
    Name nodeName = nameArgument(state, 2);
    if (emitterName.index == 0)
        return 0;
    Object016b85e0 *node = findNamed<Object016b85e0>(nodeName, D_5939080);
    Emitter009485a0 *emitter = findNamed<Emitter009485a0>(emitterName, D_581d9e8);
    if (emitter) {
        emitter->names40.lock.lock();
        emitter->names40.removeAll();
        emitter->names40.lock.unlock();
        Object01347c00 context;
        context.unknown48.set(node);
        context.unknowna0 = 1;
        context.unknowna8 = emitter;
        emitter->slot5(&context);
        FUN_00d91880(state, emitter->names40.size(), 0);
        for (int i = 0; unsigned(i) < emitter->names40.size(); ++i) {
            pushNumber(state, i + 1);
            pushString(state, emitter->names40.at(i).string());
            setTable(state);
        }
    }
    return 1;
}
