/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_string01342e50.h"
#include "tlg_game_text01389ef0.h"

/* derived names: a trophy's progress told to the trophy system: the message
 * "Trophy.<name>.achieve", "TrophySystem" and the number, posted to the
 * dispatcher of the object at 0x5938c40 */
// NONMATCHING: 720 bytes both, 176 of 179 instructions in place (round 2776C), three moves a place
// away and every register the base's: `mov r13d, r15d` (0xa1ce2b) stands behind the name table's
// lea in the base, `mov r15d, r12d` (0xa1ce56) behind the spill to [rbp-0x180], and the message's
// `mov rsi, rbx` (0xa1ce8c) ahead of the first copy's `lock inc`, as in FUN_0088b2b0
void FUN_00a1cd10(const char *name, int progress) /* derived name */
{
    Dispatcher00c644d0 *links = D_5938c40->links;
    String01342e50 text;
    text.format("Trophy.%s.achieve", name);
    Name trophy(text);
    Name system("TrophySystem");
    Text01389ef0 number;
    number.format("%d", progress);
    Name value(number.text[0] ? FUN_013baad0(number.text, FUN_013bad90(number.text),
                                             strlen(number.text), false)
                              : 0);
    links->post(trophy, system, value);
}
