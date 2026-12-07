/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7268.h"
#include "tlg_game_string01331840.h"

/* derived names: the record the pointer at 0x5938c40 holds, as
 * leaf_00948040.cpp reads it */
struct Object05938c40 {
    u8 unknown0[0xd0];
    Dispatcher00c644d0 *unknownd0; /* +0xd0 */
};

extern Object05938c40 *D_5938c40;

/* func_00c64800.cpp's name the script's text is posted under */
extern Name D_59396f8;

/* derived names: the script's call
 * Ai2.Interests.LvlCalcs.OnRegisterInterest("<first>","<second>") with the
 * strings of two names' indexes, posted as a text message under the name at
 * 0x59396f8: a copy is made and handed to the dispatcher, deleted when no
 * receiver kept it */
void FUN_00aa9e70(unsigned first, unsigned second) /* derived name */
{
    String01331840 call;
    FUN_01331840(&call, "Ai2.Interests.LvlCalcs.OnRegisterInterest(\"%s\",\"%s\")\n",
                 D_17ac870[first].string0, D_17ac870[second].string0);
    Object016c7268 message(D_59396f8, Name(), Name(), call.text);
    Dispatcher00c644d0 *dispatcher = D_5938c40->unknownd0;
    Object016c7268 *copy = new Object016c7268(message);
    FUN_00c644d0(dispatcher, copy);
    if (copy->references == 0 || copy->references == RELEASED)
        delete copy;
}
