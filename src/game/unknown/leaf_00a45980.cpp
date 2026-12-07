/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: the script C function "Sound_LoadCSV" (its usage
 * "Sound_LoadCSV(path)"; FUN_00a44ab0's registration through FUN_00c87e30,
 * lea at 0xa44bcb): reads the file at the path through slot 2 of the file
 * system at +0x28 of the object the pointer at 0x5938c40 holds into the text
 * at +0x5b90 of the object the pointer at 0x5827b50 holds (its size at
 * +0x5ba4), drops the line feeds and makes each carriage return a '|', then
 * cuts the text at the '|'s, trims the spaces at each end of each piece and
 * appends the pieces to the strings Sound_GetCSV (FUN_00a45c20) reads.
 * Pushes whether the file was read and was not empty; one result. The types
 * are not traced beyond these fields. */
class Files05938c40 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    /* the whole file at a path, its size stored through size (FUN_00e5b7e0's slot 2) */
    virtual void *slot2(const char *path, u32 *size); /* derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    Files05938c40 *files; /* +0x28 */
};

struct Object05827b50 { /* derived name */
    u8 unknown0[0x5b90];
    char *text;                          /* +0x5b90: the file's bytes */
    char *cursor;                        /* +0x5b98: where the next piece is cut from */
    int position;                        /* +0x5ba0: Sound_GetCSV's */
    unsigned size;                       /* +0x5ba4: the file's size */
    Array05943280<const char *> strings; /* +0x5ba8 */
};

extern Object05938c40 *D_5938c40;
extern Object05827b50 *D_5827b50;

// The strings appended through pushOwned(): their growth looks the old block's owner up with a
// null default (`movzx ecx, byte [rsi-0x10]; mov edi, 0; cmp ecx, 0xa; jne`). The character
// index is declared before the length: the base zeroes it first (`xor edx, edx; xor ecx, ecx`
// at 0xa459fd), the loop's phis in reverse declaration order (cookbook 17941).
int FUN_00a45980(lua_State *state) /* derived name */
{
    const char *path = state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0;
    Object05827b50 *list = D_5827b50;
    bool loaded = false;
    list->text = static_cast<char *>(D_5938c40->files->slot2(path, &list->size));
    if (list->text) {
        list->cursor = list->text;
        unsigned i = 0;
        int length = 0;
        for (; i < list->size; ++i) {
            unsigned char c = list->cursor[i];
            if (c == '\n')
                continue;
            if (c == '\r') {
                list->cursor[length++] = '|';
                continue;
            }
            list->cursor[length++] = c;
        }
        list->cursor[length] = 0;
        if (list->size) {
            list->cursor = list->text;
            loaded = true;
            while (char *line = strtok(list->cursor, "|")) {
                int end = strlen(line);
                while (end > 0 && line[end - 1] == ' ')
                    --end;
                line[end] = 0;
                int start = 0;
                while (line[start] == ' ')
                    ++start;
                if (start != 0)
                    strcpy(line, line + start);
                list->strings.pushOwned(line);
                list->cursor = 0;
            }
        }
    }
    pushBoolean(state, loaded);
    return 1;
}
