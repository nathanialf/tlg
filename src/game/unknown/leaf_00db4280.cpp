/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_object013c8500.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* FUN_00db4100: the replay source made from the source, then the names of the list
 * counted and each interned in the state's table of names */
Object016bb578::Object016bb578(HksState00dd1740 *state_, Listener016bb0c0 *listener_,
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
        strings = static_cast<Name016bb0c0 **>(FUN_013bd790(state_, count * sizeof(void *), 0x23));
        for (size_t i = 0; i < count; ++i) {
            const char *name = list->names[i];
            size_t length = strlen(name);
            strings[i] = FUN_00dd0a60(&state_->allocator->names, state_, name, length);
        }
    }
}

// NONMATCHING: the walk of the elements: the base keeps a second copy of the element for the compare with
// the next free one (`mov rax, r12; cmp rax, [r13+0x19f8]`, and `xor eax, eax` beside the two zeros of the
// last chunk's arm), where the build compares the element itself (`cmp r12, [r13+0x19f8]`, the zeros set
// before the branch); the same residual in FUN_00da4250's three walks; the deleting destructor FUN_00db44f0
// is equal
Object016bb578::~Object016bb578()
{
    if (strings) {
        externalFree(state, strings, stringCount * sizeof(void *), 0x23);
        strings = 0;
    }
}
