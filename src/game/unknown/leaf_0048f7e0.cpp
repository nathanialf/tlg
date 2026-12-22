/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* the class of the type D_58143c8 points to: FUN_007b3320 registers it at
 * 0x7b5f3b ("CharacterAttachedWork", 0x60 bytes) with these two fields and,
 * not used here, "previousParentName" at +0x24, "ornamentNames" at +0x30 and
 * "ornamentOrignalTargetFilters" at +0x48 */
class CharacterAttachedWork : public Object016b9108
{
  public:
    u8 unknown24[0x4];
    int activeOrignalTargetFilter; /* +0x28 */
    int orignalTargetFilter;       /* +0x2c */
};

extern const char D_1594000[11]; /* derived name: "Attachable" */
extern Type00503fb0 *D_58143c8;  /* derived name: CharacterAttachedWork's type */

/* derived names: the node's record under the key "Attachable" (the name
 * made, copied into the table, for the lookup and let go after it,
 * 0x48f864): each of its attributes that is a CharacterAttachedWork gets
 * the target filter FUN_0048f5e0 gives a body let go of (0xb9001b) to put
 * back, marked active (one 8-byte store, 0x48f8c5). The type is read once,
 * before the walk (0x48f877). */
void FUN_0048f7e0(Object016b85e0 *node) /* derived name */
{
    Name key(D_1594000, false);
    GameObjectExt *record = FUN_002a45c0(node, &key, 0);
    key.release();
    if (!record)
        return;
    const Type00503fb0 *workType = D_58143c8;
    for (unsigned i = 0; i < record->attributes.size(); ++i) {
        if (CharacterAttachedWork *work =
                static_cast<CharacterAttachedWork *>(kindOf(record->attributes.at(i), workType))) {
            work->activeOrignalTargetFilter = 1;
            work->orignalTargetFilter = 0xb9001b;
        }
    }
}
