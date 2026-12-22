/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_charactersensorext.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_links00aabe40.h"
#include "tlg_game_name.h"
#include "tlg_game_names057d3430.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016a98a8.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_objectarray.h"
#include "tlg_game_playerinterest.h"

/* the names func_00abc0a0.cpp's static initializer makes ("Helmet" and
 * "B_bhv_SD_2F") */
extern Name D_582ab94;
extern Name D_582ab98;

struct Settings057c9390 { /* derived name */
    u8 unknown0[0x38];
    int unknown38; /* +0x38: chooses the buttons (FUN_003f4c10 tests it for 1 or 13, 0x3f4c6d) */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x100];
    Settings057c9390 *unknown100; /* +0x100 */
    Object016b1c18 *unknown108;   /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */
extern Type00503fb0 *D_57cb390;       /* derived name: Ai2VolumeObject's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

/* derived name: the button each of the listed names is used with
 * (findListedName's place), a row for each setting */
static const int D_14efa40[2][6] = {{13, 13, 13, 13, 1, 13}, {1, 1, 1, 1, 1, 0}};

/* derived names: true when the interest's sub type is "Helmet", the player's
 * sensor has its trigger attached and is found by a soldier, the int at
 * +0x2d4 of the shared record is clear, and the node's component of the type
 * at 0x5814678 holds the name "B_bhv_SD_2F" at an index its other array
 * reaches */
int FUN_00aba730(const Object016a98a8 *sensor, const Object00aabe40 *interest) /* derived name */
{
    const CharacterSensorExt *component;
    if (interest->gameObjectExt.get()->name58 == D_582ab94 &&
        sensor->record160.names.triggerAttached &&
        !D_57c9390->unknown108->GameProgress.get()->HaveColorSpray &&
        sensor->record160.names.findBySoldier && sensor->node &&
        (component = static_cast<const CharacterSensorExt *>(sensor->node->component(D_5814678))) &&
        component->holds(D_582ab98))
        return 1;
    return 0;
}

/* derived name: the first volume of a name among a list's */
static const Object016a7ea8 *findVolume(const ObjectArray *volumes, const Name &name)
{
    for (unsigned i = 0; i < volumes->objects.size(); ++i) {
        const Object016b85e0 *volume = volumes->objects.at(i);
        if (volume->isKindOf(D_57cb390) && name == volume->name210)
            return static_cast<const Object016a7ea8 *>(volume);
    }
    return 0;
}

/* derived names: the nodes the volume of a name holds the names of, each
 * whose interest the player knows (recognition flags 1 and 4), may use, sees
 * and need not leave to another, appended to `found` once; a listed name
 * only where its button is the one asked for (called by FUN_003ef750,
 * FUN_003f4c10 and FUN_00abacd0 for each of a state's volume names) */
void FUN_00aba840(Array05943280<Object016b85e0 *> *found, const Object016a96d0 *player,
                  const Object016a98a8 *sensor, const Name &volumeName, int button)
{
    if (!player)
        return;
    const Object016a7ea8 *volume =
        findVolume(static_cast<const ObjectArray *>(player->objectArray.get()), volumeName);
    if (!volume)
        return;
    for (unsigned i = 0; i < volume->names250.size(); ++i) {
        Object016b85e0 *node = findNamed<Object016b85e0>(volume->names250.at(i), D_5939080);
        if (!node)
            continue;
        const Link00aabe40 *link =
            static_cast<const Links00aabe40 *>(player->interestSystem.get())->find(node->name);
        if (!link)
            continue;
        const Object00aabe40 *interest = findNamed<Object00aabe40>(link->value, D_582a300);
        if (!interest || !(interest->recognitionFlags & 1) || !FUN_00aba0f0(player, interest) ||
            !(interest->recognitionFlags & 4) || FUN_00aba240(player->node, interest) ||
            FUN_00aba610(interest) || FUN_00aba730(sensor, interest))
            continue;
        bool listed = false;
        const int place = findListedName(interest->gameObjectExt.get()->name58, &listed);
        if (listed && D_14efa40[D_57c9390->unknown100->unknown38 != 0][place] != button)
            continue;
        if (!found->contains(node))
            found->push(node);
    }
}
