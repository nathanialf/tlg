/* src/game/: the game's main() (0x1afd70), called by the CRT's start at 0xa0
 * (docs/NOTES.md); the name is the fact of its banner, "trico main()
 * start...". */
#include "tlg_libc.h"
#include "tlg_game_object013b3a80.h"

extern const char D_155cda0[55]; /* the banner's rule */
extern const char D_155cde0[24]; /* "  trico main() start..." */
extern const char D_15b24e0[3];  /* "-M" */
extern const char D_15bf945[6];  /* "trico" */

/* derived name: runs the game over its arguments (0xc4fdb0) */
void FUN_00c4fdb0(Object013b3a80 *game, int argc, char **argv);

/* The banner, then the arguments with two more appended, then the game object
 * built on the stack and run until it returns. */
// NONMATCHING: mini with leaf_013b3a80.cpp 63/65, the zero vector for +0x17d8
// materialised before memset's first argument (the base: after it)
int main(int argc, char *argv[])
{
    puts(D_155cda0);
    puts(D_155cde0);
    puts(D_155cda0);

    char *args[32];
    memcpy(args, argv, sizeof(char *) * argc);
    args[argc++] = const_cast<char *>(D_15b24e0);
    args[argc++] = const_cast<char *>(D_15bf945);

    Object013b3a80 game;
    FUN_00c4fdb0(&game, argc, args);
    return 0;
}
