/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_findnode.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector.h"

/* derived names: an entry of the list at +0x8e8 of the game's world: the
 * name a key is looked up by at +0x24, the name of the node it leads to at
 * +0x28 */
struct Link00a927d0 { /* derived name */
    u8 unknown0[0x24];
    Name key24;  /* +0x24 */
    Name name28; /* +0x28 */
};

/* the list: its entries at +0x38, their count at +0x40 (`movsxd` at
 * 0xa9286b) */
struct Links00a927d0 { /* derived name */
    u8 unknown0[0x38];
    Link00a927d0 **entries38; /* +0x38 */
    int count40;              /* +0x40 */
};

struct World00a927d0 { /* derived name */
    u8 unknown0[0x8e8];
    Links00a927d0 *links8e8; /* +0x8e8 */
};

struct Game00a927d0 { /* derived name: the object the pointer at 0x57c9390 holds */
    u8 unknown0[0x38];
    World00a927d0 *world38; /* +0x38 */
};

extern Game00a927d0 *D_57c9390;

/* the component's vector at +0x130 */
class Component00a927d0 : public Component00503fb0 /* derived name */
{
  public:
    u8 unknown_[0x130 - sizeof(Component00503fb0)];
    Vector4 vector130; /* +0x130 */
};

extern Type00503fb0 *D_5939080;       /* derived name: the scene node's type */
extern const Type00503fb0 *D_5946a58; /* derived name: the component's type */
extern Name D_58296fc;                /* derived name: the empty name (func_00a93480.cpp) */
extern Vector4 D_5829700;             /* derived name: the zero vector (func_00a93480.cpp) */

/* derived names: the vector at +0x130 of the component of D_5946a58's type
 * of the node under the scene node a name's index names, the node found by
 * the name the world's list links to `key` (the empty name when no entry
 * has that key); the zero vector when either is missing */
// NONMATCHING: (mini with func_00503fb0.cpp + func_00cbb000.cpp, 436 bytes as the base) the thread flag is read in shape B (`movzx ebx, word [r13+0x16]` before the flag's address, `xor al, 1; test al, 1`), the base's shape A (`test byte [r13+0x16], 4; jne`, `movzx; and 1; cmp 1; jne`, cookbook 1704); the same with the usable object set in a then-block (`root = named`, cookbook 1622's form). With it the world's lock holder is in r15 where the base has rbx (0xa928a1). The rest is the base's.
const Vector4 *FUN_00a927d0(unsigned index, const Name &key) /* derived name */
{
    Object016b85e0 *root = static_cast<Object016b85e0 *>(D_17ac870[index].record18);
    if (!root || !((root->flags16 & 4) || D_16dc098) || !root->isKindOf(D_5939080))
        return &D_5829700;
    const Name *name = &D_58296fc;
    Links00a927d0 *links = D_57c9390->world38->links8e8;
    for (int i = 0; i < links->count40; ++i) {
        if (key == links->entries38[i]->key24) {
            name = &links->entries38[i]->name28;
            break;
        }
    }
    Object016b85e0 *node = findNode(*name, root);
    if (!node)
        return &D_5829700;
    Component00503fb0 *component = node->component(D_5946a58);
    return component ? &static_cast<Component00a927d0 *>(component)->vector130 : &D_5829700;
}
