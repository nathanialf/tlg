/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_table01352a50.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_objectlist.h"

/* derived names: the elements of the two lists, linked at +0x28 and +0x30
 * (0x13ac043, 0x13ac04d); not traced */
class Element013ac000;
class Element013ac4f0;

/* derived names: a list emptied (each object of its first two chains
 * unlinked and released, the array cleared under the lock), one instance
 * for each element class */
void FUN_013ac000(ObjectList00ce2900<Element013ac000> *self); /* derived name */
void FUN_013ac4f0(ObjectList00ce2900<Element013ac4f0> *self); /* derived name */

/* derived names: the object at +0xf8 of FUN_00c36a80's owner, deleted
 * there after reset() (held in line at 0xc38e9d): a table of 32 buckets
 * and the two lists after it. The destructor resets it, then the members
 * go in reverse order: the lists' blocks given back, then the table
 * (emptied again when it holds entries, its blocks freed). */
class Object00ca7660 /* derived name */
{
  public:
    Object00ca7660();
    ~Object00ca7660();

    void reset() /* derived name */
    {
        FUN_013ac000(&list120);
        FUN_013ac4f0(&list158);
        table.clear();
    }

  private:
    NameTable<TableEntry01352a50, 32> table;     /* +0x0 */
    ObjectList00ce2900<Element013ac000> list120; /* +0x120 */
    ObjectList00ce2900<Element013ac4f0> list158; /* +0x158 */
};

/* derived name: the command "modifier" (the object at 0x17ac7c0, its
 * vtable 0x16d7610) added to the game's commands unless one of that name is
 * there (FUN_00c521e0 adds one) */
extern Command05938c40 D_17ac7c0;

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* the constructor (0xca74d0): empty, and the command "modifier" registered */
Object00ca7660::Object00ca7660()
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!FUN_013a2c70(game->commands, "modifier", &found))
        FUN_00c521e0(game->commands, "modifier", &D_17ac7c0);
}

Object00ca7660::~Object00ca7660()
{
    reset();
}
