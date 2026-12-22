/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b3a88.h"
#include "tlg_game_object016c81c0.h"

/* slot 5 (FUN_01332270): while the game's step time is above zero, under
 * the lock of the small animals' array, each animal handed the time through
 * slot 19, the count read again after each call; then, last first, the
 * node of each animal that is being removed taken out of the scene; then
 * bit 0 of each collected volume's flags set and the volumes' references
 * dropped, the block given back through the owner its header names */
void Object016c6148::slot5()
{
    const float elapsed = D_5938c40->unknown19c;
    if (elapsed <= 0.0f)
        return;
    SmallAnimalNaviPointManager *manager = D_57c9390->smallAnimals();
    manager->animalsd8.lock.lock();
    for (unsigned i = 0; i < manager->animalsd8.size(); ++i)
        manager->animalsd8.at(i)->slot19(elapsed);
    manager->animalsd8.lock.unlock();
    for (int i = manager->animalsd8.size(); i > 0; --i) {
        Object016aaa40 *animal = manager->animalsd8.at(i - 1);
        if (animal->removing())
            FUN_00c57220(animal->node);
    }
    for (unsigned i = 0; i < manager->volumes150.size(); ++i) {
        Counted007262a0 *volume = manager->volumes150.at(i);
        volume->setFlags(volume->flags() | 1);
    }
    manager->volumes150.clearOwned();
}
