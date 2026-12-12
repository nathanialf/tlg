/* src/game/anzu_assert.cpp: the engine's report of a failed check
 * (tlg_game_assert.h). It has no address of its own in the base: the link
 * inlines it at each of its 377 sites, where the handler's null test
 * (0x5ace510) and FUN_00b8a440's body sit behind the formatted message. */
#include "tlg_types.h"

#include "tlg_game_assert.h"

void AnzuAssertFailed(const char *file, long line, const char *function, const char *condition)
{
    char message[512];
    snprintf(message, sizeof(message), "%s(%ld): %s() ASSERT(%s)", file, line, function, condition);
    if (D_5ace510)
        D_5ace510(message, "ASSERT");
    else
        puts(message);
}

/* The report of a failed check with a message (FUN_00f1a2e0): the message's
 * format and its arguments formatted after the expression, inside the
 * ASSERT( ) with a quote before it and the closing parenthesis after (the
 * strings at 0x15c50a7, 0x14c43b2), the cursor advanced by each
 * snprintf/vsnprintf's count and the rest of the 512 bytes left to the
 * next; then the handler or puts, as above. A variadic function is not
 * inlined: the base keeps it at its own address, called from its one site,
 * JsBuffer::Initialize's check (FUN_012ff2f0, 0x12ff687, "immutable" buffers
 * need initial data). */
// NONMATCHING: module only: the base's body has the site's constants (the file, line 37, "Initialize",
// the expression and the format) in place of its five named parameters, the link's IPSCCP over its one
// caller (FUN_012ff2f0, unwritten), which then passes nothing but al = 0 (DeadArgumentElimination), and
// FUN_00b8a440's body inlined for the handler (D_5ace510, stored once).
void AnzuAssertFailedMessage(const char *file, long line, const char *function,
                             const char *condition, const char *format, ...)
{
    char message[512];
    char *cursor = message;
    cursor += snprintf(cursor, sizeof(message), "%s(%ld): %s() ASSERT(%s, \"", file, line, function,
                       condition);
    va_list args;
    va_start(args, format);
    cursor += vsnprintf(cursor, message + sizeof(message) - cursor, format, args);
    va_end(args);
    snprintf(cursor, message + sizeof(message) - cursor, ")");
    if (D_5ace510)
        D_5ace510(message, "ASSERT");
    else
        puts(message);
}
