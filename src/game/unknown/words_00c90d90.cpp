/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_words00c90d90.h"

/* derived name: made from a text. No address in the base: the link inlines
 * it at every one of its sites. */
Words00c90d90::Words00c90d90(const char *text) : items(), count(0)
{
    if (text)
        split(text);
}

/* derived name: the text copied and cut into its words: every space
 * written over, a word's start kept until there are 32. The pointer moves
 * on with the store over a space (`lea rbx, [rbx+1]` after the next
 * character's read, 0x13a2f8e). */
void Words00c90d90::split(const char *text)
{
    strcpy(line, text);
    char *p = line;
    char c = *p;
    while (c != '\0') {
        while (c != '\0' && isSpace00c90d90(c)) {
            *p++ = '\0';
            c = *p;
        }
        if (c != '\0') {
            items[count++] = p;
            for (c = *p; c != '\0' && !isSpace00c90d90(c); c = *++p) {}
        }
        if (count == 32)
            break;
    }
    *p = '\0';
}
