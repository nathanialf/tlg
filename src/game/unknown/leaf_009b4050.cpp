/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b1808.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5822390]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5822390;

/* derived name: the creator of Object016b1808, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x58 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
Object016b9108 *FUN_009b4050(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1808));
    D_59458a4.lock();
    D_59458a8 = D_5822390;
    return new (memory) Object016b1808(name);
}

/* derived names: slot 6: each child's slot 5 asked in turn with the same
 * arguments (the count read again after each), the mode at +0x38 read after
 * each answer: in mode 1 the first child whose word is not 0 ends the walk
 * with a result of 1 over the references at +0x28 and +0x30, in mode 0 the
 * first whose word is 0 with a result of 0 over +0x30 and +0x28; past the
 * last child, mode 1 returns the result of 0 and any other the result of 1 */
Object01382e60 Object016b1808::slot6(Object016b85e0 *node, void *second)
{
    for (unsigned i = 0; i < references40.size(); ++i) {
        Object01382e60 result =
            static_cast<Object016cd698 *>(references40.at(i).get())->slot5(node, second);
        if (mode == 1) {
            if (result.status)
                return Object01382e60(1, Ref00503fb0<Object016b9108>(held28.get()),
                                      Ref00503fb0<Object016b9108>(held30.get()));
        } else if (mode == 0) {
            if (!result.status)
                return Object01382e60(0, Ref00503fb0<Object016b9108>(held30.get()),
                                      Ref00503fb0<Object016b9108>(held28.get()));
        }
    }
    if (mode == 1)
        return Object01382e60(0, Ref00503fb0<Object016b9108>(held30.get()),
                              Ref00503fb0<Object016b9108>(held28.get()));
    return Object01382e60(1, Ref00503fb0<Object016b9108>(held28.get()),
                          Ref00503fb0<Object016b9108>(held30.get()));
}
