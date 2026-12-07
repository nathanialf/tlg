/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_block.h"

int FUN_00c06050(Owner583950 *self, void *arg);
int FUN_00c060d0(Owner583950 *self, void *arg);
int FUN_00c06190(Owner583950 *self, Node583950 *node);
int FUN_00c06280(Owner583950 *self, void *arg);
int FUN_00c06380(Owner583950 *self, void *arg);
int FUN_00c063e0(Owner583950 *self, void *arg);
int FUN_00c06460(DeviceOwner583950 *self, Node583950 *node);
int FUN_00c06790(DeviceOwner583950 *self, Node583950 *node);
int FUN_00c069a0(Owner583950 *self, void *arg);
int FUN_00c06a20(Owner583950 *self, void *arg);
int FUN_00c06ae0(Owner583950 *self, void *arg);
int FUN_00c06ba0(Owner583950 *self, void *arg);
int FUN_00c65750(NodesOwner583950 *self, ParentNode583950Kind17 *node);
int FUN_00c658e0(NodesOwner583950 *self, ParentNode583950Kind18 *node);
int FUN_00c65a70(NodesOwner583950 *self, ParentNode583950Kind19 *node);

struct Member00c03260; /* derived name; leaf_00c03260.cpp */

void FUN_00bebb40(Member00c03260 *self); /* derived name: its teardown before the release */

/* derived names: what FUN_0058d410 walks and then lets go of: the node to
 * walk at +0x10, the list it walks over at +0x20 (a block released after
 * the walk) and an object at +0x28 torn down and released, both cleared
 * together (one 16-byte store at 0x58d6bd) */
struct Walk0058d410 { /* derived name */
    u8 unknown0[0x10];
    Node583950 *node; /* +0x10 */
    u8 unknown18[8];
    NodeList583950 *list;   /* +0x20 */
    Member00c03260 *member; /* +0x28 */
};

/* derived names: the object whose handler tables FUN_0058d410 uses, each
 * the default made on the stack when null */
struct Walker0058d410 { /* derived name */
    u8 unknown0[0x138];
    Handler583950 *handlers; /* +0x138 */
    u8 unknown140[0x10];
    Handler583950 *valueHandlers; /* +0x150 */
};

/* derived names: the 'XAER' owner FUN_0058d410 builds, 0x100 bytes: no
 * parent code, the second table at +0xf0 (where the walk handlers'
 * owners keep their device) */
struct RootOwner0058d410 : Owner583950 { /* derived name */

    RootOwner0058d410(NodeList583950 *list, Handler583950 *table, Handler583950 *valueTable)
        : Owner583950(fourCharCode('X', 'A', 'E', 'R'), 0, list, 0, table, 0),
          valueHandlers(valueTable)
    {
    }

    Handler583950 *valueHandlers; /* +0xf0 */
};

/* derived names: the walk handlers' default table (kinds 1 to 6 and 32 to
 * 40) and the default table of the values (kinds 17 to 19: FlowAbs,
 * FlowEase and the third) */
static void setWalkDefaults(HandlerTable583950 &table) /* derived name */
{
    memset(table.handlers, 0, sizeof(table.handlers));
    table.handlers[32] = reinterpret_cast<Handler583950>(FUN_00c06050);
    table.handlers[34] = reinterpret_cast<Handler583950>(FUN_00c063e0);
    table.handlers[35] = reinterpret_cast<Handler583950>(FUN_00c06460);
    table.handlers[37] = reinterpret_cast<Handler583950>(FUN_00c060d0);
    table.handlers[38] = reinterpret_cast<Handler583950>(FUN_00c06190);
    table.handlers[39] = reinterpret_cast<Handler583950>(FUN_00c06280);
    table.handlers[40] = reinterpret_cast<Handler583950>(FUN_00c06380);
    table.handlers[1] = reinterpret_cast<Handler583950>(FUN_00c06790);
    table.handlers[2] = reinterpret_cast<Handler583950>(FUN_00c069a0);
    table.handlers[5] = reinterpret_cast<Handler583950>(FUN_00c06a20);
    table.handlers[6] = reinterpret_cast<Handler583950>(FUN_00c06ae0);
    table.handlers[3] = reinterpret_cast<Handler583950>(FUN_00c06ba0);
}

static void setValueDefaults(HandlerTable583950 &table) /* derived name */
{
    memset(table.handlers, 0, sizeof(table.handlers));
    table.handlers[17] = reinterpret_cast<Handler583950>(FUN_00c65750);
    table.handlers[18] = reinterpret_cast<Handler583950>(FUN_00c658e0);
    table.handlers[19] = reinterpret_cast<Handler583950>(FUN_00c65a70);
}

/* FUN_0058d410: the walk's node handed to its handler by an 'XAER' owner
 * over the walk's list, with the walker's two tables (each the default
 * when the walker has none); then the list released and the object at +0x28
 * torn down and released, both cleared. Called three times by
 * FUN_0058c760. */
void FUN_0058d410(Walker0058d410 *walker, Walk0058d410 *walk) /* derived name */
{
    HandlerTable583950 table;
    Handler583950 *handlers = walker->handlers;
    if (!handlers) {
        setWalkDefaults(table);
        handlers = table.handlers;
    }
    HandlerTable583950 valueTable;
    Handler583950 *valueHandlers = walker->valueHandlers;
    if (!valueHandlers) {
        setValueDefaults(valueTable);
        valueHandlers = valueTable.handlers;
    }
    RootOwner0058d410 owner(walk->list, handlers, valueHandlers);
    owner.dispatch(walk->node);
    FUN_00ebf3f0(walk->list);
    if (Member00c03260 *member = walk->member) {
        FUN_00bebb40(member);
        FUN_00ebf3f0(member);
    }
    walk->list = 0;
    walk->member = 0;
}
