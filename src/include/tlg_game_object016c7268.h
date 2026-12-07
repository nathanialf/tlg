/* src/include/tlg_game_object016c7268.h: the text message (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7268_H
#define TLG_GAME_OBJECT016C7268_H

#include "tlg_game_name.h"
#include "tlg_game_object016a7620.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16c7268
 * (config/vtables.derived.base.txt, stored by FUN_00231170 and others): a
 * message of three names (Object016a7620's) with a text of up to 1023
 * characters at +0x18, 0x418 bytes (`mov edi, 0x418` before operator new).
 * Made with the text copied in and its last byte cleared; a copy starts
 * with no references (`mov dword [rbx+8], 0`), takes the names and copies
 * the whole text (memcpy of 0x400 bytes). Its destructor is implicit. */
class Object016c7268 : public Object016a7620 /* derived name */
{
  public:
    Object016c7268(const Name &a, const Name &b, const Name &c, const char *string)
        : Object016a7620(a, b, c)
    {
        strncpy(text, string, sizeof text - 1);
        text[sizeof text - 1] = 0;
    }

    Object016c7268(const Object016c7268 &other)
        : Object016a7620(other.unknownc, other.unknown10, other.unknown14)
    {
        memcpy(text, other.text, sizeof text);
    }

  private:
    char text[0x400]; /* +0x18 */
};

#endif
