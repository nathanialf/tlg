/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function "Ai2Restart" (FUN_002212a0 registers
 * it through FUN_00c89b70, lea at 0x222056): reads its first argument as an
 * object through FUN_00c8c290 with a reader of the frame (as
 * leaf_0046bc50.cpp's); when it is of the type D_57d49c0 points to (or one
 * derived from it) calls its slot 9 and returns 1, else returns 0. The C
 * function's own name is unknown. */

/* derived names: an object of that type: slots 5 to 9 after the root
 * class's; slot 9 takes no argument, the others are not traced */
class Object0042db40 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */
    virtual void slot8(); /* derived name; not traced */
    virtual void slot9(); /* derived name; not traced */
};

extern Type00503fb0 *D_57d49c0; /* derived name: the object's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_0042db40(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57d49c0)) {
        static_cast<Object0042db40 *>(object)->slot9();
        return 1;
    }
    return 0;
}
