/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016a7950.h"

/* derived names: a command line's words: the line copied whole (1 KiB) and
 * cut at its spaces, up to 32 words; the words and their count cleared when
 * it is made, the text not */
struct Words00228a80 { /* derived name */

    Words00228a80() : words(), count(0) {}

    /* the line copied, then cut at its spaces: the character carried from
     * each read to the next test; a space is cleared and passed, a word is
     * entered and scanned to its end, then the count tested */
    void split(const char *line)
    {
        strcpy(text, line);
        char *p = text;
        for (char c = *p; c;) {
            if (c == ' ') {
                *p = '\0';
                c = *++p;
            } else {
                words[count++] = p;
                for (c = *p; c && c != ' '; c = *++p) {}
                if (count == 32)
                    break;
            }
        }
        *p = '\0';
    }

    /* the number of words, unsigned (`cmp ebx, 2; jb` at 0x228b8e) */
    unsigned size() const
    {
        return count;
    }

    char text[0x400];
    char *words[32];
    int count;
};

/* derived names: an object of the type D_57d49c0 points to; its slot 15 is
 * called before it is taken out of its node (FUN_00c5a160) */
class Ai00228a80 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();  /* derived name */
    virtual void slot10(); /* derived name */
    virtual void slot11(); /* derived name */
    virtual void slot12(); /* derived name */
    virtual void slot13(); /* derived name */
    virtual void slot14(); /* derived name */
    virtual void slot15(); /* derived name */
};

extern const Type00503fb0 *D_57d49c0; /* derived name: the object's type (leaf_00236cb0.cpp) */

/* "ai removeAI <name>": the object the name names, of the type at D_57d49c0,
 * has its slot 15 run and is taken out of its node; 1 for an "ai" line of
 * three words, 0 for anything else, with a message for an "ai" line that is
 * not "removeAI" */
// NONMATCHING: single-unit 9/167 at 585 bytes against 646; in a mini with func_00503fb0.cpp,
// leaf_00c831d0.cpp and func_00cbb000.cpp 25/167 at 602 (the log's first argument dropped, kindOf
// and the thread's flag inlined as the base). Round 1351B: the character carried to the loop's
// top and the space's path as the base's (`mov byte [rbx], 0; mov al, [rbx+1]`), the word count
// unsigned (`cmp ebx, 2; jb`, now equal). Left: the scan merges its two tests (`or cl, 0x20; cmp
// ecx, 0x20`) where the base tests zero first, then the space with 0x20 known at that exit
// (0x228b66 to 0x228b74), and the registers that follow
int Object016a7950::luaCommand(const char *line) /* derived name */
{
    Words00228a80 words;
    if (!line)
        return 0;
    words.split(line);
    if (words.size() < 2 || strcmp(words.words[0], "ai") != 0)
        return 0;
    if (strcmp(words.words[1], "removeAI") != 0) {
        FUN_00c831d0(this, "AIExtManager: luaCommand error\n");
        return 0;
    }
    if (words.size() != 3)
        return 0;
    if (Ai00228a80 *ai = findNamed<Ai00228a80>(Name(Name::intern(words.words[2])), D_57d49c0)) {
        ai->slot15();
        FUN_00c5a160(ai);
    }
    return 1;
}
