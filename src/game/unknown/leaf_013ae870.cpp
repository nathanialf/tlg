/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_log.h"
#include "tlg_libc.h"
#include "tlg_game_node.h"
#include "tlg_game_emitter.h"
#include "tlg_game_object016b3a88.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_words00c90d90.h"

/* derived name: a debug command (FUN_013a2ee0's kind: the line cut into its
 * words): "particle <name> <command>": "create" makes an Emitter under the
 * name when nothing has it (FUN_00cbc5a0); on the Emitter of the name
 * "delete" hands it to FUN_00c57220 and "start", "noemit", "stop" and
 * "reset" give it its command (1, 6, 7, and 5 unless it has one). 1 after
 * the usage with fewer than three words and when the command was carried
 * out or not known; 0 after an error (the messages are facts). */
// NONMATCHING: 230/239, 1034 bytes for 1031 in a mini with words_00c90d90.cpp, func_00503fb0.cpp, leaf_00c831d0.cpp
// and func_00cbb000.cpp (round 1694E, 1 source compile, 5 diagnostics): every instruction the base's but the
// name's release at the end: the base reads the name's index once (`mov edi, [rbp-0x540]; test rdi, rdi; je;
// mov rax, rdi` at 0x13aec22, the call's argument already in edi), here it is read again after the `lock xadd`
// (two loads in the IR; no pass merges them over a seq_cst atomicrmw). The single read is the MODULE's: the row
// FUN_003e7260 has the same release, 46/53 single-unit and equal once the callee that takes its name's address
// (leaf_00c91140.cpp) is in the mini. Here that callee is FUN_00cbc5a0, a draft (leaf_00cbc5a0.cpp): with it in
// the mini 115/239 at 1041 (the draft's body, not the base's). Remedy: FUN_00cbc5a0 matched, or the landing
// build's module check of this function as it is.
int FUN_013ae870(void *self, const char *command) /* derived name */
{
    Words00c90d90 line(command);
    if (line.size() < 3) {
        FUN_00c831d0(self, "particle <name> <command>\n");
        FUN_00c831d0(self, "\tsupported commands are:\n");
        FUN_00c831d0(self, "\t- create  : create emitter\n");
        FUN_00c831d0(self, "\t- delete  : delete emitter\n");
        FUN_00c831d0(self, "\t- start   : start emitter\n");
        FUN_00c831d0(self, "\t- stop    : stop emitter\n");
        FUN_00c831d0(self, "\t- reset   : reset emitter\n");
        return 1;
    }
    Name name(Name::intern(line.items[1]));
    Object016b9108 *object = usableNamed(name);
    const char *action = line.items[2];
    if (strcmp("create", action) == 0) {
        if (object) {
            FUN_00c831d0(self, "ERROR: emitter %s already exists\n", name.string());
            return 0;
        }
        if (!FUN_00cbc5a0(D_5945a38, D_5a8d1e8, name, 0)) {
            FUN_00c831d0(self, "ERROR: couldn't create new emitter\n");
            return 0;
        }
        return 1;
    }
    if (!object) {
        FUN_00c831d0(self, "ERROR: emitter %s doesn't exists\n", name.string());
        return 0;
    }
    if (!object->isKindOf(D_5a8d1e8)) {
        FUN_00c831d0(self, "ERROR: emitter %s isn't an Emitter class\n", name.string());
        return 0;
    }
    Emitter *emitter = static_cast<Emitter *>(object);
    if (strcmp("delete", action) == 0)
        FUN_00c57220(emitter);
    else if (strcmp("start", action) == 0)
        emitter->command = 1;
    else if (strcmp("noemit", action) == 0)
        emitter->command = 6;
    else if (strcmp("stop", action) == 0)
        emitter->command = 7;
    else if (strcmp("reset", action) == 0)
        emitter->command = emitter->command != 0 ? emitter->command : 5;
    return 1;
}
