/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_sce_kernel.h"

/* derived names: the class whose vtable is at 0x16b0be0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_009091b0
 * and its destructors), over Object016c81c0 (the destructor tail-calls
 * 0xd687e0): an array at +0x98, three records at +0xb0, +0xc8 and +0xe0, and
 * two semaphores at +0x108 and +0x110; the rest is not traced */
class Object016b0be0 : public Object016c81c0 /* derived name */
{
  public:
    /* inlined in the creator FUN_009091b0: the base's constructor 0xd68470
     * a call (colour 0xffc0c0c0, group 0, id 0), the vptr, then the members
     * (0x9092c7 to 0x9093dd) */
    Object016b0be0(const Name &name)
        : Object016c81c0(name, 0xffc0c0c0, 0, 0), unknownf8(0), unknown100(0), sema108(0),
          sema110(0), unknown118(0)
    {
    }

    inline virtual ~Object016b0be0();

  private:
    friend void FUN_0090cfa0(Object016b0be0 *self);

    /* +0x98 to +0xf8: four arrays, each made empty by the creator (16 zero
     * bytes, the owner's index, the lock free) */
    Array01343a80<u32> array98;                          /* +0x98: its elements not traced */
    Array01343a80<Ref00503fb0<Object016b9108>> recordB0; /* +0xb0 */
    Array01343a80<Ref00503fb0<Object016b9108>> recordC8; /* +0xc8 */
    Array01343a80<Ref00503fb0<Object016b9108>> recordE0; /* +0xe0 */
    int unknownf8;                                       /* +0xf8: zero from the creator */
    u8 unknownfc[0x4];
    u64 unknown100;        /* +0x100: zero from the creator; not traced */
    SceKernelSema sema108; /* +0x108 */
    SceKernelSema sema110; /* +0x110 */
    u64 unknown118;        /* +0x118: zero from the creator; not traced */
};

/* derived name: not traced */
void FUN_0090cfa0(Object016b0be0 *self);

/* derived names: the complete destructor: FUN_0090cfa0 first, then each
 * semaphore deleted where there is one and its handle cleared, the later
 * one first; then the members, last first, and the base's destructor as a
 * tail call. FUN_0090d290, slot 1, is the deleting one, which holds this whole
 * body: the destructor is inline. The creator below emits the vtable. */
inline Object016b0be0::~Object016b0be0()
{
    FUN_0090cfa0(this);
    if (sema110) {
        sceKernelDeleteSema(sema110);
        sema110 = 0;
    }
    if (sema108) {
        sceKernelDeleteSema(sema108);
        sema108 = 0;
    }
}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5820098]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "NavmeshManager" (0x120 bytes, parent
 * "Task") */
extern Type059458a8 *D_5820098;

/* derived name: the creator of Object016b0be0, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x120 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
Object016b9108 *FUN_009091b0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b0be0));
    D_59458a4.lock();
    D_59458a8 = D_5820098;
    return new (memory) Object016b0be0(name);
}
