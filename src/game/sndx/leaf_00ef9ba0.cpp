/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived name: the API trace's own masks, one for each log channel of
 * D_179efa0 (four: FUN_00eb45d0 sets 0x179efa0 to 0x179efac): an API
 * part's bit set here lets the same bit of the log mask print its calls (a
 * part outside the trace bits, as 0x100000, has no other way). No code of
 * the executable writes it (set from a debugger); the whole-program link made
 * it local and folded every read to 0 (tlg_sndx_trace.h).
 * What the bytes fix: a use of the callers' mask survives dead-argument
 * elimination (every caller still passes it, `mov esi, 0x1000`) and then
 * folds away (the trace never reads it and leaves rdi unset), which is an AND
 * of the mask with an element of a never-written variable: the element is
 * replaced by 0 (GlobalOpt) and the AND folds only after dead-argument
 * elimination has kept the argument; the element is u32 because the AND is 32 bits
 * wide. What is chosen here and not in the bytes (every read is folded): the
 * length 4 (one per log channel, as D_179efa0) and the index 0 (channel 0's
 * log mask, the one the trace tests). The call sites that still pass the
 * mask: 48 in 32 functions (every call of 0xef9ba0 in the base). Made local
 * by its row in config/local_data.base.txt (docs/DECISIONS-2.md D101). */
u32 sndxTraceMasks[4]; /* derived name */

static const u32 kSndxTraceAll = 0x7f00; /* derived name: the parts' trace bits, 0x100 to 0x4000 */

void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...); /* derived name */
void FUN_00ed2cc0(char *buffer, size_t, const char *format, ...);      /* derived name */

/* derived name: at most size - 1 characters of `from` and their end */
static inline void sndxTraceCopy(char *to, const char *from, size_t size) /* derived name */
{
    --size;
    to[size] = 0;
    while (size != 0 && *from) {
        *to++ = *from++;
        --size;
    }
    if (size != 0)
        *to = 0;
}

/* derived name: `from` after the text of a 256-byte buffer */
static inline void sndxTraceAppend(char *text, const char *from) /* derived name */
{
    size_t length = 0;
    if (*text) {
        do
            ++length;
        while (text[length]);
    }
    if (length < 0x100)
        sndxTraceCopy(text + length, from, 0x100 - length);
}

/* derived name: the decimal number at the format's place, 0 when none */
static inline long sndxTraceNumber(const char *&format) /* derived name */
{
    long number = 0;
    while ((u8)(*format - '0') < 10) {
        number = number * 10 + (*format - '0');
        ++format;
    }
    return number;
}

/* derived name: the trace of an API call: "$caller:$result=name " and one
 * item for each letter of `format` (spaces and '&' skipped): H and R an int
 * in hex, P and S a pointer, B a bool, F a float (F64 a double), I, U and X a
 * signed, an unsigned and a hex integer of 8, 16, 32 or 64 bits, M<n> n
 * bytes of memory, T a text; any other letter ends the trace unprinted. The
 * line is printed when the log mask holds one of the trace bits (0x7f00). */
// NONMATCHING: first draft, one compile: 3031 bytes for 2967, 49 of 729, the frame 0x208 for
// 0x1e8 (registers from the prologue on). The base's callers leave the first argument unset and
// pass the mask, which the base's body does not read either: with both unread here the link
// stage drops both at the callers (round 922D's notes)
void FUN_00ef9ba0(int, u32 mask, void *caller, int result, const char *name, const char *format,
                  ...) /* derived name */
{
    char text[256];
    va_list args;
    FUN_00ed2c10(text, sizeof(text), "$%p:$%x=%s ", caller, result, name);
    va_start(args, format);
    while (*format) {
        char letter;
        do
            letter = *format++;
        while (letter == ' ');
        while (letter == '&')
            letter = *format++;
        switch (letter) {
        case 'H':
        case 'R':
            FUN_00ed2cc0(text, sizeof(text), "$%x ", va_arg(args, int));
            break;
        case 'P':
        case 'S':
            FUN_00ed2cc0(text, sizeof(text), "$%x ", va_arg(args, void *));
            break;
        case 'B':
            sndxTraceAppend(text, va_arg(args, int) ? "true " : "false ");
            break;
        case 'F':
            if (sndxTraceNumber(format) == 64)
                FUN_00ed2cc0(text, sizeof(text), "%f ", va_arg(args, double));
            else
                FUN_00ed2cc0(text, sizeof(text), "%f ", (double)(float)va_arg(args, double));
            break;
        case 'I': {
            const long bits = sndxTraceNumber(format);
            if (bits == 64)
                FUN_00ed2cc0(text, sizeof(text), "%lld ", va_arg(args, s64));
            else if (bits == 16)
                FUN_00ed2cc0(text, sizeof(text), "%d ", (s16)va_arg(args, int));
            else if (bits == 8)
                FUN_00ed2cc0(text, sizeof(text), "%d ", (s8)va_arg(args, int));
            else
                FUN_00ed2cc0(text, sizeof(text), "%d ", va_arg(args, int));
            break;
        }
        case 'M': {
            long count = sndxTraceNumber(format);
            const u8 *bytes = va_arg(args, const u8 *);
            if (bytes) {
                sndxTraceAppend(text, "$");
                for (; count != 0; --count)
                    FUN_00ed2cc0(text, sizeof(text), "%02X", *bytes++);
                sndxTraceAppend(text, " ");
            } else {
                sndxTraceAppend(text, "NULL ");
            }
            break;
        }
        case 'T': {
            const char *string = va_arg(args, const char *);
            if (string)
                FUN_00ed2cc0(text, sizeof(text), "\"%s\" ", string);
            else
                sndxTraceAppend(text, "NULL ");
            break;
        }
        case 'U': {
            const long bits = sndxTraceNumber(format);
            if (bits == 64)
                FUN_00ed2cc0(text, sizeof(text), "%lld ", va_arg(args, u64));
            else if (bits == 16)
                FUN_00ed2cc0(text, sizeof(text), "%d ", (u16)va_arg(args, int));
            else if (bits == 8)
                FUN_00ed2cc0(text, sizeof(text), "%d ", (u8)va_arg(args, int));
            else
                FUN_00ed2cc0(text, sizeof(text), "%d ", va_arg(args, int));
            break;
        }
        case 'X': {
            const long bits = sndxTraceNumber(format);
            if (bits == 64)
                FUN_00ed2cc0(text, sizeof(text), "$%llx ", va_arg(args, u64));
            else if (bits == 16)
                FUN_00ed2cc0(text, sizeof(text), "$%x ", (u16)va_arg(args, int));
            else if (bits == 8)
                FUN_00ed2cc0(text, sizeof(text), "$%x ", (u8)va_arg(args, int));
            else
                FUN_00ed2cc0(text, sizeof(text), "$%x ", va_arg(args, u32));
            break;
        }
        default:
            return;
        }
    }
    va_end(args);
    sndxTraceAppend(text, "\n");
    if (D_179efa0 & (kSndxTraceAll | (mask & sndxTraceMasks[0])))
        printf("%s", text);
}
