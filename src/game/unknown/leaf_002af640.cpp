/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016c7268.h"
#include "tlg_game_string01331840.h"

extern const Type00503fb0 *D_57cb848; /* derived name: Ai2VolumeEntity's type (regs) */
extern const Type00503fb0 *D_581cb60; /* derived name: Volume's type (regs) */
extern Type00503fb0 *D_59453d8;       /* derived name: Model's type (regs) */
extern Type00503fb0 *D_5945fa0;       /* derived name: OverlapSensorExt's type (regs) */

/* func_00c64800.cpp's name the script's text is posted under */
extern Name D_59396f8;

/* FUN_002af640 (tlg_game_object016a7ea8.h): the script's function `name`
 * called with four strings, posted as a text message under the name at
 * 0x59396f8 (as FUN_00aa9e70 posts its own): the name of the volume's
 * sensor (mode 0) or of its child volume (mode 1), the entry's first name,
 * the name of the model the volume entity is under, and the entry's second
 * name; nothing without the sensor or the model */
void Object016a7ea8::FUN_002af640(const Name &name, const Entry *entry)
{
    if (!entry || !name.index)
        return;
    const char *first = entry->first.string();
    const char *second = entry->second.string();
    const char *volume = 0;
    switch (mode280) {
    case 0:
        if (Object01343880 *sensor = component(D_5945fa0))
            volume = sensor->name.string();
        break;
    case 1:
        if (Object016b85e0 *child = FUN_00c57870(this, D_581cb60, 0))
            volume = child->name.string();
        break;
    }
    if (!volume)
        return;
    if (!parent || !parent->isKindOf(D_57cb848))
        return;
    Object016b85e0 *model = parent->parent;
    if (!model || !model->isKindOf(D_59453d8))
        return;
    const char *modelName = model->name.string();
    String01331840 call("%s( \"%s\" , \"%s\" , \"%s\" , \"%s\" )\n", name.string(), volume, first,
                        modelName, second);
    Object016c7268 message(D_59396f8, Name(), Name(), call.text);
    Dispatcher00c644d0 *dispatcher = D_5938c40->links;
    Object016c7268 *copy = new Object016c7268(message);
    FUN_00c644d0(dispatcher, copy);
    if (copy->references == 0 || copy->references == RELEASED)
        delete copy;
}
