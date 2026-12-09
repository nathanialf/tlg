/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include <stdarg.h>

/* derived names: a text of at most 0xff characters and its length at +0x100
 * (FUN_013709f0's String013709f0 is the same with 0x7f) */
struct String0136fb40 { /* derived name */
    char text[0x100];
    int length; /* +0x100 */
};

/* derived name: the arguments formatted after the text while it has room,
 * at most 0xff characters in all: the length grows by what vsnprintf gives,
 * or becomes 0xff when it fails (FUN_013709f0's body) */
// NONMATCHING: one instruction: the base has the format as a constant in the body
// (`lea rdx, [rip + ...]`: "_b%d") where the build reads the parameter (`mov rdx, rsi`): the link
// propagates the only caller's constant (FUN_0081e8d0, 12 KB, unwritten); the row comes with that caller in
// the module (docs/NOTES.md: "format propagated from callers by the link"). Round 1666E.
void FUN_0136fb40(String0136fb40 *string, const char *format, ...) /* derived name */
{
    if (unsigned(string->length) >= 0xff)
        return;
    va_list arguments;
    va_start(arguments, format);
    const unsigned used = string->length;
    const int added = vsnprintf(string->text + used, 0xff - used, format, arguments);
    int length = 0xff;
    if (added >= 0)
        length = string->length + added;
    string->length = length;
    va_end(arguments);
}
