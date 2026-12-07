/* src/include/tlg_game_request00912740.h: the request the navigation
 * mesh's search, FUN_00912740, works on, and the search itself (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_REQUEST00912740_H
#define TLG_GAME_REQUEST00912740_H

#include "tlg_types.h"

/* derived names: the navigation mesh FUN_00912740 searches
 * (tlg_game_mesh00912740.h) */
struct Mesh00912740;

/* derived names: the base of every request FUN_00912740 is handed, told
 * apart by its kind (`mov eax, [rdx + 8]; dec eax; cmp eax, 0xc` at
 * 0x912788, a table of thirteen cases): 1 (0x16c7328,
 * tlg_game_object0134a810.h), 2 (0x16c7368), 4 (0x16c7438,
 * tlg_game_object0134b370.h), 5 (0x16c7478), 8 (0x16d6528), 11 (0x16c7540)
 * and 0xc (0x16c7348). The kind is stored before the derived vptr (`mov
 * dword [rbx+8], 1; mov [rbx], rax` at 0x134b4f4), so the base's
 * constructor sets it; its destructor is empty and in line, and the derived
 * destructors store nothing for it. */
class Request00912740 /* derived name */
{
  public:
    explicit Request00912740(int kind) : kind(kind) {}

    virtual ~Request00912740() {}

    int kind; /* +0x8 */
};

/* the search: the mesh's object at +0x240 called through its vtable (slot
 * 7, `call [rax+0x38]`), then the request's kind selects the case */
void FUN_00912740(Mesh00912740 *mesh, Request00912740 *request); /* derived name */

#endif
