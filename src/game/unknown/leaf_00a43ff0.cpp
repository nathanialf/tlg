/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1e98.h"
#include "tlg_game_object05945a38.h"

/* derived name: the pointer to the one object (the script functions read
 * it, leaf_00a44f20.cpp and its neighbours) */
extern Object016b1e98 *D_5827b50;
extern Type00503fb0 *D_59459e8; /* derived name: the type of the file cache's object */

void FUN_00850590(); /* derived name: not traced */

/* The constructor (FUN_00a43660): a task of group 10 and id 0xbd; the
 * members, then the mutex made, the first and the last list emptied, the
 * four query results reset, two arrays of references emptied to no
 * capacity, the object the files are cached in made under its name, the
 * links dropped and the object left in the pointer at 0x5827b50. */
Object016b1e98::Object016b1e98(const Name &name)
    : Object016c81c0(name, 0xff2222ff, 10, 0xbd), debugFlagChanged(0), debugFlag(0), text(0),
      cursor(0), position(0), size(0)
{
    mutex.create("sndtaskmgrMutex");
    FUN_0138c3b0(&listb8);
    for (int i = 0; i < 4; ++i)
        members5c20[i].reset();
    FUN_0138c3b0(&list1d0);
    references358.clear(0);
    references370.clear(0);
    held5f28.set(D_5945a38->object(Name("__SoundFileCache", false), D_59459e8));
    held238.clear();
    D_5827b50 = this;
    FUN_00850590();
}

/* derived name: the complete destructor: the two arrays at +0x5be8 and
 * +0x5c00 emptied to no capacity, the reference at +0x5f28 emptied (the
 * exchange with 0), the mutex destroyed and the pointer at 0x5827b50
 * cleared; then the members released, last first, and Object016c81c0's
 * complete destructor (the tail jump to 0xd687e0). FUN_00a44a90 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b1e98::~Object016b1e98()
{
    values5be8.clear();
    values5c00.clear();
    held5f28.clear();
    mutex.destroy();
    D_5827b50 = 0;
}
