/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_sce_kernel.h"

/* derived names: a node of the red-black tree below (leaf_00e96ef0.cpp) */
struct Node00e96ef0 {     /* derived name */
    Node00e96ef0 *left;   /* derived name */
    Node00e96ef0 *parent; /* derived name; not read here */
    Node00e96ef0 *right;  /* derived name */
    u8 color;             /* derived name; not read here */
    bool isNil;           /* derived name */
};

void FUN_00e96ef0(Node00e96ef0 *node); /* derived name: a subtree's nodes freed */

/* derived names: a map's tree, its head node allocated on its own: the
 * destructor frees every node from the root (the head's parent), points the
 * head at itself, clears the size and frees the head */
struct Tree00e96c10 { /* derived name */

    ~Tree00e96c10()
    {
        FUN_00e96ef0(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        operator delete(head);
    }

    Node00e96ef0 *head; /* +0x0 */
    size_t size;        /* +0x8 */
};

/* derived names: an event flag deleted with its holder, the handle cleared */
struct EventFlag00e96c10 { /* derived name */

    ~EventFlag00e96c10()
    {
        if (handle) {
            sceKernelDeleteEventFlag(handle);
            handle = 0;
        }
    }

    SceKernelEventFlag handle;
};

/* derived names: the class whose vtable is at 0x16be290
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e96a80):
 * a scene node (tlg_game_object016b85e0.h). Its complete destructor
 * FUN_00e96c10 is its members' destructors, last first (the body is empty):
 * the block at +0x2f8, the event flags at +0x2e8 and +0x2d8, the tree at
 * +0x288, the block at +0x268, the references at +0x260 and +0x258, the
 * array at +0x240 and the reference at +0x238, then the scene node's
 * destructor as a tail call. FUN_00e96ed0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable.
 * The members' types beyond their teardown are not traced. */
class Object016be290 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016be290();

  private:
    Ref00503fb0<Object016b9108> reference238; /* +0x238 */
    Object0134f620 references240;             /* +0x240 */
    Ref00503fb0<Object016b9108> reference258; /* +0x258 */
    Ref00503fb0<Object016b9108> reference260; /* +0x260 */
    OwnedBlock05943280 block268;              /* +0x268 */
    u8 unknown270[0x18];
    Tree00e96c10 tree288; /* +0x288 */
    u8 unknown298[0x40];
    EventFlag00e96c10 flag2d8; /* +0x2d8 */
    u8 unknown2e0[0x8];
    EventFlag00e96c10 flag2e8; /* +0x2e8 */
    u8 unknown2f0[0x8];
    OwnedBlock05943280 block2f8; /* +0x2f8 */
};

Object016be290::~Object016be290() {}
