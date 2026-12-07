/* src/include/tlg_game_object016bba90.h: the script heap's writer, the class
 * whose vtable is at 0x16bba90 (config/vtables.derived.base.txt, stored by
 * its constructor FUN_00dd2650), moved from leaf_00dd2820.cpp, which defines
 * its destructor and slots; leaf_00de4790.cpp makes one. derived names
 * throughout. */
#ifndef TLG_GAME_OBJECT016BBA90_H
#define TLG_GAME_OBJECT016BBA90_H

#include "tlg_game_object013c8500.h"
#include "tlg_hks_file.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the object at +0x20 of the writer, whose pointer at +0x78
 * is the environment a link is not written for */
struct State00dd2cf0 {
    u8 unknown0[0x78];
    const void *environment; /* +0x78 */
};

class Object016bba90 : public Object013c8500 /* derived name */
{
  public:
    /* 0xdd2650 (the body is not written): opens the file the name gives
     * ("/hostapp/" before a relative one), writes the opening tag and walks
     * the state's heap (FUN_013bf510); the message "Error opening %s in
     * HeapVisualizer" when the file does not open */
    Object016bba90(lua_State *state, const char *name);
    virtual ~Object016bba90();
    void FUN_00dd2590(const char *format, ...); /* derived name */
    virtual void enterThread(const lua_State *state);
    virtual void enterTable00dd0f90(const Table00dd0f90 *table);
    virtual void enterUserData(const UserData00dd2cf0 *userData);
    virtual void enterCFunction(const Record00dd13d0 *function);
    virtual void enterClosure(const Record00dd1460 *closure);
    virtual void enterMethod(const Record00dd1510 *method);

  private:
    FileHandle00de9a50 *handle18; /* +0x18 */
    State00dd2cf0 *state;         /* +0x20 */
};

#endif
