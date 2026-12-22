/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_smallanimalnavipointmanager.h"

/* derived name: an animal taken out of the animals under the array's lock
 * when it is there, the ones after it moved down (memmove; the elements
 * indexed unsigned, `cmp [rax+rdi*8], r15`, the index tested `js`:
 * indexOf()); called at 0x500c21 and 0x5016f2 */
void SmallAnimalNaviPointManager::FUN_00507e10(Object016aaa40 *animal)
{
    animalsd8.lock.lock();
    int index = animalsd8.indexOf(animal);
    if (index >= 0)
        animalsd8.removeAt(index);
    animalsd8.lock.unlock();
}
