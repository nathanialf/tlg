/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016a7950.h"
#include "tlg_game_words00c90d90.h"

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
int Object016a7950::luaCommand(const char *line) /* derived name */
{
    Words00c90d90 words(line);
    if (words.size() < 2 || strcasecmp(words.items[0], "ai") != 0)
        return 0;
    if (strcasecmp(words.items[1], "removeAI") != 0) {
        FUN_00c831d0(this, "AIExtManager: luaCommand error\n");
        return 0;
    }
    if (words.size() != 3)
        return 0;
    if (Ai00228a80 *ai = findNamed<Ai00228a80>(Name(Name::intern(words.items[2])), D_57d49c0)) {
        ai->slot15();
        FUN_00c5a160(ai);
    }
    return 1;
}
