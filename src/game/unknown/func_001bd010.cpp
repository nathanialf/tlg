/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_block.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_debuggeometries057c9c60.h"
#include "tlg_game_decalgroups.h"
#include "tlg_game_environment05938c40.h"
#include "tlg_game_float2.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_names05826710.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a76d0.h"
#include "tlg_game_object016ae890.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cac70.h"
#include "tlg_game_object016cbe98.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_source00e70120.h"
#include "tlg_game_trophysetting.h"
#include "tlg_libc.h"

/* derived names: the creator, the deleter and the script function of the
 * debug geometry (leaf_00204080.cpp, leaf_00204250.cpp,
 * leaf_00204e00.cpp), and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00204080(void *, const Name &name);
void FUN_00204250(Object00cb65f0 *object);
int FUN_00204e00(lua_State *state);

/* derived names: the creators and the deleters of the editor's extra record of
 * an object and of the remapped buttons (leaf_001bba90.cpp, leaf_001bbbf0.cpp,
 * leaf_007b0720.cpp, leaf_007b0980.cpp), of the switch of an entity's
 * properties (leaf_00217680.cpp, leaf_00217890.cpp), of an entity's timer
 * (leaf_0082f780.cpp, leaf_0082f8f0.cpp), of what an entity of the game is
 * (leaf_00818b00.cpp, leaf_00818ce0.cpp) and of an indicator
 * (leaf_00818ea0.cpp, leaf_00819090.cpp) */
Object016b9108 *FUN_001bba90(void *, const Name &name);
void FUN_001bbbf0(Object00cb65f0 *object);
Object016b9108 *FUN_007b0720(void *, const Name &name);
void FUN_007b0980(Object00cb65f0 *object);
Object016b9108 *FUN_00217680(void *, const Name &name);
void FUN_00217890(Object00cb65f0 *object);
Object016b9108 *FUN_0082f780(void *, const Name &name);
void FUN_0082f8f0(Object00cb65f0 *object);
Object016b9108 *FUN_00818b00(void *, const Name &name);
void FUN_00818ce0(Object00cb65f0 *object);
Object016b9108 *FUN_00818ea0(void *, const Name &name);
void FUN_00819090(Object00cb65f0 *object);
Object016b9108 *FUN_00845fb0(void *, const Name &name);
void FUN_008461a0(Object00cb65f0 *object);
Object016b9108 *FUN_00818730(void *, const Name &name);
void FUN_00818900(Object00cb65f0 *object);
Object016b9108 *FUN_00814b80(void *, const Name &name);
void FUN_00814e00(Object00cb65f0 *object);
Object016b9108 *FUN_00812470(void *, const Name &name);
void FUN_008125c0(Object00cb65f0 *object);
Object016b9108 *FUN_008181f0(void *, const Name &name);
void FUN_00818350(Object00cb65f0 *object);
Object016b9108 *FUN_0052deb0(void *, const Name &name);
void FUN_0052e000(Object00cb65f0 *object);
Object016b9108 *FUN_005344a0(void *, const Name &name);
void FUN_00534600(Object00cb65f0 *object);
Object016b9108 *FUN_005c0e80(void *, const Name &name);
void FUN_005c0fd0(Object00cb65f0 *object);
Object016b9108 *FUN_00d4cdb0(void *, const Name &name);
void FUN_00d4cf50(Object00cb65f0 *object);
Object016b9108 *FUN_00206b60(void *, const Name &name);
void FUN_00206ce0(Object00cb65f0 *object);
Object016b9108 *FUN_00811ed0(void *, const Name &name);
void FUN_00812090(Object00cb65f0 *object);
Object016b9108 *FUN_00507280(void *, const Name &name);
void FUN_005073d0(Object00cb65f0 *object);
Object016b9108 *FUN_0083ce00(void *, const Name &name);
void FUN_0083cf50(Object00cb65f0 *object);
Object016b9108 *FUN_00811b30(void *, const Name &name);
void FUN_00811cd0(Object00cb65f0 *object);
Object016b9108 *FUN_00846b30(void *, const Name &name);
void FUN_00846c80(Object00cb65f0 *object);
Object016b9108 *FUN_00b45ce0(void *, const Name &name);
void FUN_00b45e40(Object00cb65f0 *object);
Object016b9108 *FUN_0082aa80(void *, const Name &name);
void FUN_0082abd0(Object00cb65f0 *object);
Object016b9108 *FUN_00810b60(void *, const Name &name);
void FUN_00810cd0(Object00cb65f0 *object);
Object016b9108 *FUN_00a63d50(void *, const Name &name);
void FUN_00a63eb0(Object00cb65f0 *object);
Object016b9108 *FUN_00a63ec0(void *, const Name &name);
void FUN_00a64040(Object00cb65f0 *object);
Object016b9108 *FUN_00a64050(void *, const Name &name);
void FUN_00a64360(Object00cb65f0 *object);
Object016b9108 *FUN_0082fc00(void *, const Name &name);
void FUN_0082fd60(Object00cb65f0 *object);
Object016b9108 *FUN_00a04b00(void *, const Name &name);
void FUN_00a04d20(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

void FUN_00a1d2d0(); /* not written: types registered */
void FUN_00a2b8c0(); /* leaf_00a2b8c0.cpp: types registered */
void FUN_0081bb10(); /* not written */
void FUN_00840f90(); /* leaf_00840f90.cpp */
void FUN_00824120(); /* leaf_00824120.cpp */
void FUN_00909420(); /* leaf_00909420.cpp */
void FUN_009c42e0(); /* not written */
void FUN_00218e80(); /* not written */
void FUN_005ccd60(); /* not written */
void FUN_007b3320(); /* not written */
void FUN_002370b0(); /* not written */
void FUN_00a31aa0(); /* not written */
void FUN_008c25c0(); /* leaf_008c25c0.cpp: types registered */
void FUN_0052e170(); /* leaf_0052e170.cpp */
void FUN_0087afb0(); /* leaf_0087afb0.cpp: types registered */
void FUN_00830fb0(); /* leaf_00830fb0.cpp: types registered */
void FUN_005fb1d0(); /* leaf_005fb1d0.cpp: types registered */
void FUN_007dfc40(); /* leaf_007dfc40.cpp: types registered */
void FUN_00a54ad0(); /* leaf_00a54ad0.cpp: types registered */
void FUN_00872c10(); /* leaf_00872c10.cpp: types registered */
/* objects of the root class, made each in a unit of its own
 * (leaf_005fb120.cpp, leaf_007dfb90.cpp, leaf_00a319f0.cpp) */
Object016b9108 *FUN_005fb120();
Object016b9108 *FUN_007dfb90();
Object016b9108 *FUN_00a319f0();

/* the physics' floating bodies, made (leaf_00b45f10.cpp) */
Object016b6138 *FUN_00b45e50();

/* the table of objects by type, made (leaf_008192d0.cpp) */
Object016ae890 *FUN_008191e0();

/* types registered, each in a unit of its own; five take the creator, the
 * destructor and the flags, the first two 0 here (0x1d53e8 to 0x1d542e) */
void FUN_0092ddb0(); /* not written: no argument set for it (0x1d53d4) */
void FUN_008f61f0();
void FUN_0085eb50();
void FUN_0080b770();
void FUN_00877a30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_008787e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00829c80(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_0084cdc0();
void FUN_00b48280(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b473b0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_007da900();
void FUN_00b790b0(); /* leaf_00b790b0.cpp: types registered */

/* derived names: the registrations of AttachBodyExt, AttachingProjectileExt
 * and AutoDisablePhysicsExt (leaf_009f4a10.cpp, leaf_009f6ea0.cpp,
 * leaf_009f5f50.cpp): each takes the type's creator and deleter, its own
 * where none is given, and the type's flags */
void FUN_009f4a10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_009f6ea0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_009f5f50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);

/* derived names: fourteen more of them, each called with no creator and no
 * deleter (0x1ccfed to 0x1cd0a3); not written: FUN_00a029f0, FUN_00b76850,
 * FUN_00b774e0, FUN_00b85dd0, whose
 * parameters are inferred from the call alone */
void FUN_00b7d280(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00a029f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b76850(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b774e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b82a70(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b7e070(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b800c0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b81030(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b81ca0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b83fb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b85570(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b85dd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00b87f10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00a06650(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);

/* derived name: one more of them, called at 0x1cfdfd (leaf_005a7130.cpp) */
void FUN_005a7130(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);

/* derived names: the callbacks the start hands the resource manager's source
 * (leaf_0020d8b0.cpp, leaf_0021c600.cpp to leaf_0021c660.cpp). 0x20d8c0 and
 * 0x21c670 are not written: their parameters are inferred from the others' */
void FUN_0020d8b0(void *, void *, void *value);
void FUN_0020d8c0(void *, void *, void *value);
void FUN_0021c600(void *, void *, void *value);
void FUN_0021c620(void *, void *, void *value);
void FUN_0021c640(void *, void *, void *value);
void FUN_0021c650(void *, void *, void *value);
void FUN_0021c660(void *, void *, void *value);
void FUN_0021c670(void *, void *, void *value);

/* derived names: the script's functions of the materials, of the animation,
 * of the characters and of the physics (0xa13f30, 0xa150a0 and 0xa156b0 are not
 * written: their parameter is inferred from the others'), handed to the list of them by name below */
int FUN_005f1b70(lua_State *state);
int FUN_005f2150(lua_State *state);
int FUN_005f2470(lua_State *state);
int FUN_005f2480(lua_State *state);
int FUN_005f2490(lua_State *state);
int FUN_005f2630(lua_State *state);
int FUN_005f2640(lua_State *state);
int FUN_005f2650(lua_State *state);
int FUN_005f2660(lua_State *state);
int FUN_005f2670(lua_State *state);
int FUN_005f2680(lua_State *state);
int FUN_005f2910(lua_State *state);
int FUN_005f2b90(lua_State *state);
int FUN_005f3280(lua_State *state);
int FUN_005f3370(lua_State *state);
int FUN_005f3590(lua_State *state);
int FUN_005f3770(lua_State *state);
int FUN_007d6590(lua_State *state);
int FUN_007d6930(lua_State *state);
int FUN_007d6b30(lua_State *state);
int FUN_007d6f50(lua_State *state);
int FUN_007d7150(lua_State *state);
int FUN_007d7490(lua_State *state);
int FUN_007d7620(lua_State *state);
int FUN_007d7950(lua_State *state);
int FUN_007d7c80(lua_State *state);
int FUN_007d7f90(lua_State *state);
int FUN_007d83c0(lua_State *state);
int FUN_007d8880(lua_State *state);
int FUN_007d8be0(lua_State *state);
int FUN_007d8ca0(lua_State *state);
int FUN_007d8e60(lua_State *state);
int FUN_00a13d70(lua_State *state);
int FUN_00830b30(lua_State *state);
int FUN_00830d10(lua_State *state);
int FUN_00a13f30(lua_State *state);
int FUN_00a144c0(lua_State *state);
int FUN_00a14650(lua_State *state);
int FUN_00a14710(lua_State *state);
int FUN_00a14760(lua_State *state);
int FUN_00a148f0(lua_State *state);
int FUN_00a14a50(lua_State *state);
int FUN_00a14a60(lua_State *state);
int FUN_00a14bf0(lua_State *state);
int FUN_00a14d80(lua_State *state);
int FUN_00a14f10(lua_State *state);
int FUN_00a150a0(lua_State *state);
int FUN_00a156b0(lua_State *state);
int FUN_00a15a10(lua_State *state);
int FUN_00a12990(lua_State *state);
int FUN_00a15b00(lua_State *state);
int FUN_00a12870(lua_State *state);
int FUN_00a15c40(lua_State *state);
int FUN_00a15c80(lua_State *state);
int FUN_001b0680(lua_State *state);
int FUN_001b0880(lua_State *state);
int FUN_001b08b0(lua_State *state);
int FUN_001b0970(lua_State *state);
int FUN_001b0a40(lua_State *state);
int FUN_001b0d00(lua_State *state);
int FUN_001b0d10(lua_State *state);
int FUN_001b0f50(lua_State *state);
int FUN_001b1010(lua_State *state);
int FUN_001b1040(lua_State *state);
int FUN_001b1070(lua_State *state);
int FUN_001b1090(lua_State *state);
int FUN_001b10f0(lua_State *state);
int FUN_001b11d0(lua_State *state);
int FUN_001b13d0(lua_State *state);
int FUN_001b1790(lua_State *state);
int FUN_001b17d0(lua_State *state);
int FUN_001b17e0(lua_State *state);
int FUN_001b17f0(lua_State *state);
int FUN_001b1ef0(lua_State *state);
int FUN_001b25e0(lua_State *state);
int FUN_001b2700(lua_State *state);
int FUN_001b2740(lua_State *state);
int FUN_001b2850(lua_State *state);
int FUN_001b2960(lua_State *state);
int FUN_001b29c0(lua_State *state);
int FUN_001b2b00(lua_State *state);
int FUN_001b2b20(lua_State *state);
int FUN_001b2df0(lua_State *state);
int FUN_001b2e90(lua_State *state);
int FUN_001b2eb0(lua_State *state);
int FUN_001b2ed0(lua_State *state);
int FUN_001b2ef0(lua_State *state);
int FUN_001b2f20(lua_State *state);
int FUN_001b2fb0(lua_State *state);
int FUN_001b2ff0(lua_State *state);
int FUN_001b3070(lua_State *state);
int FUN_001b3090(lua_State *state);
int FUN_001b30d0(lua_State *state);
int FUN_001b3120(lua_State *state);
int FUN_001b3180(lua_State *state);
int FUN_001b3220(lua_State *state);
int FUN_001b32e0(lua_State *state);
int FUN_001b3360(lua_State *state);
int FUN_001b33b0(lua_State *state);
int FUN_001b3410(lua_State *state);
int FUN_001b34b0(lua_State *state);
int FUN_001b3500(lua_State *state);
int FUN_001b3560(lua_State *state);
int FUN_001b37c0(lua_State *state);
int FUN_001b3810(lua_State *state);
int FUN_001b3870(lua_State *state);
int FUN_001b38f0(lua_State *state);
int FUN_001b3940(lua_State *state);
int FUN_001b39b0(lua_State *state);
int FUN_001b3a20(lua_State *state);
int FUN_001b3a80(lua_State *state);
int FUN_001b3ac0(lua_State *state);
int FUN_001b3c60(lua_State *state);
int FUN_001b3e80(lua_State *state);
int FUN_001b3fd0(lua_State *state);
int FUN_001b41c0(lua_State *state);
int FUN_001b4310(lua_State *state);
int FUN_001b4490(lua_State *state);
int FUN_001b4b30(lua_State *state);
int FUN_001b4d50(lua_State *state);
int FUN_001b51c0(lua_State *state);
int FUN_001b5740(lua_State *state);
int FUN_00203740(lua_State *state);
int FUN_00c248e0(lua_State *state);
int FUN_00c24ac0(lua_State *state);

void FUN_001bbc00(Object016b9108 *object);        /* leaf_001bbc00.cpp */
Name FUN_002034c0(const Name &name, int unknown); /* leaf_002034c0.cpp */

/* derived name: what knows the name an object's name is looked up under
 * (leaf_00c781c0.cpp calls it): null until the start sets it, 0x1bd073 */
Name (*D_593a588)(const Name &name, int unknown);

/* derived names: the angle, in degrees, of a tangent and of a tangent's
 * square, by 256ths, each read at the middle of its step (FUN_01382740 reads
 * both by a quotient, 0x13827a3), and the square roots of 0 to 1 by 1024ths
 * (FUN_010913b0 reads it by an index held to 0 .. 1024, 0x109365f) */
/* the first word of each table is -1.0f in the file (0x16dd440, 0x16dd850, 0x16ddc60), the rest zero: filled at the start */
float D_16dd440[257] = {-1.0f};
float D_16dd850[257] = {-1.0f};
float D_16ddc60[1025] = {-1.0f};

/* derived name: the sine and the cosine of a circle's 64 steps, first and
 * last the same place. Inferred: the base asks for both at every step
 * (0x1bd9fc, 0x1bda10) and holds no store of them, so nothing reads them in
 * the whole program; the steps' counter is 64 bits wide (0x1bda15), so the
 * values were still stored by an index behind the file's own first pass over
 * its variables: a pair set by its assignment, not a plain float */
static Float2 circle[64];

/* the registered type of DebugGeometry (leaf_00204080.cpp) */
extern Type00503fb0 *D_57c9b08; /* derived name */

/* the registered types of EditorExtraInfo (leaf_001bba90.cpp), of
 * RemapButtonSet (leaf_007b0720.cpp), of PropertySwitchExt
 * (leaf_00217680.cpp), of TimerExt (leaf_0082f780.cpp), of GameObjectExt
 * (leaf_00818b00.cpp), of IndicatorGOExt (leaf_00818ea0.cpp), of
 * WatchGameObjectExt (leaf_00845fb0.cpp), of GameItemExt
 * (leaf_00818730.cpp), of ElectricityEffectManager (leaf_00814b80.cpp), of
 * ElectricityEffect (leaf_00812470.cpp), of ElectricityLocator
 * (leaf_008181f0.cpp), of CondorFurParam (leaf_0052deb0.cpp), of
 * FurControlManager (leaf_005344a0.cpp), of PlayerSwingParamExt
 * (leaf_005c0e80.cpp), of SkinDynamicsControlExt (leaf_00d4cdb0.cpp) and of
 * FadeController (leaf_00206b60.cpp) */
extern Type00503fb0 *D_57c9388; /* derived name */
extern Type00503fb0 *D_5818fb8; /* derived name */
extern Type00503fb0 *D_57ca270; /* derived name */
extern Type00503fb0 *D_581c720; /* derived name */
extern Type00503fb0 *D_581b510; /* derived name */
extern Type00503fb0 *D_581b518; /* derived name */
extern Type00503fb0 *D_581ce70; /* derived name */
extern Type00503fb0 *D_581b3d0; /* derived name */
extern Type00503fb0 *D_581b1f8; /* derived name */
extern Type00503fb0 *D_581b1f0; /* derived name */
extern Type00503fb0 *D_581b260; /* derived name */
extern Type00503fb0 *D_57db350; /* derived name */
extern Type00503fb0 *D_57db360; /* derived name */
extern Type00503fb0 *D_5809420; /* derived name */
extern Type00503fb0 *D_5948ef0; /* derived name */
extern Type00503fb0 *D_57c9db8; /* derived name */
extern Type00503fb0 *D_581b0b0; /* derived name */
extern Type00503fb0 *D_57da410; /* derived name */
extern Type00503fb0 *D_581cb08; /* derived name */
extern Type00503fb0 *D_581b058; /* derived name */
extern Type00503fb0 *D_581ce88; /* derived name */
extern Type00503fb0 *D_5833970; /* derived name */
extern Type00503fb0 *D_581bd00; /* derived name */
extern Type00503fb0 *D_581b040; /* derived name */
extern Type00503fb0 *D_5826740; /* derived name */
extern Type00503fb0 *D_581c760; /* derived name */
/* the registered types of the objects the start makes at 0x1d6e44 to
 * 0x1d8823 */
extern Type00503fb0 *D_5814530; /* derived name */
extern Type00503fb0 *D_5820098; /* derived name */
extern Type00503fb0 *D_5822448; /* derived name */
extern Type00503fb0 *D_581cdf8; /* derived name */
extern Type00503fb0 *D_581bb90; /* derived name */
extern Type00503fb0 *D_581f4c0; /* derived name */
extern Type00503fb0 *D_581f4c8; /* derived name */
extern Type00503fb0 *D_581e438; /* derived name */
extern Type00503fb0 *D_5827ed8; /* derived name */
extern Type00503fb0 *D_581e3a0; /* derived name */
extern Type00503fb0 *D_581d028; /* derived name */
/* the registered type of "Permanents" (FUN_00829c80) */
extern Type00503fb0 *D_581bce8; /* derived name */
extern Type00503fb0 *D_5828448; /* derived name */
extern Type00503fb0 *D_5828440; /* derived name */
extern Type00503fb0 *D_5828438; /* derived name */

/* derived names: the object PropertySwitchExt's registration hands the
 * registry (lea at 0x1bf8c4): its vptr 0x16c7128 alone. No other reference in
 * the text; its class is not modelled, so it is declared and its address
 * passed */
class Object016c7128;
extern Object016c7128 D_179f2b0;

/* derived names: the object GameObjectExt's registration hands on in the same
 * place (lea at 0x1c1657): its vptr 0x16ae7a8 alone, the slots of the class
 * above but the first (0x818cf0) and the second and third, which are empty.
 * No other reference in the text; declared as the one above */
class Object016ae7a8;
extern Object016ae7a8 D_17ac660;

/* derived names: the object GameItemExt's registration hands the registry
 * (lea at 0x1c2b1f), as GameObjectExt's hands D_17ac660: its vptr is
 * 0x16ae708. Its class is not modelled, so it is declared and its address
 * passed */
class Object016ae708;
extern Object016ae708 D_17ac658;

/* derived names: the object DynamicLight's registration hands the registry,
 * as GameItemExt's hands D_17ac658: its vptr is 0x16ae540. Its class is not
 * modelled, so it is declared and its address passed */
class Object016ae540;
extern Object016ae540 D_17ac650;

/* derived names: the object CloneMaterialExt's registration hands the registry
 * (lea at 0x1cfc2a), as DynamicLight's hands D_17ac650: its vptr is 0x16cbf78. No
 * other reference in the text; its class is not modelled, so it is declared
 * and its address passed */
class Object016cbf78;
extern Object016cbf78 D_17ac648;

/* derived names: the names of the ray filters (func_00ce2e60.cpp) and those
 * of the buttons' presets (func_007b1580.cpp) */
extern Object016c7020 D_59460d0;
extern Object016c7020 D_59461f0; /* derived name: the bits of the user's flags */
extern Object016c7020 D_5946310; /* derived name: the groups without contact */
extern Object016cac70 D_5818f50;

/* derived name: the queue of messages (func_00a2f210.cpp) */
extern AtomicRef0045c470<Object016bdb18> D_5827650;

extern Name D_59396fc; /* func_00c64800.cpp */

/* derived names: the two functions the start hands to the queue
 * (func_00a04980.cpp; FUN_00a036a0 is not written) */
void FUN_00a036a0(const Record008e3510 *record);
void FUN_00a04750(const Record008e3510 *record);

extern Object016a76d0 D_57c98e0; /* derived name: the command "trico" (func_002030d0.cpp) */

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* derived name: a command added to the game's commands unless one of its
 * name is there, as func_00c32940.cpp's nine and func_00cbb000.cpp's are
 * (0x1db04a to 0x1db07a) */
static inline void addCommand(const char *name, Command05938c40 *command)
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!game->commands->find(name, &found))
        FUN_00c521e0(game->commands, name, command);
}

/* derived name: the script's functions of the game registered, in line in
 * FUN_001bd010 (0x1db12c to 0x1db823). Its texts (0x155cfdb to 0x155d7ec)
 * stand ahead of the start's own (0x155dfa2 on), so it is defined ahead of it;
 * 40 of them have no description */
void registerGameFunctions(Object016b89c8 *functions)
{
    FUN_00c87e30(functions, "TricoGame_SetGameSpeed", FUN_001b0680,
                 "TricoGame_SetGameSpeed(speed)");
    FUN_00c87e30(functions, "TricoGame_GetGameSpeed", FUN_001b0880,
                 "speed = TricoGame_GetGameSpeed()");
    FUN_00c87e30(functions, "IsSerializable", FUN_001b08b0, "boolean = IsSerializable( object )");
    FUN_00c87e30(functions, "SetSerializable", FUN_001b0970, "SetSerializable( object, boolean )");
    FUN_00c87e30(functions, "PostEvent", FUN_001b0a40, "PostEvent('id', 'from', 'arg')");
    FUN_00c87e30(functions, "SrvSend", FUN_001b0d00, "SrvSend(client_id, 'msg')");
    FUN_00c87e30(functions, "GetPropNameList", FUN_001b0d10, "GetPropNameList('class_name')");
    FUN_00c87e30(functions, "CalcFnv1a", FUN_001b0f50, "CalcFnv1a(string)");
    FUN_00c87e30(functions, "TricoGame_IsInGame", FUN_001b1010, "isInGame= IsInGame()");
    FUN_00c87e30(functions, "TricoGame_IsGamePause", FUN_001b1040, "isPaused = IsGamePause()");
    FUN_00c87e30(functions, "TricoGame_IsBuildWindows", FUN_001b1070,
                 "isBuildWindows= IsBuildWindows()");
    FUN_00c87e30(functions, "SetMaxFps", FUN_001b1090, "SetMaxFps( fps ) : 0 = no limitation");
    FUN_00c87e30(functions, "TricoGame_QueueStatus", FUN_001b10f0,
                 "[available status] : \"restart\", \"\"");
    FUN_00c87e30(functions, "FindChildByAssetName", FUN_001b11d0,
                 "FindChildByAssetName( entity, assetname )");
    FUN_00c87e30(functions, "InitLedgeBits", FUN_001b13d0, "InitLedgeBits( data_table )");
    FUN_00c87e30(functions, "IsAsyncLoading", FUN_001b1790, "bool = IsAsyncLoading()");
    FUN_00c87e30(functions, "BeginProfile", FUN_001b17d0, "handle = BeginProfile( name )");
    FUN_00c87e30(functions, "EndProfile", FUN_001b17e0, "EndProfile( handle )");
    FUN_00c87e30(functions, "DumpObjects", FUN_001b17f0, "DumpObjects()");
    FUN_00c87e30(functions, "RegionControl", FUN_001b1ef0,
                 "RegionControl(regionName, cmd) 'preload' 'load' 'unload' 'restart' 'disconnect'");
    FUN_00c87e30(functions, "CombineSceneRoot", FUN_001b25e0, "CombineSceneRoot(root)");
    FUN_00c87e30(functions, "IsTakeScreenShot", FUN_001b2700, "IsTakeScreenShot()");
    FUN_00c87e30(functions, "SetScreenShotPath", FUN_001b2740, "SetScreenShotPath( path )");
    FUN_00c87e30(functions, "SetScreenShotFileName", FUN_001b2850,
                 "SetScreenShotFileName( filename )");
    FUN_00c87e30(functions, "SetExportScreenShotLog", FUN_001b2960,
                 "SetExportScreenShotLog( flag )");
    FUN_00c87e30(functions, "FindGraphUser", FUN_001b29c0, "FindGraphUser( graphname )");
    FUN_00c87e30(functions, "GetNetworkIdleFrame", FUN_001b2b00, "int = GetNetworkIdleFrame()");
    FUN_00c87e30(functions, "CalcLagrange_C", FUN_001b2b20, "CalcLagrange()");
    FUN_00c87e30(functions, "SetSaveSlot", FUN_001b2df0, 0);
    FUN_00c87e30(functions, "SaveProgress", FUN_001b2e90, 0);
    FUN_00c87e30(functions, "SavePerpetual", FUN_001b2eb0, 0);
    FUN_00c87e30(functions, "SaveConfig", FUN_001b2ed0, 0);
    FUN_00c87e30(functions, "LoadProgress", FUN_001b2ef0, 0);
    FUN_00c87e30(functions, "SaveOldData", FUN_001b2f20, 0);
    FUN_00c87e30(functions, "LoadOldData", FUN_001b2fb0, 0);
    FUN_00c87e30(functions, "SaveData_NewGame", FUN_001b2ff0, 0);
    FUN_00c87e30(functions, "SaveData_FinishGame", FUN_001b3070, 0);
    FUN_00c87e30(functions, "SaveData_FactoryReset", FUN_001b3090, 0);
    FUN_00c87e30(functions, "Trophy_SetupHint", FUN_001b30d0, 0);
    FUN_00c87e30(functions, "Trophy_AchieveHint", FUN_001b3120, 0);
    FUN_00c87e30(functions, "Trophy_SetupCondorEatenBarrels", FUN_001b3180, 0);
    FUN_00c87e30(functions, "Trophy_AchieveCondorEatenBarrels", FUN_001b3220, 0);
    FUN_00c87e30(functions, "Trophy_IsAchieveCondorEatenBarrels", FUN_001b32e0, 0);
    FUN_00c87e30(functions, "Trophy_SetupCondorUsedPeepHole", FUN_001b3360, 0);
    FUN_00c87e30(functions, "Trophy_AchieveCondorUsedPeepHole", FUN_001b33b0, 0);
    FUN_00c87e30(functions, "Trophy_AchieveCondorStrokeStage", FUN_001b3410, 0);
    FUN_00c87e30(functions, "Trophy_SetupCondorTouched", FUN_001b34b0, 0);
    FUN_00c87e30(functions, "Trophy_AchieveCondorTouched", FUN_001b3500, 0);
    FUN_00c87e30(functions, "Trophy_StatIncrement", FUN_001b3560, 0);
    FUN_00c87e30(functions, "Trophy_SetupHungryEvent", FUN_001b37c0, 0);
    FUN_00c87e30(functions, "Trophy_AchieveHungryEvent", FUN_001b3810, 0);
    FUN_00c87e30(functions, "Trophy_IsAchieveHungryEvent", FUN_001b3870, 0);
    FUN_00c87e30(functions, "UnlockTrophy", FUN_001b38f0, 0);
    FUN_00c87e30(functions, "PlayGoUpdateStatus", FUN_001b3940, 0);
    FUN_00c87e30(functions, "PlayGoCheckStatus", FUN_001b39b0, 0);
    FUN_00c87e30(functions, "PlayGoOpenDialog", FUN_001b3a20, 0);
    FUN_00c87e30(functions, "PlayGoIsDialogOpen", FUN_001b3a80, 0);
    FUN_00c87e30(functions, "SaveObjectState", FUN_001b3ac0, 0);
    FUN_00c87e30(functions, "LoadObjectState", FUN_001b3c60, 0);
    FUN_00c87e30(functions, "SetBreakableState", FUN_001b3e80, 0);
    FUN_00c87e30(functions, "GetBreakableState", FUN_001b3fd0, 0);
    FUN_00c87e30(functions, "SetBreakableStatus", FUN_001b41c0, 0);
    FUN_00c87e30(functions, "GetBreakableStatus", FUN_001b4310, 0);
    FUN_00c87e30(functions, "SetColorRemap", FUN_001b4490, 0);
    FUN_00c87e30(functions, "CreateTimeBlocker", FUN_001b4b30, 0);
    FUN_00c87e30(functions, "NewCondition", FUN_001b4d50, 0);
    FUN_00c87e30(functions, "NewCondExpr", FUN_001b51c0, 0);
    FUN_00c87e30(functions, "PropertySwitch_ReverseApply", FUN_001b5740, 0);
}

/* derived names: the names of the ray filters' layers, of the user's flags and
 * of the groups without contact, each table filled by a function in line in
 * FUN_001bd010 (0x1d8cf4, 0x1d9c31, 0x1d9e97): the names' places in the frame
 * begin again with each */
inline void setRayFilterNames()
{
    D_59460d0.set(Name("Character"), 0, 0, 0);
    D_59460d0.set(Name("World"), 1, 0, 0);
    D_59460d0.set(Name("Raycast"), 3, 0, 0);
    D_59460d0.set(Name("Sensor"), 4, 0, 0);
    D_59460d0.set(Name("LedgeData"), 5, 0, 0);
    D_59460d0.set(Name("View"), 2, 0, 0);
    D_59460d0.set(Name("CharaAction"), 6, 0, 0);
    D_59460d0.set(Name("Water"), 7, 0, 0);
    D_59460d0.set(Name("CameraView"), 8, 0, 0);
    D_59460d0.set(Name("GameObject"), 9, 0, 0);
    D_59460d0.set(Name("Camera"), 10, 0, 0);
    D_59460d0.set(Name("CameraBar"), 11, 0, 0);
    D_59460d0.set(Name("Particle"), 12, 0, 0);
    D_59460d0.set(Name("CharaParent"), 13, 0, 0);
    D_59460d0.set(Name("CondorParent"), 14, 0, 0);
    D_59460d0.set(Name("CharaWall"), 15, 0, 0);
    D_59460d0.set(Name("PhysicsProps"), 16, 0, 0);
    D_59460d0.set(Name("PhysicsExtra1"), 17, 0, 0);
    D_59460d0.set(Name("PhysicsExtra2"), 18, 0, 0);
    D_59460d0.set(Name("Cushion_Condor"), 19, 0, 0);
    D_59460d0.set(Name("Cushion_Player"), 20, 0, 0);
    D_59460d0.set(Name("Cushion_Soldier"), 21, 0, 0);
    D_59460d0.set(Name("Ragdoll_Condor"), 22, 0, 0);
    D_59460d0.set(Name("Ragdoll_Human"), 23, 0, 0);
    D_59460d0.set(Name("CharaPA"), 24, 0, 0);
    D_59460d0.set(Name("CondorCeiling"), 25, 0, 0);
    D_59460d0.set(Name("CondorSpaceCheck"), 26, 0, 0);
    D_59460d0.set(Name("CondorDetail"), 27, 0, 0);
    D_59460d0.set(Name("PaExtend"), 28, 0, 0);
    D_59460d0.set(Name("Navmesh"), 29, 0, 0);
    D_59460d0.set(Name("Grabbable"), 30, 0, 0);
    D_59460d0.set(Name("Sound"), 31, 0, 0);
    D_5946608 = true;
}

inline void setUserFlagNames()
{
    D_59461f0.set(Name("NonDynamic"), 0, 0, 0);
    D_59461f0.set(Name("FixedMotionType"), 1, 0, 0);
    D_59461f0.set(Name("Navmesh_CondorAI"), 16, 0, 0);
    D_59461f0.set(Name("Navmesh_SoldierAI"), 17, 0, 0);
    D_59461f0.set(Name("Navmesh_PA"), 18, 0, 0);
}

inline void setNonContactGroupNames()
{
    D_5946310.set(Name("NonContact_00"), 0, 0, 0);
    D_5946310.set(Name("NonContact_01"), 1, 0, 0);
    D_5946310.set(Name("NonContact_02"), 2, 0, 0);
    D_5946310.set(Name("NonContact_03"), 3, 0, 0);
    D_5946310.set(Name("NonContact_04"), 4, 0, 0);
    D_5946310.set(Name("NonContact_05"), 5, 0, 0);
    D_5946310.set(Name("NonContact_06"), 6, 0, 0);
    D_5946310.set(Name("NonContact_07"), 7, 0, 0);
    D_5946310.set(Name("NonContact_08"), 8, 0, 0);
    D_5946310.set(Name("NonContact_09"), 9, 0, 0);
    D_5946310.set(Name("NonContact_10"), 10, 0, 0);
    D_5946310.set(Name("NonContact_11"), 11, 0, 0);
    D_5946310.set(Name("NonContact_12"), 12, 0, 0);
    D_5946310.set(Name("NonContact_13"), 13, 0, 0);
    D_5946310.set(Name("NonContact_14"), 14, 0, 0);
    D_5946310.set(Name("NonContact_15"), 15, 0, 0);
    D_5946310.set(Name("NonContact_16"), 16, 0, 0);
    D_5946310.set(Name("NonContact_17"), 17, 0, 0);
    D_5946310.set(Name("NonContact_18"), 18, 0, 0);
    D_5946310.set(Name("NonContact_19"), 19, 0, 0);
    D_5946310.set(Name("NonContact_20"), 20, 0, 0);
    D_5946310.set(Name("NonContact_21"), 21, 0, 0);
    D_5946310.set(Name("NonContact_22"), 22, 0, 0);
    D_5946310.set(Name("NonContact_23"), 23, 0, 0);
    D_5946310.set(Name("NonContact_24"), 24, 0, 0);
    D_5946310.set(Name("NonContact_25"), 25, 0, 0);
    D_5946310.set(Name("NonContact_26"), 26, 0, 0);
    D_5946310.set(Name("NonContact_27"), 27, 0, 0);
    D_5946310.set(Name("NonContact_28"), 28, 0, 0);
    D_5946310.set(Name("NonContact_29"), 29, 0, 0);
    D_5946310.set(Name("NonContact_30"), 30, 0, 0);
    D_5946310.set(Name("NonContact_31"), 31, 0, 0);
}

/* derived names: guarded statics (0x57c9c48 (guard 0x57c9c40), 0x57c9c58 (guard 0x57c9c50)), each registered with Name's destructor 0x1331800 */
inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &debugMeshName() /* derived name */
{
    static Name D_57c9c58("DebugMesh", false);
    return D_57c9c58;
}

/* derived names: the named bits of "flags": a guarded static table
 * (0x57c9b20, guard 0x57c9b18; vtable 0x16c7020, the destructor 0x1331ee0
 * registered with __cxa_atexit) */
inline Object016c7020 &flagsNames057c9b20() /* derived name */
{
    static Object016c7020 D_57c9b20;
    return D_57c9b20;
}

/* derived names: the registration of the class "DebugGeometry" under
 * "DebugMesh" (0x540 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its one
 * field, "flags" at +0x100 (kind 0x1, on the table flagsNames), then the
 * registry's entry (0x1bd83d). One function for each registration: D117 */
inline void registerDebugGeometry() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9b08) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057c9b20();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Refresh"), 0, 0, 0);
            flagsTable.set(Name("ZTest"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_57c9b08 = FUN_00cbb0e0(D_5945a38, debugGeometryName(), debugMeshName().index, 0x540,
                                 &fields, 0x100, FUN_00204080, FUN_00204250, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: guarded statics (0x57c98d8 (guard 0x57c98d0), 0x5818fc8 (guard 0x5818fc0)), each registered with Name's destructor 0x1331800 */
inline const Name &editorExtraInfoName() /* derived name */
{
    static Name D_57c98d8("EditorExtraInfo", false);
    return D_57c98d8;
}

inline const Name &remapButtonSetName() /* derived name */
{
    static Name D_5818fc8("RemapButtonSet", false);
    return D_5818fc8;
}

/* derived names: the named bits of "flags" of EditorExtraInfo: a guarded
 * static table (0x57c97b0, guard 0x57c97a8), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames057c97b0() /* derived name */
{
    static Object016c7020 D_57c97b0;
    return D_57c97b0;
}

/* derived names: the registration of the class "EditorExtraInfo" under
 * "Object" (0x30 bytes), as registerDebugGeometry(): "pickerRayFilterTarget"
 * at +0x24 on the table of the ray filters, "flags" at +0x28 on its own
 * table, then the registry's entry (0x1be937) */
inline void registerEditorExtraInfo() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9388) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x0, &D_59460d0, Name("pickerRayFilterTarget", false), 0x24);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057c97b0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ShowWaterSampler"), 0, 0, 0);
            flagsTable.set(Name("ShowRegionStatus"), 1, 0, 0);
            flagsTable.set(Name("ShowForceFieldLog"), 2, 0, 0);
            flagsTable.set(Name("ShowWaterPlaceLine"), 3, 0, 0);
            flagsTable.set(Name("DisableSpearCountLimit"), 16, 0, 0);
            flagsTable.set(Name("DisableSpearAutoExit"), 17, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_57c9388 = FUN_00cbb0e0(D_5945a38, editorExtraInfoName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_001bba90, FUN_001bbbf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RemapButtonSet" under
 * "Object" (0x190 bytes), as registerDebugGeometry(): its one field,
 * "CurrentPresetIndex" at +0x24 (kind 0x0, flags 0x2) on the table of the
 * presets, then the registry's entry (0x1bed6a) */
inline void registerRemapButtonSet() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5818fb8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x0, 0x2, &D_5818f50, Name("CurrentPresetIndex", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_5818fb8 = FUN_00cbb0e0(D_5945a38, remapButtonSetName(), D_5949950[0].index, 0x190,
                                 &fields, 0x100, FUN_007b0720, FUN_007b0980, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: guarded name statics (0x57ca3a8 (guard 0x57ca3a0), 0x57ca3b8 (guard 0x57ca3b0) and the empty name
 * 0x57c9dc8 (guard 0x57c9dc0)); the last two are shared with other registrations (leaf_00218e80.cpp) */
inline const Name &propertySwitchExtName() /* derived name */
{
    static Name D_57ca3a8("PropertySwitchExt", false);
    return D_57ca3a8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

/* derived names: the named bits of "flags" of PropertySwitchExt: a guarded
 * static table (0x57ca280, guard 0x57ca278), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames057ca280() /* derived name */
{
    static Object016c7020 D_57ca280;
    return D_57ca280;
}

/* derived names: the registration of the class "PropertySwitchExt" under
 * "EntityExt" (0x88 bytes), as registerDebugGeometry(): "flags" at +0x34 on
 * its own table, "tags" at +0x38, "objects" at +0x58 (of the type "Object")
 * and "activeTag" at +0x50, then the registry's entry (0x1bf90b) */
inline void registerPropertySwitchExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca270) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057ca280();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("ByConnect"), 1, 0, 0);
            flagsTable.set(Name("Active"), 2, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x34);
        fields.push(field);
        field.set(0xa, 0x10000, Name("tags", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x10000, Name("objects", false), D_5949950[0], 0x58);
        fields.push(field);
        field.set(0xa, 0x3, Name("activeTag", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_57ca270 = FUN_00cbb0e0(D_5945a38, propertySwitchExtName(), entityExtName().index, 0x88,
                                 &fields, 0x100, FUN_00217680, FUN_00217890, &D_179f2b0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b0a8, guard 0x581b0a0), shared
 * with the registration of BrainControlExt (leaf_00830fb0.cpp) */
inline const Name &timerExtName() /* derived name */
{
    static Name D_581b0a8("TimerExt", false);
    return D_581b0a8;
}

/* derived names: the named values of "type" of TimerExt: a guarded static
 * table (0x581c730, guard 0x581c728; vtable 0x16c73f0, its destructor
 * registered with __cxa_atexit) (the mode at +0x34 of
 * Object0082f900) */
inline Object016c73f0 &typeNames0581c730() /* derived name */
{
    static Object016c73f0 D_581c730;
    return D_581c730;
}

/* derived names: the registration of the class "TimerExt" under "EntityExt"
 * (0x48 bytes), as registerDebugGeometry(): "type" at +0x34 on its own table,
 * "counter" at +0x38 and "args" at +0x40 (of the type "Object"), then the
 * registry's entry (0x1c02fd) */
inline void registerTimerExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581c720) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &typeTable = typeNames0581c730();
        if (typeTable.size() == 0) {
            typeTable.add(Name("None"), 0);
            typeTable.add(Name("Disconnect"), 1);
            typeTable.add(Name("CopyRO2W"), 2);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("counter", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("args", false), D_5949950[0], 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_581c720 = FUN_00cbb0e0(D_5945a38, timerExtName(), entityExtName().index, 0x48, &fields,
                                 0x100, FUN_0082f780, FUN_0082f8f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57ca878, guard 0x57ca870), shared
 * with other registrations (leaf_00228ef0.cpp) */
inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

/* derived names: the named bits of "Flags" of GameObjectExt: a guarded
 * static table (0x581b528, guard 0x581b520), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b528() /* derived name */
{
    static Object016c7020 D_581b528;
    return D_581b528;
}

/* derived names: the named bits of "Flags_Temp" of GameObjectExt: a guarded
 * static table (0x581b650, guard 0x581b648), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b650() /* derived name */
{
    static Object016c7020 D_581b650;
    return D_581b650;
}

/* derived names: the registration of the class "GameObjectExt" under
 * "EntityExt" (0xa0 bytes), as registerDebugGeometry(): "Flags" at +0x5c and
 * "Flags_Temp" at +0x60 on their own tables, "Type" at +0x54, "SubType" at
 * +0x58, "Attributes" at +0x68 and "References" at +0x80 (arrays of the type
 * "Object"), "AliveTime" at +0x98 and "AliveTimeCount" at +0x50, then the
 * registry's entry (0x1c169e) */
inline void registerGameObjectExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b510) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b528();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("EG_AlwaysActivate"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x5c);
        fields.push(field);
        Object016c7020 &temporaryTable = flagsNames0581b650();
        if (temporaryTable.size() == 0) {
            temporaryTable.set(Name("EG_Initialize"), 0, 0, 0);
            temporaryTable.set(Name("EG_Disable"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x12, &temporaryTable, Name("Flags_Temp", false), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("Type", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0xa, 0x0, Name("SubType", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10000, Name("Attributes", false), D_5949950[0], 0x68);
        fields.push(field);
        field.set(0xc, 0x10014, Name("References", false), D_5949950[0], 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("AliveTime", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x3, Name("AliveTimeCount", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_581b510 = FUN_00cbb0e0(D_5945a38, gameObjectExtName(), entityExtName().index, 0xa0,
                                 &fields, 0x800, FUN_00818b00, FUN_00818ce0, &D_17ac660, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b778, guard 0x581b770), shared
 * with another registration (leaf_008c25c0.cpp) */
inline const Name &indicatorGOExtName() /* derived name */
{
    static Name D_581b778("IndicatorGOExt", false);
    return D_581b778;
}

/* derived names: the registration of the class "IndicatorGOExt" under
 * "GameObjectExt" (0xb0 bytes), as registerGameObjectExt(): "ExtraAttributes"
 * at +0x9c and "ExtraReferences" at +0xa0, then the registry's entry
 * (0x1c1d87) */
inline void registerIndicatorGOExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b518) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("ExtraAttributes", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0xa, 0x0, Name("ExtraReferences", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_581b518 = FUN_00cbb0e0(D_5945a38, indicatorGOExtName(), gameObjectExtName().index, 0xb0,
                                 &fields, 0x100, FUN_00818ea0, FUN_00819090, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581ce80, guard 0x581ce78) */
inline const Name &watchGameObjectExtName() /* derived name */
{
    static Name D_581ce80("WatchGameObjectExt", false);
    return D_581ce80;
}

/* derived names: the registration of the class "WatchGameObjectExt" under
 * "GameObjectExt" (0xa0 bytes), as registerIndicatorGOExt(), with no field of
 * its own: the list is made, locked and handed on empty (0x1c1f58 to
 * 0x1c2050), then the registry's entry (0x1c2172) */
inline void registerWatchGameObjectExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581ce70) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581ce70 = FUN_00cbb0e0(D_5945a38, watchGameObjectExtName(), gameObjectExtName().index,
                                 0xa0, &fields, 0x100, FUN_00845fb0, FUN_008461a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b508, guard 0x581b500) */
inline const Name &gameItemExtName() /* derived name */
{
    static Name D_581b508("GameItemExt", false);
    return D_581b508;
}

/* derived names: the named bits of "Flags" of GameItemExt: a guarded static
 * table (0x581b3e0, guard 0x581b3d8), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b3e0() /* derived name */
{
    static Object016c7020 D_581b3e0;
    return D_581b3e0;
}

/* derived names: the registration of the class "GameItemExt" under
 * "EntityExt" (0x70 bytes), as registerGameObjectExt(): "Flags" at +0x38 on
 * its own table, "Type" at +0x34, "PAAttributes" at +0x40 and
 * "PAAttributeRefs" at +0x58 (arrays of the type "Object"), then the
 * registry's entry (0x1c2b66) */
inline void registerGameItemExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b3d0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b3e0();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("Type", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xc, 0x10000, Name("PAAttributes", false), D_5949950[0], 0x40);
        fields.push(field);
        field.set(0xc, 0x10014, Name("PAAttributeRefs", false), D_5949950[0], 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_581b3d0 = FUN_00cbb0e0(D_5945a38, gameItemExtName(), entityExtName().index, 0x70, &fields,
                                 0x100, FUN_00818730, FUN_00818900, &D_17ac658, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b238, guard 0x581b230) */
inline const Name &electricityEffectManagerName() /* derived name */
{
    static Name D_581b238("ElectricityEffectManager", false);
    return D_581b238;
}

/* derived name: a guarded name static (0x581b248, guard 0x581b240) */
inline const Name &effectRendererName() /* derived name */
{
    static Name D_581b248("EffectRenderer", false);
    return D_581b248;
}

/* derived names: the registration of the class "ElectricityEffectManager"
 * under "EffectRenderer" (0x310 bytes), as registerWatchGameObjectExt(): no
 * field of its own (0x1c2f52) */
inline void registerElectricityEffectManager() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b1f8) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581b1f8 =
            FUN_00cbb0e0(D_5945a38, electricityEffectManagerName(), effectRendererName().index,
                         0x310, &fields, 0x100, FUN_00814b80, FUN_00814e00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b208, guard 0x581b200) */
inline const Name &electricityEffectName() /* derived name */
{
    static Name D_581b208("ElectricityEffect", false);
    return D_581b208;
}

/* derived names: the registration of the class "ElectricityEffect" under
 * "Object" (0x1240 bytes), as registerWatchGameObjectExt(): no field of its
 * own (0x1c326c) */
inline void registerElectricityEffect() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b1f0) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581b1f0 = FUN_00cbb0e0(D_5945a38, electricityEffectName(), D_5949950[0].index, 0x1240,
                                 &fields, 0x100, FUN_00812470, FUN_008125c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57ca888, guard 0x57ca880) */
inline const Name &electricityLocatorName() /* derived name */
{
    static Name D_57ca888("ElectricityLocator", false);
    return D_57ca888;
}

/* derived names: the named bits of "flags" of ElectricityLocator: a guarded
 * static table (0x581b270, guard 0x581b268), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b270() /* derived name */
{
    static Object016c7020 D_581b270;
    return D_581b270;
}

/* derived names: the named values of "type" of ElectricityLocator: a guarded
 * static table (0x581b398, guard 0x581b390), as typeNames0581c730() */
inline Object016c72e0 &typeNames0581b398() /* derived name */
{
    static Object016c72e0 D_581b398;
    return D_581b398;
}

/* derived names: the registration of the class "ElectricityLocator" under
 * "EntityExt" (0x48 bytes), as registerTimerExt(): "flags" at +0x34 and
 * "type" at +0x38 on their own tables, "locatorName" at +0x3c and
 * "settingsName" at +0x40, then the registry's entry (0x1c3e18) */
inline void registerElectricityLocator() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b260) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b270();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disabled"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x34);
        fields.push(field);
        Object016c72e0 &typeTable = typeNames0581b398();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Source"), 0);
            typeTable.add(Name("Destination"), 1);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("locatorName", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xa, 0x0, Name("settingsName", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_581b260 = FUN_00cbb0e0(D_5945a38, electricityLocatorName(), entityExtName().index, 0x48,
                                 &fields, 0x100, FUN_008181f0, FUN_00818350, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57db370, guard 0x57db368) */
inline const Name &swingTypeName() /* derived name */
{
    static Name D_57db370("SwingType", false);
    return D_57db370;
}

/* derived name: a guarded name static (0x57db380, guard 0x57db378) */
inline const Name &furTypeName() /* derived name */
{
    static Name D_57db380("FurType", false);
    return D_57db380;
}

/* derived name: a guarded name static (0x57db390, guard 0x57db388) */
inline const Name &condorFurParamName() /* derived name */
{
    static Name D_57db390("CondorFurParam", false);
    return D_57db390;
}

/* derived names: the registration of the class "CondorFurParam" under
 * "Object" (0x40 bytes), as registerTimerExt(): "swingType" at +0x28 and
 * "furType" at +0x30 of the types of those names, "furHash" at +0x38, then
 * the registry's entry (0x1c4e2b) */
inline void registerCondorFurParam() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57db350) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("swingType", false), swingTypeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x2, Name("furType", false), furTypeName(), 0x30);
        fields.push(field);
        field.set(0x1, 0x2, Name("furHash", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_57db350 = FUN_00cbb0e0(D_5945a38, condorFurParamName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_0052deb0, FUN_0052e000, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57db590, guard 0x57db588) */
inline const Name &furControlManagerName() /* derived name */
{
    static Name D_57db590("FurControlManager", false);
    return D_57db590;
}

/* derived name: a guarded name static (0x57c93b0, guard 0x57c93a8) */
inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

/* derived names: the registration of the class "FurControlManager" under
 * "Task" (0x98 bytes), as registerWatchGameObjectExt(): no field of its own
 * (0x1c5222) */
inline void registerFurControlManager() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57db360) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57db360 = FUN_00cbb0e0(D_5945a38, furControlManagerName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_005344a0, FUN_00534600, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5809430, guard 0x5809428) */
inline const Name &swingExtName() /* derived name */
{
    static Name D_5809430("SwingExt", false);
    return D_5809430;
}

/* derived name: a guarded name static (0x5809440, guard 0x5809438) */
inline const Name &swingCommonParamName() /* derived name */
{
    static Name D_5809440("SwingCommonParam", false);
    return D_5809440;
}

/* derived name: a guarded name static (0x5809450, guard 0x5809448) */
inline const Name &playerSwingParamExtName() /* derived name */
{
    static Name D_5809450("PlayerSwingParamExt", false);
    return D_5809450;
}

/* derived names: the registration of the class "PlayerSwingParamExt" under
 * "EntityExt" (0x58 bytes), as registerCondorFurParam(): "params" at +0x38 of
 * the type "SwingExt" and "common" at +0x50 of the type "SwingCommonParam"
 * (0x1c58cf) */
inline void registerPlayerSwingParamExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5809420) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10012, Name("params", false), swingExtName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x12, Name("common", false), swingCommonParamName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5809420 = FUN_00cbb0e0(D_5945a38, playerSwingParamExtName(), entityExtName().index, 0x58,
                                 &fields, 0x100, FUN_005c0e80, FUN_005c0fd0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5948f00, guard 0x5948ef8) */
inline const Name &skinDynamicsControlExtName() /* derived name */
{
    static Name D_5948f00("SkinDynamicsControlExt", false);
    return D_5948f00;
}

/* derived names: the registration of the class "SkinDynamicsControlExt"
 * under "EntityExt" (0x60 bytes), as registerTimerExt():
 * "skinDynamicsEnabled" at +0x34 and four numbers from +0x38, then the
 * registry's entry (0x1c6451) */
inline void registerSkinDynamicsControlExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948ef0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("skinDynamicsEnabled", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("kLimit", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("kRatio", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("kSpeed", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("kHardness", false), noTypeName(), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_5948ef0 = FUN_00cbb0e0(D_5945a38, skinDynamicsControlExtName(), entityExtName().index,
                                 0x60, &fields, 0x100, FUN_00d4cdb0, FUN_00d4cf50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57c9f00, guard 0x57c9ef8) */
inline const Name &fadeControllerName() /* derived name */
{
    static Name D_57c9f00("FadeController", false);
    return D_57c9f00;
}

/* derived names: the named bits of "flags" of FadeController: a guarded
 * static table (0x57c9dd8, guard 0x57c9dd0), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames057c9dd8() /* derived name */
{
    static Object016c7020 D_57c9dd8;
    return D_57c9dd8;
}

/* derived names: the registration of the class "FadeController" under
 * "Object" (0x70 bytes), as registerTimerExt(): the values and the colours of
 * the system's, the camera's and the spell's fade and "flags" at +0x60 on its
 * own table, then the registry's entry (0x1c73dc) */
inline void registerFadeController() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9db8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("SystemValue", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("CameraValue", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("SpellValue", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x0, Name("SystemColor", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("CameraColor", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x0, Name("SpellColor", false), noTypeName(), 0x40);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames057c9dd8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Invalid"), 0, 0, 0);
            flagsTable.set(Name("Visible"), 1, 1, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_57c9db8 = FUN_00cbb0e0(D_5945a38, fadeControllerName(), D_5949950[0].index, 0x70, &fields,
                                 0x100, FUN_00206b60, FUN_00206ce0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: two more bits of the property "flags" of the type under
 * AnimationClip (D_57fbe40) named, when the type has the property: 4
 * "IgnoreMarkers" and 5 "NoPreload" (0x1c4191 to 0x1c438b). A function of its
 * own is inferred: the property stands in the slot the registrations' fields
 * stand in (rbp-0x1040), and its two names are released ahead of the next
 * call */
inline void nameAnimationClipFlags() /* derived name */
{
    Property00e78f90 property;
    if (FUN_00cb7e20(D_57fbe40, Name("flags"), &property)) {
        Object016c7020 *flags = static_cast<Object016c7020 *>(property.enumeration);
        flags->set(Name("IgnoreMarkers"), 4, 0, 0);
        flags->set(Name("NoPreload"), 5, 0, 0);
    }
}

/* derived name: a guarded name static (0x581b1e8, guard 0x581b1e0) */
inline const Name &dynamicLightName() /* derived name */
{
    static Name D_581b1e8("DynamicLight", false);
    return D_581b1e8;
}

/* derived names: the named bits of "flags" of DynamicLight: a guarded static
 * table (0x581b0c0, guard 0x581b0b8), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581b0c0() /* derived name */
{
    static Object016c7020 D_581b0c0;
    return D_581b0c0;
}

/* derived names: the registration of the class "DynamicLight" under
 * "EntityExt" (0xb0 bytes), as registerTimerExt(): "flags" at +0x70 on its
 * own table, the speed, the intensity, the jitter and the colours, then the
 * registry's entry (0x1c8348) */
inline void registerDynamicLight() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b0b0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b0c0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("RndIntensity"), 1, 0, 0);
            flagsTable.set(Name("RndJitter"), 2, 0, 0);
            flagsTable.set(Name("RndColor"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("speed", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x5, 0x0, Name("intensityRange", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x7, 0x0, Name("jitterRnd", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x9, 0x0, Name("colorBase", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x0, Name("colorRange", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_581b0b0 = FUN_00cbb0e0(D_5945a38, dynamicLightName(), entityExtName().index, 0xb0,
                                 &fields, 0x100, FUN_00811ed0, FUN_00812090, &D_17ac650, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57da408, guard 0x57da400) */
inline const Name &smallAnimalNaviPointName() /* derived name */
{
    static Name D_57da408("SmallAnimalNaviPoint", false);
    return D_57da408;
}

/* derived name: a guarded name static (0x57da420, guard 0x57da418) */
inline const Name &smallAnimalNaviPointManagerName() /* derived name */
{
    static Name D_57da420("SmallAnimalNaviPointManager", false);
    return D_57da420;
}

/* derived names: the registration of the class "SmallAnimalNaviPointManager"
 * under "Task" (0x190 bytes), as registerTimerExt(): the points at +0x98,
 * whose display is at +0x184, and the range at +0xcc, then the registry's
 * entry (0x1c8bc5) */
inline void registerSmallAnimalNaviPointManager() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57da410) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("naviPoints", false), smallAnimalNaviPointName(), 0x98);
        fields.push(field);
        field.set(0x0, 0x0, Name("smallAnimalDebugDisp", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x0, Name("condorInterrestRange", false), noTypeName(), 0xcc);
        fields.push(field);
        fields.lock.unlock();
        D_57da410 = FUN_00cbb0e0(D_5945a38, smallAnimalNaviPointManagerName(), taskName().index,
                                 0x190, &fields, 0x100, FUN_00507280, FUN_005073d0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x57ce7a8, guard 0x57ce7a0) */
inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

/* derived name: a guarded name static (0x581cb58, guard 0x581cb50) */
inline const Name &materialLightExtName() /* derived name */
{
    static Name D_581cb58("MaterialLightExt", false);
    return D_581cb58;
}

/* derived names: the named values of "actionType" of MaterialLightExt: a
 * guarded static table (0x581cb18, guard 0x581cb10), as typeNames0581c730() */
inline Object016c73a8 &actionTypeNames0581cb18() /* derived name */
{
    static Object016c73a8 D_581cb18;
    return D_581cb18;
}

/* derived names: the registration of the class "MaterialLightExt" under
 * "TimerExt" (0xa0 bytes), as registerTimerExt(): "actionType" at +0x48 on its
 * own table, the material at +0x68, the greatest intensity at +0x4c and the
 * elevator's assets and points at +0x70 and +0x88, then the registry's entry
 * (0x1c99c2) */
inline void registerMaterialLightExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581cb08) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &actionTypeTable = actionTypeNames0581cb18();
        if (actionTypeTable.size() == 0) {
            actionTypeTable.add(Name("NONE"), 0);
            actionTypeTable.add(Name("CAGE"), 1);
            actionTypeTable.add(Name("CAGE_OFF"), 2);
            actionTypeTable.add(Name("SD_ELEVATOR"), 3);
        }
        field.setNamed(0x0, 0x0, &actionTypeTable, Name("actionType", false), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("check_material", false), materialDefinitionName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("intensityMax", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0xa, 0x10000, Name("elevator_assets", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x5, 0x10000, Name("elevator_points", false), noTypeName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_581cb08 = FUN_00cbb0e0(D_5945a38, materialLightExtName(), timerExtName().index, 0xa0,
                                 &fields, 0x100, FUN_0083ce00, FUN_0083cf50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the named values of "mode" of DistanceSwitchExt: a guarded
 * static table (0x581b068, guard 0x581b060), as typeNames0581b398() */
inline Object016c72e0 &modeNames0581b068() /* derived name */
{
    static Object016c72e0 D_581b068;
    return D_581b068;
}

/* derived name: a guarded name static (0x581b098, guard 0x581b090) */
inline const Name &distanceSwitchExtName() /* derived name */
{
    static Name D_581b098("DistanceSwitchExt", false);
    return D_581b098;
}

/* derived names: the registration of the class "DistanceSwitchExt" under
 * "TimerExt" (0x70 bytes), as registerTimerExt(): "mode" at +0x48 on its own
 * table, the distances at +0x50 and their multiplier at +0x60, then the
 * registry's entry (0x1ca35a) */
inline void registerDistanceSwitchExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b058) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &modeTable = modeNames0581b068();
        if (modeTable.size() == 0) {
            modeTable.add(Name("ShowBetweenXY"), 0);
            modeTable.add(Name("ChildSelection"), 1);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x48);
        fields.push(field);
        field.set(0x7, 0x0, Name("distances", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("distMultiplier", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_581b058 = FUN_00cbb0e0(D_5945a38, distanceSwitchExtName(), timerExtName().index, 0x70,
                                 &fields, 0x100, FUN_00811b30, FUN_00811cd0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the named bits of "flags" of WaterSampler: a guarded static
 * table (0x581ce98, guard 0x581ce90), as flagsNames057c9b20() */
inline Object016c7020 &flagsNames0581ce98() /* derived name */
{
    static Object016c7020 D_581ce98;
    return D_581ce98;
}

/* derived name: a guarded name static (0x581cfc0, guard 0x581cfb8) */
inline const Name &waterSamplerName() /* derived name */
{
    static Name D_581cfc0("WaterSampler", false);
    return D_581cfc0;
}

/* derived names: the registration of the class "WaterSampler" under
 * "GameObjectExt" (0x120 bytes), as registerTimerExt(): "flags" at +0x9c on
 * its own table, the sampler's fields, then the words from "Type" at
 * +0x54 to the references at +0x80, then the registry's entry (0x1cc409) */
inline void registerWaterSampler() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581ce88) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581ce98();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("NoEvent"), 1, 0, 0);
            flagsTable.set(Name("Tracking"), 2, 0, 0);
            flagsTable.set(Name("NoEffect"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x9c);
        fields.push(field);
        field.set(0xa, 0x0, Name("tag", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0xa, 0x0, Name("interactionTag", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceMul", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceDelay", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x0, 0x3, Name("insideWater", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x3, Name("depth", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x3, Name("depthFlat", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x7, 0x3, Name("lastNormal", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x0, 0x3, Name("sleepCount", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x3, Name("sinkTime", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0xa, 0x3, Name("Type", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0xa, 0x202, Name("SubType", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x202, Name("Flags", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x1, 0x202, Name("Flags_Temp", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x10202, Name("Attributes", false), D_5949950[0], 0x68);
        fields.push(field);
        field.set(0xc, 0x10202, Name("References", false), D_5949950[0], 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_581ce88 = FUN_00cbb0e0(D_5945a38, waterSamplerName(), gameObjectExtName().index, 0x120,
                                 &fields, 0x100, FUN_00846b30, FUN_00846c80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the named values of "mode" of ChildSelectionCycler: a
 * guarded static table (0x5833980, guard 0x5833978), as typeNames0581c730() */
inline Object016c73f0 &modeNames05833980() /* derived name */
{
    static Object016c73f0 D_5833980;
    return D_5833980;
}

/* derived name: a guarded name static (0x58339b8, guard 0x58339b0) */
inline const Name &childSelectionCyclerName() /* derived name */
{
    static Name D_58339b8("ChildSelectionCycler", false);
    return D_58339b8;
}

/* derived names: the registration of the class "ChildSelectionCycler" under
 * "EntityExt" (0x40 bytes), as registerTimerExt(): "mode" at +0x34 on its own
 * table, "time" at +0x38 and "frame" at +0x3c, then the registry's entry
 * (0x1cce6c) */
inline void registerChildSelectionCycler() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5833970) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &modeTable = modeNames05833980();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Disable"), 0);
            modeTable.add(Name("OnceAndSelfDestruct"), 1);
            modeTable.add(Name("Loop"), 2);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x3, Name("time", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x3, Name("frame", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_5833970 = FUN_00cbb0e0(D_5945a38, childSelectionCyclerName(), entityExtName().index, 0x40,
                                 &fields, 0x100, FUN_00b45ce0, FUN_00b45e40, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the named values of "status" and of "lastOp" of Region: two
 * guarded static tables (0x581bd10, guard 0x581bd08, vtable 0x16c73a8;
 * 0x581bd50, guard 0x581bd48, vtable 0x16c74e0) */
inline Object016c73a8 &statusNames0581bd10() /* derived name */
{
    static Object016c73a8 D_581bd10;
    return D_581bd10;
}

inline Object016c74e0 &operationNames0581bd50() /* derived name */
{
    static Object016c74e0 D_581bd50;
    return D_581bd50;
}

/* derived name: a guarded name static (0x581bd98, guard 0x581bd90) */
inline const Name &regionTypeName() /* derived name */
{
    static Name D_581bd98("Region", false);
    return D_581bd98;
}

/* derived names: the registration of the class "Region" under "Object"
 * (0x148 bytes), as registerTimerExt(): both tables filled first, then its
 * fields, "subRegions" at +0x38 of its own type, then the registry's entry
 * (0x1ceb93), its last word 2 */
inline void registerRegion() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581bd00) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &statusTable = statusNames0581bd10();
        if (statusTable.size() == 0) {
            statusTable.add(Name("None"), 0);
            statusTable.add(Name("Loading"), 1);
            statusTable.add(Name("Loaded"), 2);
            statusTable.add(Name("Active"), 3);
        }
        Object016c74e0 &operationTable = operationNames0581bd50();
        if (operationTable.size() == 0) {
            operationTable.add(Name("None"), 0);
            operationTable.add(Name("Preload"), 1);
            operationTable.add(Name("Load"), 2);
            operationTable.add(Name("Disconnect"), 3);
            operationTable.add(Name("Unload"), 4);
        }
        field.set(0xa, 0x0, Name("regionName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("activeBuild", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("regionParent", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xc, 0x10000, Name("subRegions", false), regionTypeName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x10000, Name("resConnect", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xa, 0x10000, Name("resConnectOfs", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0xa, 0x10000, Name("resLoad", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xa, 0x10000, Name("resLoadOfs", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x0, 0x0, Name("manuallyUnload", false), noTypeName(), 0x140);
        fields.push(field);
        field.setNamed(0x0, 0x3, &statusTable, Name("status", false), 0x24);
        fields.push(field);
        field.setNamed(0x0, 0x3, &operationTable, Name("lastOp", false), 0x28);
        fields.push(field);
        field.set(0x0, 0x3, Name("instantiateCounter", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0xa, 0x10003, Name("referrers", false), noTypeName(), 0xb0);
        fields.push(field);
        fields.lock.unlock();
        D_581bd00 = FUN_00cbb0e0(D_5945a38, regionTypeName(), D_5949950[0].index, 0x148, &fields,
                                 0x100, FUN_0082aa80, FUN_0082abd0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b050, guard 0x581b048) */
inline const Name &cloneMaterialExtName() /* derived name */
{
    static Name D_581b050("CloneMaterialExt", false);
    return D_581b050;
}

/* derived names: the registration of the class "CloneMaterialExt" under
 * "EntityExt" (0x98 bytes), as registerTimerExt(): four materials from +0x38
 * and four from +0x58, the words 0x14 and 0x13 beside them, then the
 * registry's entry (0x1cfc6e) */
inline void registerCloneMaterialExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b040) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x14, Name("m0", false), materialDefinitionName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x14, Name("m1", false), materialDefinitionName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x14, Name("m2", false), materialDefinitionName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x14, Name("m3", false), materialDefinitionName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x13, Name("c0", false), materialDefinitionName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x13, Name("c1", false), materialDefinitionName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x13, Name("c2", false), materialDefinitionName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x13, Name("c3", false), materialDefinitionName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_581b040 = FUN_00cbb0e0(D_5945a38, cloneMaterialExtName(), entityExtName().index, 0x98,
                                 &fields, 0x100, FUN_00810b60, FUN_00810cd0, &D_17ac648, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the named values of the two targets (0x5826750, guard
 * 0x5826748, vtable 0x16c72e0) and of "constraintType" (0x5826780, guard
 * 0x5826778, vtable 0x16c73f0) of PhysicsExtraAttr, and the named bits of its
 * "carryAttribute" (0x58267b8, guard 0x58267b0) and "carryFeatureFlags"
 * (0x58268e0, guard 0x58268d8): four guarded static tables */
inline Object016c72e0 &targetNames05826750() /* derived name */
{
    static Object016c72e0 D_5826750;
    return D_5826750;
}

inline Object016c73f0 &constraintNames05826780() /* derived name */
{
    static Object016c73f0 D_5826780;
    return D_5826780;
}

inline Object016c7020 &attributeNames058267b8() /* derived name */
{
    static Object016c7020 D_58267b8;
    return D_58267b8;
}

inline Object016c7020 &featureNames058268e0() /* derived name */
{
    static Object016c7020 D_58268e0;
    return D_58268e0;
}

/* derived name: a guarded name static (0x5826a08, guard 0x5826a00) */
inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

/* derived name: a guarded name static (0x57cd9e0, guard 0x57cd9d8) */
inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

/* derived name: a guarded name static (0x5826a18, guard 0x5826a10) */
inline const Name &physicsExtraAttrName() /* derived name */
{
    static Name D_5826a18("PhysicsExtraAttr", false);
    return D_5826a18;
}

/* derived names: the registration of the class "PhysicsExtraAttr" under
 * "Object" (0xe0 bytes), as registerTimerExt(): its four tables filled first,
 * the attributes' names from the list D_5826710 (0x1d03d8 to 0x1d04fc), then
 * its fields and the registry's entry (0x1d2d7b) */
inline void registerPhysicsExtraAttr() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826740) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &targetTable = targetNames05826750();
        if (targetTable.size() == 0) {
            targetTable.add(Name("CenterOfMass"), 0);
            targetTable.add(Name("AtPosition"), 1);
        }
        Object016c73f0 &constraintTable = constraintNames05826780();
        if (constraintTable.size() == 0) {
            constraintTable.add(Name("BallSocket"), 0);
            constraintTable.add(Name("Ragdoll"), 1);
            constraintTable.add(Name("Fix"), 2);
        }
        Object016c7020 &attributeTable = attributeNames058267b8();
        if (attributeTable.size() == 0) {
            for (unsigned i = 0; i < 12; ++i)
                attributeTable.set(D_5826710[i], i, 0, 0);
        }
        Object016c7020 &featureTable = featureNames058268e0();
        if (featureTable.size() == 0) {
            featureTable.set(Name("ConfrontPreProcess"), 0, 0, 0);
            featureTable.set(Name("ConfrontPostProcess"), 1, 0, 0);
            featureTable.set(Name("KeyFrame"), 2, 0, 0);
            featureTable.set(Name("Leveling"), 3, 0, 0);
            featureTable.set(Name("2PointConstraint"), 4, 0, 0);
            featureTable.set(Name("BindPosOffset"), 5, 0, 0);
            featureTable.set(Name("InvalidateColliderAngularVelocity"), 6, 0, 0);
            featureTable.set(Name("HeightOffsetPivot"), 7, 0, 0);
            featureTable.set(Name("ApproachConfrontCheck"), 8, 0, 0);
            featureTable.set(Name("IgnoreConfrontCheck"), 9, 0, 0);
            featureTable.set(Name("AdjustImpulseBySurfaceCoord"), 10, 0, 0);
            featureTable.set(Name("TargetParentZImpulse"), 11, 0, 0);
        }
        field.set(0x0, 0x0, Name("acceptImpulse", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("overrideMass", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("impulseScale", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravityImpulseScale", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("velocityThreshold", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x7, 0x0, Name("impulseScaleForVelocity", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x10000, Name("specificImpulseParamNames", false), noTypeName(), 0x70);
        fields.push(field);
        field.setNamed(0x0, 0x0, &targetTable, Name("specificImpulseTarget", false), 0x88);
        fields.push(field);
        field.setNamed(0x0, 0x0, &targetTable, Name("generalImpulseTarget", false), 0x8c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &featureTable, Name("carryFeatureFlags", false), 0x90);
        fields.push(field);
        field.setNamed(0x0, 0x0, &constraintTable, Name("constraintType", false), 0x94);
        fields.push(field);
        field.setNamed(0x1, 0x0, &attributeTable, Name("carryAttribute", false), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("condorFrictionCarryImpulseScale", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x0, 0x0, Name("useTargetParam", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x7, 0x0, Name("gravityImpulseMin", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("gravityImpulseMax", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("isTerrainDifferenceAcceptActively", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableCompundShapeOfCaptured", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0xc, 0x0, Name("impactRigidBodyShapeOfCaptured", false), physicsShapeName(),
                  0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("impactRigidBodyMassOfCaptured", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x0, Name("colliderRigidBodyShapeOfCaptured", false), physicsShapeName(),
                  0xc0);
        fields.push(field);
        field.set(0xc, 0x0, Name("impulseTargetRigidBody", false), rigidBodyExtName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x0, Name("lockWatchRigidBody", false), rigidBodyExtName(), 0xd0);
        fields.push(field);
        fields.lock.unlock();
        D_5826740 = FUN_00cbb0e0(D_5945a38, physicsExtraAttrName(), D_5949950[0].index, 0xe0,
                                 &fields, 0x100, FUN_00a04b00, FUN_00a04d20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5828460, guard 0x5828458) */
inline const Name &subTitleParamName() /* derived name */
{
    static Name D_5828460("SubTitleParam", false);
    return D_5828460;
}

/* derived names: the registration of the class "SubTitleParam" under
 * "Object" (0x50 bytes), as registerTimerExt(): its fields, then the
 * registry's entry (0x1d488f) */
inline void registerSubTitleParam() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5828438) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("texture", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x0, 0x0, Name("LineNum", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("voiceName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeInTime", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("loopTime", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeOutTime", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("offsetX", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("offsetY", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("texWidth", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("texHeight", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("Expression", false), noTypeName(), 0x4c);
        fields.push(field);
        fields.lock.unlock();
        D_5828438 = FUN_00cbb0e0(D_5945a38, subTitleParamName(), D_5949950[0].index, 0x50, &fields,
                                 0x100, FUN_00a63d50, FUN_00a63eb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5828470, guard 0x5828468) */
inline const Name &subTitleParametersName() /* derived name */
{
    static Name D_5828470("SubTitleParameters", false);
    return D_5828470;
}

/* derived names: the registration of the class "SubTitleParameters" under
 * "Object" (0x40 bytes), as registerTimerExt(): the entry at 0x1d4ed4 */
inline void registerSubTitleParameters() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5828440) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("waitTime", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xc, 0x10000, Name("Property", false), D_5949950[0], 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5828440 = FUN_00cbb0e0(D_5945a38, subTitleParametersName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00a63ec0, FUN_00a64040, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x5828480, guard 0x5828478) */
inline const Name &subtitleSystemTaskName() /* derived name */
{
    static Name D_5828480("SubtitleSystemTask", false);
    return D_5828480;
}

/* derived names: the registration of the class "SubtitleSystemTask" under
 * "Task" (0x168 bytes), as registerFurControlManager(): no field of its
 * own (the entry at 0x1d52c2) */
inline void registerSubtitleSystemTask() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5828448) {
        RecordList002033c0 fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5828448 = FUN_00cbb0e0(D_5945a38, subtitleSystemTaskName(), taskName().index, 0x168,
                                 &fields, 0x100, FUN_00a64050, FUN_00a64360, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581c898, guard 0x581c890) */
inline const Name &trackingExtName() /* derived name */
{
    static Name D_581c898("TrackingExt", false);
    return D_581c898;
}

/* derived names: the named bits of "Flags" of TrackingExt: a guarded static
 * table (0x581c770, guard 0x581c768; vtable 0x16c7020, the destructor
 * 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames0581c770() /* derived name */
{
    static Object016c7020 D_581c770;
    return D_581c770;
}

/* derived names: the registration of the class "TrackingExt" under
 * "EntityExt" (0x38 bytes), as registerDebugGeometry(): its one field,
 * "Flags" at +0x34 (kind 0x1, its table filled first when it is empty:
 * "Disable" bit 0), then the registry's entry (0x1d591f) */
inline void registerTrackingExt() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581c760) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581c770();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_581c760 = FUN_00cbb0e0(D_5945a38, trackingExtName(), entityExtName().index, 0x38, &fields,
                                 0x100, FUN_0082fc00, FUN_0082fd60, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: a guarded name static (0x581b258, guard 0x581b250) */
inline const Name &electricityEffectsName() /* derived name */
{
    static Name D_581b258("electricity_effect_manager", false);
    return D_581b258;
}

/* derived name: the projectiles' group made under the physics' root. READ: a
 * function of its own, since its name is in the slot the functions one level
 * down share ([rbp - 0x1040], 0x1d6156), and the root is read ahead of the
 * group's making (0x1d6104) and handed on behind it (0x1d623b): an argument */
inline void createProjectileGroup(Object016b9108 *root)
{
    D_5823c28.set(D_5945a38->object(Name("~~AttachedProjectileGroup~~"), D_5939080));
    FUN_00c55dd0(static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(D_5823c28.get())),
                 static_cast<Object016b85e0 *>(root), 0);
}

/* derived name: the physics' object (0x68 bytes): its root node under the
 * world, then its lists, each made and taken by its reference in the order of
 * their places, its messages linked and the queue's function set (0x1d5e14 to
 * 0x1d6d8f). READ: a function of its own, since its root's name is in the slot
 * the decals' groups' name has ([rbp - 0x1150], 0x1d5ea3 and 0x1dae16), and
 * the first exchange starts from the zero its constructor stored (0x1d5eab),
 * over the call before it: the new object is known to be held by nobody.
 * INFERRED: the file it stands in. */
inline Object016b1bf0 *createPhysics()
{
    Object016b1bf0 *physics = new Object016b1bf0;
    physics->held60.set(D_5945a38->object(Name("~~PhysicsGroupRoot~~"), D_5939080));
    FUN_00c55dd0(static_cast<Object016b85e0 *>(physics->held60.get()), D_5938c40->world.get(), 0);
    physics->held10.set(new Object016b19c8);
    createProjectileGroup(physics->held60.get());
    physics->held18.set(new Object016b1aa0);
    physics->held20.set(FUN_00b45e50());
    physics->held28.set(new Object00b46660);
    physics->held30.set(new Object016b1ac8);
    physics->held38.set(new Object00b45590);
    physics->held40.set(new Object016b6260);
    physics->held48.set(new Object00b46c90);
    physics->held50.set(new Object00b49750);
    physics->held58.set(FUN_00c63220(64));
    linkPhysicsMessages(physics);
    D_5938c40->queue->callback = FUN_00a108d0;
    D_5938c40->queue->secondCallback = FUN_00a10a30;
    return physics;
}

/* derived names, all fifteen: the objects the game holds under a name, each
 * made by a function of its own as FUN_007dfb90, FUN_005fb120 and FUN_00a319f0
 * make three of the same list. READ: the name's slot is the one the other
 * functions taken in line share ([rbp - 0x1040]), the type is read behind the
 * name (0x1d703e), and the name is dropped before the reference is exchanged
 * (0x1d7061 to 0x1d708c against 0x1d70a6, and thirteen sites more to
 * 0x1d87e9); the first has an empty name, so its slot alone shows it
 * (0x1d6e6c). INFERRED: the file they stand in, since the executable holds no
 * body of theirs. */
inline Object016b9108 *createUnnamedOwner() /* derived name */
{
    return D_5945a38->object(Name(), D_5814530);
}

inline Object016b9108 *createNavmeshManager() /* derived name */
{
    return D_5945a38->object(Name("navmeshmanager"), D_5820098);
}

inline Object016b9108 *createPaManagerTask() /* derived name */
{
    return D_5945a38->object(Name("pamanagertask"), D_5822448);
}

inline Object016b9108 *createVolumeManager() /* derived name */
{
    return D_5945a38->object(Name("VolumeManager"), D_581cdf8);
}

inline Object016b9108 *createPathManager() /* derived name */
{
    return D_5945a38->object(Name("PathManager"), D_581bb90);
}

inline Object016b9108 *createMissionCommands() /* derived name */
{
    return D_5945a38->object(Name("mission_commands"), D_581f4c0);
}

inline Object016b9108 *createMissionCommandsBreak() /* derived name */
{
    return D_5945a38->object(Name("mission_commands_break"), D_581f4c8);
}

inline Object016b9108 *createFurControlManager() /* derived name */
{
    return D_5945a38->object(Name("_FurControlManager"), D_57db360);
}

inline Object016b9108 *createFadeController() /* derived name */
{
    return D_5945a38->object(Name("_fade_controller"), D_57c9db8);
}

inline Object016b9108 *createSmallAnimalNaviPointManager() /* derived name */
{
    return D_5945a38->object(Name("SmallAnimalNaviPointManager"), D_57da410);
}

inline Object016b9108 *createMenuManager() /* derived name */
{
    return D_5945a38->object(Name("MenuManagerInstance"), D_581e438);
}

inline Object016b9108 *createSpellSystemTask() /* derived name */
{
    return D_5945a38->object(Name("_SpellSystemTask"), D_5827ed8);
}

inline Object016b9108 *createGuideSystemTask() /* derived name */
{
    return D_5945a38->object(Name("_GuideSystemTask"), D_581e3a0);
}

inline Object016b9108 *createSubtitleSystemTask() /* derived name */
{
    return D_5945a38->object(Name("_SubtitleSystemTask"), D_5828448);
}

inline Object016b9108 *createEnvironmentManager() /* derived name */
{
    return D_5945a38->object(Name("EnvironmentMgr"), D_581d028);
}

/* derived name: the start of the debug geometries: the table of roots worked
 * out, their class registered, their command, the circle's points, their list
 * and the node they stand under. READ: a function of its own, since the node's name has the slot
 * [rbp - 0x1068] (0x1bda9f), which thirteen other names share,
 * where a name in the start's own body has a slot alone ([rbp - 0x1178],
 * 0x1c04ac); and it holds the registration, since the slots that one uses
 * ([rbp - 0x1040] to [rbp - 0x1060]) are passed over. The name is dropped
 * behind the exchange (0x1bdb64), so the reference is set in here. INFERRED:
 * the file it stands in, and that it begins with the roots: their loop's
 * zero is made between the two loops (0x1bd161), in a block that the slots
 * of this function's names keep there. */
inline void initDebugGeometry()
{
    /* the root of 1, the last of the 1,025, is a constant (0x1bd2d5) */
    for (int i = 0; i < 1025; ++i)
        D_16ddc60[i] = sqrtf(i / 1024.0f);

    registerDebugGeometry();
    FUN_00c87e30(D_5938c40->functions, "DbgGeom_Command", FUN_00204e00, "");
    for (int i = 0; i < 64; ++i) {
        const float angle = i * (6.2831855f / 63.0f);
        circle[i] = Float2(sin(angle), cos(angle));
    }

    /* the debug geometries: the count of those made starts at 4498
     * (0x1bda23), then the list of them and the node they stand under */
    D_57c9b10 = 4498;
    D_57c9c60 = new DebugGeometries057c9c60;
    D_57c9c80.set(D_5945a38->object(Name("_debug_geometry_world"), D_5939080));
    FUN_00c55dd0(static_cast<Object016b85e0 *>(D_57c9c80.get()), D_5938c40->world.get(), 0);
}

/* derived name. READ: a function of its own, since the empty name is in the
 * slot the functions taken in line share ([rbp - 0x1040], 0x1bdc89), as
 * linkPhysicsMessages()'s is (func_00a104a0.cpp). INFERRED: that the queue is
 * made in here too, and the file it stands in. */
inline void createMessageQueue()
{
    /* the queue of messages, with room for 128, linked under one name
     * (0x1bdbb5, 0x1bdca1) */
    D_5827650.set(FUN_00c63220(128));
    FUN_00c633b0(D_5938c40->links, D_59396fc, Name(), D_5827650);
}

/* derived name: the game's start, once, before its loop: the resource
 * manager's two words and the look-up of names set (0x1bd05e, 0x1bd06c,
 * 0x1bd073), the tables of angles and roots worked out (0x1bd080 to
 * 0x1bd2df), then every class the game registers and every script function
 * (377 names of fields made in line, 126 calls of FUN_00c87e30, the last at
 * 0x1db843); it answers 1 (0x1db889). It is slot 2 of the
 * game's class (0x16a7670, tlg_game_object016a7650.h): the object goes to the
 * manager too, and holds what the start makes. Nothing calls it directly */
// NONMATCHING: a draft of the whole, 0x1bd010 to 0x1db8a6 (125,078 bytes). Left there:
// the frame's size, the argument kept in it (0x1bd02b, read again at 0x1be1ce), what is spilled (the saved heap, first at
// 0x1bef2e), addresses the linker makes, and the old name of a field read twice where a registration has three fields
// (0x1bfe3b, 0x1bfe55; DECISIONS-2.md, D116's open class: 77 of 77 such registrations of the base).
int Object016a7650::FUN_001bd010() /* derived name */
{
    /* read once for both words (0x1bd05a). They are untyped in its class:
     * the first is the function that takes a scene's root */
    Member05938c40_38 *resources = D_5938c40->unknown38;
    resources->unknown118[0] = reinterpret_cast<void *>(FUN_001bbc00);
    resources->unknown118[1] = this;
    D_593a588 = FUN_002034c0;

    for (int i = 0; i < 257; ++i) {
        const float tangent = (i + 0.5f) / 256.0f;
        D_16dd440[i] = atanf(tangent) * 57.295776f;
        D_16dd850[i] = atanf(sqrtf(tangent)) * 57.295776f;
    }

    initDebugGeometry();

    createMessageQueue();

    initMeshSectionHeaps();

    FUN_00a1d2d0();
    registerEditorExtraInfo();
    registerRemapButtonSet();
    registerPropertySwitchExt();
    registerTimerExt();

    /* the sets of the buttons, made of the type registered above, the type
     * read once the name is made (0x1c04a2) */
    held10.set(
        static_cast<Object016cbe98 *>(D_5945a38->newObject(Name("TricoButtonSets"), D_5818fb8)));
    FUN_00a2b8c0();
    registerGameObjectExt();
    registerIndicatorGOExt();
    registerWatchGameObjectExt();
    registerGameItemExt();
    registerElectricityEffectManager();
    registerElectricityEffect();
    registerElectricityLocator();
    FUN_0081bb10();
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "DisconnectCustomShader", FUN_00c248e0,
                     "remove assigned custom shader");
        FUN_00c87e30(functions, "IsSharedMaterial", FUN_00c24ac0,
                     "material is in material lib or not");
    }
    FUN_00840f90();
    FUN_00824120();
    FUN_00909420();
    FUN_009c42e0();
    FUN_00218e80();
    if (Source00e70120 *source = D_5938c40->unknown38->source) {
        source->callbacks.pushOwned(Callback00e70120(6, FUN_0020d8b0, 0));
        source->callbacks.pushOwned(Callback00e70120(15, FUN_0020d8c0, 0));
    }
    FUN_005ccd60();
    nameAnimationClipFlags();
    FUN_007b3320();
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "AnimationClipSampling", FUN_005f1b70,
                     "sample clip request navmesh raycast");
        FUN_00c87e30(functions, "AnimationOpFrame", FUN_005f2150,
                     "operate value to the frames(30fps) of the animation");
        FUN_00c87e30(functions, "AnimationMarkerLoad", FUN_005f2470,
                     "load the animation marker file to the specified clip");
        FUN_00c87e30(functions, "AnimationMarkerSave", FUN_005f2480,
                     "save the animation marker file of the specified clip");
        FUN_00c87e30(functions, "AnimationGetNumFrames", FUN_005f2490,
                     "get animation frames from the specified clip");
        FUN_00c87e30(functions, "AnimationMarkerAdd", FUN_005f2630,
                     "add animation marker to the specified clip");
        FUN_00c87e30(functions, "AnimationMarkerDispWarning", FUN_005f2640,
                     "display warning when editing marker file(s)");
        FUN_00c87e30(functions, "AnimationPaInfluenceLoad", FUN_005f2650,
                     "load the animation pa influence file to the specified clip");
        FUN_00c87e30(functions, "AnimationPaInfluenceSave", FUN_005f2660,
                     "save the animation pa influence file of the specified clip");
        FUN_00c87e30(functions, "AnimationPaInfluenceAdd", FUN_005f2670,
                     "add animation pa influence file of the specified clip");
        FUN_00c87e30(functions, "AnimationGetActiveStates", FUN_005f2680,
                     "get state machine's active states");
        FUN_00c87e30(functions, "AnimationSetActiveState", FUN_005f2910,
                     "set state machine's active state");
        FUN_00c87e30(functions, "AnimationSetAnimationStateFlag", FUN_005f2b90,
                     "recursive enable AnimationState enable/disable & clip ExcludePreLoad flag");
        FUN_00c87e30(functions, "AnimationEnableCollectConditionResult", FUN_005f3280,
                     "enable collect condition result");
        FUN_00c87e30(functions, "AnimationGetConditionResult", FUN_005f3370,
                     "get condition result");
        FUN_00c87e30(functions, "AnimationAddCheckConditionResult", FUN_005f3590,
                     "add check condition result");
        FUN_00c87e30(functions, "AnimationSetupDelegates", FUN_005f3770, "setup delegaes");
    }
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "CharacterSetProxyCaptureTarget", FUN_007d6590,
                     "set the character proxy capture target");
        FUN_00c87e30(functions, "CharacterResetProxyCaptureTarget", FUN_007d6930,
                     "reset the character proxy capture target");
        FUN_00c87e30(functions, "CharacterSetProxyAttachOwner", FUN_007d6b30,
                     "set the character proxy attach owner");
        FUN_00c87e30(functions, "CharacterResetProxyAttachOwner", FUN_007d6f50,
                     "reset the character proxy attach owner");
        FUN_00c87e30(functions, "CharacterUpdateProxyAndSensors", FUN_007d7150,
                     "update the character proxy and sensor");
        FUN_00c87e30(functions, "CharacterGetProxyDynamics", FUN_007d7490,
                     "get the character proxy dynamics");
        FUN_00c87e30(functions, "CharacterGetConstraintEntities", FUN_007d7620,
                     "get the constraint entities from argument entity");
        FUN_00c87e30(functions, "CharacterGetConstraintEntities2", FUN_007d7950,
                     "get the constraint entities from argument entity");
        FUN_00c87e30(functions, "CharacterGetGameObjectExts", FUN_007d7c80,
                     "get the game object extensions from argument entity");
        FUN_00c87e30(functions, "CharacterHangDynamicsHasMeshSectionResultPicker", FUN_007d7f90,
                     "get the hang dynamics has mesh section result picker");
        FUN_00c87e30(functions, "CharacterHangDynamicsHasMeshSectionResultLog", FUN_007d83c0,
                     "get the hang dynamics has mesh section result log");
        FUN_00c87e30(functions, "CharacterColliderPenetrationHistoryPicker", FUN_007d8880,
                     "get the penetration history picker");
        FUN_00c87e30(functions, "CharacterUpdateProxyEventSubscribe", FUN_007d8be0,
                     "update the character proxy event subscribe");
        FUN_00c87e30(functions, "FindCondorPartsGroup", FUN_007d8ca0,
                     "find the condor parts group");
        FUN_00c87e30(functions, "GetCondorPartsId", FUN_007d8e60, "GetCondorPartsId");
    }
    FUN_002370b0();
    FUN_00a31aa0();
    FUN_008c25c0();
    registerCondorFurParam();
    FUN_0052e170();
    registerFurControlManager();
    registerPlayerSwingParamExt();
    registerSkinDynamicsControlExt();
    registerFadeController();
    registerDynamicLight();
    registerSmallAnimalNaviPointManager();
    FUN_0087afb0();
    FUN_00830fb0();
    registerMaterialLightExt();
    registerDistanceSwitchExt();
    registerWaterSampler();
    FUN_009f4a10(0, 0, 0x100);
    FUN_009f6ea0(0, 0, 0x100);
    FUN_009f5f50(0, 0, 0x100);
    FUN_00b790b0();
    registerChildSelectionCycler();
    FUN_00b7d280(0, 0, 0x100);
    FUN_00a029f0(0, 0, 0x100);
    FUN_00b76850(0, 0, 0x100);
    FUN_00b774e0(0, 0, 0x100);
    FUN_00b82a70(0, 0, 0x100);
    FUN_00b7e070(0, 0, 0x100);
    FUN_00b800c0(0, 0, 0x100);
    FUN_00b81030(0, 0, 0x100);
    FUN_00b81ca0(0, 0, 0x100);
    FUN_00b83fb0(0, 0, 0x100);
    FUN_00b85570(0, 0, 0x100);
    FUN_00b85dd0(0, 0, 0x100);
    FUN_00b87f10(0, 0, 0x100);
    FUN_00a06650(0, 0, 0x100);
    registerRegion();
    registerCloneMaterialExt();
    FUN_005a7130(0, 0, 0x100);
    FUN_005fb1d0();
    FUN_007dfc40();
    registerPhysicsExtraAttr();
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "PhysicsRebuildCollisionCache", FUN_00a13d70,
                     "rebuild collision cache");
        FUN_00c87e30(functions, "PhysicsThrowProjectile", FUN_00a13f30, "throw projectile");
        FUN_00c87e30(functions, "PhysicsDetachProjectile", FUN_00a144c0, "detach projectile");
        FUN_00c87e30(functions, "PhysicsDetachAllProjectile", FUN_00a14650,
                     "detach all projectile");
        FUN_00c87e30(functions, "PhysicsGetNumAttachedProjectile", FUN_00a14710,
                     "get number of attached projectiles");
        FUN_00c87e30(functions, "PhysicsGetAttachedProjectileList", FUN_00a14760,
                     "get name list of attached projectiles");
        FUN_00c87e30(functions, "PhysicsIsAttachedProjectile", FUN_00a148f0,
                     "is attached projectile");
        FUN_00c87e30(functions, "PhysicsClearAttachingProjectileTemplate", FUN_00a14a50,
                     "clear attaching projectile template");
        FUN_00c87e30(functions, "PhysicsSetAPFlag_Unused", FUN_00a14a60, "set spear flag (unused)");
        FUN_00c87e30(functions, "PhysicsSetAPFlag_BusyLookAt", FUN_00a14bf0,
                     "set spear flag (busy_lookat)");
        FUN_00c87e30(functions, "PhysicsSetAPFlag_BusyHold", FUN_00a14d80,
                     "set spear flag (busy_hold)");
        FUN_00c87e30(functions, "PhysicsSetAPFlag_BusyPull", FUN_00a14f10,
                     "set spear flag (budy_pull)");
        FUN_00c87e30(functions, "PhysicsAttachProjectileToNearestPointOnMesh", FUN_00a150a0,
                     "attach projectile immediate");
        FUN_00c87e30(functions, "PhysicsAttachProjectileToTriangle", FUN_00a156b0,
                     "attach projectile immediate");
        FUN_00c87e30(functions, "PhysicsAddForceField", FUN_00a15a10, "add force field");
        FUN_00c87e30(functions, "PhysicsRestoreBodyTransform", FUN_00a12990,
                     "restore body transform");
        FUN_00c87e30(functions, "PhysicsSetSplashEffect", FUN_00a15b00, "set splash effect");
        FUN_00c87e30(functions, "PhysicsSetCondorTailPulseForceField", FUN_00a12870,
                     "set condor tail pulse force field");
        FUN_00c87e30(functions, "PhysicsCondorStateGetNumSpearInfo", FUN_00a15c40,
                     "get num spearinfo");
        FUN_00c87e30(functions, "PhysicsCondorStateRestoreSpearInfo", FUN_00a15c80,
                     "restore spearinfo");
    }
    if (Source00e70120 *source = D_5938c40->unknown38->source) {
        source->callbacks.pushOwned(Callback00e70120(1, FUN_0021c600, 0));
        source->callbacks.pushOwned(Callback00e70120(2, FUN_0021c620, 0));
        source->callbacks.pushOwned(Callback00e70120(3, FUN_0021c640, 0));
        source->callbacks.pushOwned(Callback00e70120(5, FUN_0021c650, 0));
        source->callbacks.pushOwned(Callback00e70120(6, FUN_0021c660, 0));
        source->callbacks.pushOwned(Callback00e70120(15, FUN_0021c670, 0));
    }
    FUN_00a54ad0();
    FUN_00872c10();
    registerSubTitleParam();
    registerSubTitleParameters();
    registerSubtitleSystemTask();
    FUN_0092ddb0();
    FUN_008f61f0();
    FUN_0085eb50();
    FUN_0080b770();
    FUN_00877a30(0, 0, 0x100);
    FUN_008787e0(0, 0, 0x100);
    FUN_00829c80(0, 0, 0x100);
    FUN_0084cdc0();
    FUN_00b48280(0, 0, 0x100);
    FUN_00b473b0(0, 0, 0x100);
    FUN_007da900();
    registerTrackingExt();
    if (Object016b89c8 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "AddTrackingExt", FUN_00830b30, "Add TrackingExt");
        FUN_00c87e30(functions, "DelTrackingExt", FUN_00830d10, "Del TrackingExt");
    }

    /* the objects the game holds: the permanents, the table of objects
     * by type, the effects of electricity, each made and taken by its
     * reference; a type is read once the name is made (0x1d5b1c, 0x1d5d51) */
    held8.set(D_5945a38->object(Name("Permanents"), D_581bce8));
    held48.set(FUN_008191e0());
    held50.set(D_5945a38->object(electricityEffectsName(), D_581b1f8));

    held58.set(createPhysics());

    /* the objects the game holds, each made and taken by its reference
     * (0x1d6e44 to 0x1d8c44) */
    held98.set(static_cast<Owner01336680 *>(createUnnamedOwner()));
    helda0.set(new Object016c7040);
    held18.set(createNavmeshManager());
    held20.set(new Object016adf38);
    held28.set(new Object016ac780);
    held30.set(createPaManagerTask());
    held38.set(new Object016a78c8);
    held40.set(static_cast<Cameras00617af0 *>(FUN_005fb120()));
    held60.set(createVolumeManager());
    held68.set(static_cast<Object016aeb28 *>(createPathManager()));
    held70.set(FUN_007dfb90());
    held78.set(static_cast<Member057c9390_78 *>(FUN_00a319f0()));
    held80.set(createMissionCommands());
    held88.set(createMissionCommandsBreak());
    held90.set(new Object00217450);
    heldb0.set(createFurControlManager());
    heldb8.set(static_cast<Object016a7758 *>(createFadeController()));
    heldc0.set(new Object016ae5d0);
    heldc8.set(static_cast<SmallAnimalNaviPointManager *>(createSmallAnimalNaviPointManager()));
    heldd0.set(createMenuManager());
    helda8.set(new Object016b0f48);
    helda8.get()->initialize();
    helde8.set(createSpellSystemTask());
    heldf0.set(createGuideSystemTask());
    heldf8.set(createSubtitleSystemTask());
    held110.set(createEnvironmentManager());
    held118.set(new Object016b1bc8);
    held118.get()->create();
    held120.set(new Object00a073a0);
    held130.set(FUN_00a285e0());
    held138.set(new Object016aec40);

    /* the names of the physics' tables, the decals' nodes, the version's name
     * and the script's functions (0x1d8cf4 to 0x1db848) */
    setRayFilterNames();
    setUserFlagNames();
    setNonContactGroupNames();
    createDecalGroups();
    D_5938c40->unknowne8.get()->unknown2c = 1;
    D_5938c40->queue->recordCallback = FUN_00a04750;
    D_5938c40->queue->secondRecordCallback = FUN_00a036a0;
    addCommand("trico", &D_57c98e0);
    D_5938c40->unknown168 = Name("unversioned");
    registerGameFunctions(D_5938c40->functions);
    FUN_00c87e30(D_5938c40->functions, "PrintFps", FUN_00203740,
                 "PrintFps() Print fps, cputime, gputime.");
    D_5938c40->world.get()->Environment->record2b0->unknown24c = 0;
    heldb8.get()->clearSystemValue();
    return 1;
}
