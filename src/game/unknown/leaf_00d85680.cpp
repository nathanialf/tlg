/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_item00d85230.h"
#include "tlg_game_object016bad40.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

/* the hash of a path's file name (leaf_00d84ba0.cpp) */
u32 FUN_00d84ba0(const char *path); /* derived name */

/* derived name: the class whose vtable is at 0x16bad10, the hook of
 * Object016bad40's type */
class Object016bad10;

/* derived name: slot 2 of the vtable at 0x16bad10 (0x16bad30; it does not
 * read its object): once the class has handed its references out (its state
 * 2), each object that took one is named "<the node's name>_<the
 * reference's number>", at +0x454 and on the object at +0x470, and its key
 * made again from its own name, in the object and in the class's keys */
// NONMATCHING: 160/170 opcodes, 753 bytes for 762 in a mini whose three sibling rows are equal
// (4 compiles). One cause: the base holds the gathered array's data pointer in r13 over the outer
// loop (0xd8573b), the build loads it again at each pass, behind the inner loop's own test of the
// count, which only the link's GVN folds. With the count in a local the pointer is held, but
// the test folds before the inner loop is rotated and that loop's shape is lost.
void FUN_00d85680(Object016bad10 *, Object016bad40 *owner) /* derived name */
{
    if (owner->unknown68 != 2)
        return;
    Array01343a80<Object016b9108 *> objects;
    FUN_00d85ad0(owner->node->parent, &objects, true);
    const char *nodeName = owner->node->name.string();
    if (objects.size() != 0) {
        for (unsigned i = 0; i < owner->record38.size(); ++i) {
            const u32 key = owner->array50.at(i);
            Item00d85230 *found = 0;
            for (unsigned j = 0; j < objects.size(); ++j) {
                Item00d85230 *item = static_cast<Item00d85230 *>(objects.at(j));
                if (item->key458 == key) {
                    found = item;
                    break;
                }
            }
            if (!found)
                continue;
            {
                char text[1024];
                sprintf(text, "%s_%d", nodeName, i);
                const Name name(Name::intern(text));
                found->name454 = name;
                if (found->object470 && !(found->object470->name == name))
                    FUN_00cbc2d0(D_5945a38, found->object470, name);
            }
            const u32 made = FUN_00d84ba0(found->name.string());
            found->key458 = made;
            owner->array50.at(i) = made;
        }
    }
}
