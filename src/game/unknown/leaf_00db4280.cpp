/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_object013c8500.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* FUN_00db4100: the replay source made from the source, then the names of the list
 * counted and each interned in the state's table of names */
Object016bb578::Object016bb578(lua_State *state_, Listener016bb0c0 *listener_,
                               const NameList00db4100 *list, Source016bb0c0 *source_)
    : state(state_), source(source_), listener(listener_), replaySource(state_, source_),
      strings(0), stringCount(0), replaying(0), logs(state_)
{
    replaySource.owner = this;
    size_t count = 0;
    if (list->names)
        while (list->names[count])
            ++count;
    stringCount = count;
    if (count) {
        strings = static_cast<HksString **>(FUN_013bd790(state_, count * sizeof(void *), 0x23));
        for (size_t i = 0; i < count; ++i) {
            const char *name = list->names[i];
            size_t length = strlen(name);
            strings[i] = FUN_00dd0a60(&state_->global->strings, state_, name, length);
        }
    }
}

// NONMATCHING: 615 bytes for 615, 89/151: the walk is the base's but for one way back: the base makes the
// element's copy in the step's own arm (`mov rax, r12` at 0xdb43f2) and jumps to the compare at 0xdb4330;
// this build jumps to the copy the other arm makes (+0x197); the deleting destructor FUN_00db44f0 is equal
Object016bb578::~Object016bb578()
{
    if (strings) {
        externalFree(state, strings, stringCount * sizeof(void *), 0x23);
        strings = 0;
    }
}
