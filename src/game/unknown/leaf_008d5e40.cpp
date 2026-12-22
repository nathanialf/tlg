/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_block.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: the file system the game reads through (+0x28 of the
 * game), as leaf_00c89850.cpp has it: a whole file read into a block, its
 * size returned through the pointer, null when there is none */
class FileSystem008d5e40 /* derived name */
{
  public:
    virtual void slot0();                                /* not traced */
    virtual void slot1();                                /* not traced */
    virtual char *readFile(const char *path, u32 *size); /* slot 2, derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    FileSystem008d5e40 *fileSystem; /* +0x28 */
};

extern Object05938c40 *D_5938c40;

/* the C library's bounds-checked copy (C11 Annex K): the destination's size
 * before the source (import 5Xa2ACNECdo, named by tools/nid_names.py) */
extern "C" int strcpy_s(char *dst, size_t size, const char *src);

/* derived names: a script C function: the file its first argument names
 * (its first 1024 bytes) read as fields split at '|' (a '"' or a line's end
 * read as one), each trimmed of spaces at both ends; the field after the
 * one "maya_file" is returned to the script as a table { [1.0] = it,
 * [2.0] = it } (empty strings when there is none). The block is given
 * back only when the file was not empty. */
int FUN_008d5e40(lua_State *state) /* derived name */
{
    const char *path = state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0;
    char name[0x400];
    char first[0x400];
    char second[0x400];
    first[0] = 0;
    second[0] = 0;
    u32 size;
    char *buffer = D_5938c40->fileSystem->readFile(path, &size);
    if (buffer) {
        if (size > 0x400)
            size = 0x400;
        size_t i;
        for (i = 0; i < size; ++i) {
            char c = buffer[i];
            if (c == '"' || c == '\n')
                c = '|';
            buffer[i] = c;
        }
        /* the end's index as an int (0x8d5ef8, 0x8d5f13: sign-extended, where
         * the loop's is not) */
        buffer[int(i)] = 0;
        if (size != 0) {
            int found = 0;
            for (char *token = strtok(buffer, "|"); token; token = strtok(0, "|")) {
                int length = strlen(token);
                while (length > 0 && token[length - 1] == ' ')
                    --length;
                token[length] = 0;
                int start = 0;
                while (token[start] == ' ')
                    ++start;
                if (start != 0) {
                    const char *text = &token[start];
                    const size_t textLength = strlen(text);
                    memmove(token, text, textLength);
                    token[textLength] = 0;
                }
                if (found) {
                    strcpy_s(name, sizeof name, token);
                    strcpy_s(first, sizeof first, name);
                    strcpy_s(second, sizeof second, token);
                    break;
                }
                found = strcmp("maya_file", token) == 0;
            }
            releaseBlock(buffer);
        }
    }
    FUN_00d91880(state, 2, 0);
    pushNumber(state, 1.0f);
    pushString(state, first);
    setTable(state);
    pushNumber(state, 2.0f);
    pushString(state, second);
    setTable(state);
    return 1;
}
