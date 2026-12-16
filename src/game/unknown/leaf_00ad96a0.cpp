/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016cb108.h"

/* the class's name table at 0x582d7c0 (its entries and its count read
 * through it: `mov r13d, [0x582d7c8]`, `mov r12, [0x582d7c0]`), its
 * parameter table at 0x582d7d0, and the count of live objects at
 * 0x582d7b8 (FUN_00ad9440) */
extern NameTable016cb108 D_582d7c0[1];
extern Parameter01358c30 D_582d7d0[1];
extern int D_582d7b8;

/* MiscPaVariableExt (registered: the type at 0x582d7b0, 0x188 bytes,
 * parent PaVariableExt, FUN_009c42e0 at 0x9e1a05): no fields of its own.
 * Its vtable is at 0x16b3b68 (slot 0 its complete destructor 0xad96a0, own
 * body empty, so the base destructor 0x1358d70 runs as a tail call; slot 1
 * (0xad96b0) the deleting destructor calling 0x1358d70 before operator
 * delete); the destructor is the key function, so this file emits the
 * vtable. */
class MiscPaVariableExt : public PaVariableExt
{
  public:
    /* inlined in the creator FUN_00ad9440 (0xad955f to 0xad965e): the
     * base's constructor 0x13589f0 a call, the vptr, then the tables
     * handed to the base (the first object binds their names) */
    MiscPaVariableExt(const Name &name) : PaVariableExt(name)
    {
        attachParameters(4, D_582d7c0, 1, D_582d7d0, 1, &D_582d7b8);
    }

    virtual ~MiscPaVariableExt();
};

static_assert(sizeof(MiscPaVariableExt) == 0x188,
              "MiscPaVariableExt is registered with 0x188 bytes");

MiscPaVariableExt::~MiscPaVariableExt() {}

/* the record of the class's type, left for the root's constructor (`mov
 * rax, [0x582d7b0]; mov [0x59458a8], rax` at 0xad9547) */
extern Type059458a8 *D_582d7b0;

/* derived name: the creator of the registered "MiscPaVariableExt" (the
 * creator shape: the first argument is not used; FUN_009c42e0 passes it to
 * the type registry beside the deleter FUN_00ad9690): its 0x188 bytes
 * allocated, the creation lock taken, the type's record left, and the
 * object constructed in place */
Object016b9108 *FUN_00ad9440(void *, const Name &name)
{
    void *memory = operator new(sizeof(MiscPaVariableExt));
    D_59458a4.lock();
    D_59458a8 = D_582d7b0;
    return new (memory) MiscPaVariableExt(name);
}
