/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00e53790.cpp, leaf_00e538e0.cpp, leaf_00d24a20.cpp, leaf_00d24a10.cpp, leaf_00cb7500.cpp, leaf_00cb7510.cpp, leaf_00cb7520.cpp, leaf_00cb76a0.cpp, leaf_00cb76b0.cpp, leaf_00cb7830.cpp, leaf_00d68450.cpp, leaf_00d68460.cpp, leaf_00d69050.cpp, leaf_00d69060.cpp, leaf_00c5a000.cpp, leaf_00c5a150.cpp, leaf_00c54fd0.cpp, leaf_00c54fe0.cpp, leaf_00d45e30.cpp, leaf_00d45fb0.cpp, leaf_00d45fc0.cpp, leaf_00d461a0.cpp, leaf_00d0b590.cpp, leaf_00d0b7e0.cpp, leaf_00c1de30.cpp, leaf_00c1df80.cpp, func_00e63c90.cpp, leaf_00e63c80.cpp, leaf_00c1df90.cpp, leaf_00c1e110.cpp, leaf_00d1f600.cpp, leaf_00d1f7c0.cpp, leaf_00e94b50.cpp, leaf_00e94ca0.cpp, leaf_00e94e70.cpp, leaf_00e94ff0.cpp, leaf_00d303c0.cpp, leaf_00d30540.cpp, leaf_00d42af0.cpp, leaf_00d42ca0.cpp, leaf_00d6de50.cpp, leaf_00d6e020.cpp, leaf_00e97eb0.cpp, leaf_00e980c0.cpp, leaf_00c68d00.cpp, leaf_00c68f20.cpp, leaf_00c68720.cpp, leaf_00c688b0.cpp, leaf_00c688c0.cpp, leaf_00c68af0.cpp, leaf_00d64f10.cpp, leaf_00d650d0.cpp, leaf_00e96920.cpp, leaf_00e96a70.cpp, leaf_00c5f1d0.cpp, leaf_00c5f330.cpp, leaf_00c5f340.cpp, leaf_00c5f490.cpp, leaf_00c296e0.cpp, leaf_00c29890.cpp, leaf_00c29a60.cpp, leaf_00c29bf0.cpp, leaf_00e643c0.cpp, leaf_00e64530.cpp, leaf_00e64640.cpp, leaf_00e64790.cpp, leaf_00e647d0.cpp, leaf_00e64940.cpp, leaf_00d51fd0.cpp, leaf_00d52150.cpp, leaf_00c81980.cpp, leaf_00c81ad0.cpp, leaf_00d48310.cpp, leaf_00d48460.cpp, leaf_00c1f3b0.cpp, leaf_00c1f5d0.cpp, leaf_00c81e30.cpp, leaf_00c81f80.cpp, leaf_00e63ed0.cpp, leaf_00e64090.cpp, leaf_00e64c80.cpp, leaf_00e64df0.cpp, leaf_00e98b00.cpp, leaf_00e98af0.cpp, leaf_00cbd730.cpp, leaf_00cbd990.cpp, leaf_00df3830.cpp, leaf_00df39b0.cpp, leaf_00d00a40.cpp, leaf_00d00ca0.cpp, leaf_00c2a5d0.cpp, leaf_00c2a720.cpp, leaf_00d48670.cpp, leaf_00d48840.cpp, leaf_00d48af0.cpp, leaf_00d48cc0.cpp, leaf_00d881a0.cpp, leaf_00d88300.cpp, leaf_00d88310.cpp, leaf_00d88590.cpp, leaf_00d86290.cpp, leaf_00d86280.cpp, leaf_00d85e70.cpp, leaf_00d86000.cpp, leaf_00d7f280.cpp, leaf_00d7f440.cpp, leaf_00d85060.cpp, leaf_00d85220.cpp, leaf_00e57d60.cpp, leaf_00e57eb0.cpp, leaf_00e5a170.cpp, leaf_00e5a340.cpp, leaf_00e5acb0.cpp, leaf_00e5ae90.cpp, leaf_00c91c60.cpp, leaf_00c91db0.cpp, leaf_00c91dc0.cpp, leaf_00c91f10.cpp, leaf_00c925d0.cpp, leaf_00c92720.cpp, leaf_00c92e70.cpp, leaf_00c92fc0.cpp, leaf_00c932a0.cpp, leaf_00c93420.cpp, leaf_00c64bc0.cpp, leaf_00c64d10.cpp, leaf_00cc9e40.cpp, leaf_00cc9f90.cpp, leaf_00c93570.cpp, leaf_00c936c0.cpp, leaf_00c23b00.cpp, leaf_00c23c60.cpp, leaf_00c23c70.cpp, leaf_00c23dc0.cpp, leaf_00c23ea0.cpp, leaf_00c23ff0.cpp, leaf_00c24610.cpp, leaf_00c24790.cpp, leaf_00d8ae20.cpp, leaf_00d8af70.cpp, leaf_00ca2720.cpp, leaf_00ca2870.cpp, leaf_00ca2960.cpp, leaf_00ca2bb0.cpp, leaf_00d48d60.cpp, leaf_00d48ee0.cpp, leaf_00d49070.cpp, leaf_00d49250.cpp, leaf_00d48ef0.cpp, leaf_00d49060.cpp, leaf_00e96f30.cpp, leaf_00e97110.cpp, leaf_013b55b0.cpp, leaf_00d0dd90.cpp, leaf_00d0dda0.cpp, leaf_00d0def0.cpp, leaf_00e5b650.cpp, leaf_00e5b7d0.cpp, leaf_00d4d250.cpp, leaf_00d4d3a0.cpp, leaf_00c250f0.cpp, leaf_00c25240.cpp, leaf_00c25350.cpp, leaf_00c254d0.cpp, leaf_00d637b0.cpp, leaf_00d63910.cpp, leaf_00d63920.cpp, leaf_00d63a90.cpp, leaf_00d63aa0.cpp, leaf_00d63c10.cpp, leaf_00d63c20.cpp, leaf_00d63da0.cpp, leaf_00d63db0.cpp, leaf_00d63f00.cpp, leaf_00d64040.cpp, leaf_00d641d0.cpp, leaf_00d56990.cpp, leaf_00d56b00.cpp, leaf_00d56b10.cpp, leaf_00d56c60.cpp, leaf_00e97800.cpp, leaf_00e97950.cpp, leaf_00d57060.cpp, leaf_00d571c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e53790(void *, const Name &name);
void FUN_00e538e0(Object00cb65f0 *object);
Object016b9108 *FUN_00d24840(void *, const Name &name);
void FUN_00d24a10(Object00cb65f0 *object);
Object016b9108 *FUN_00cb7500(void *, const Name &name);
void FUN_00cb7510(Object00cb65f0 *object);
Object016b9108 *FUN_00cb7520(void *, const Name &name);
void FUN_00cb76a0(Object00cb65f0 *object);
Object016b9108 *FUN_00cb76b0(void *, const Name &name);
void FUN_00cb7830(Object00cb65f0 *object);
Object016b9108 *FUN_00d68450(void *, const Name &name);
void FUN_00d68460(Object00cb65f0 *object);
Object016b9108 *FUN_00d69050(void *, const Name &name);
void FUN_00d69060(Object00cb65f0 *object);
Object016b9108 *FUN_00c5a000(void *, const Name &name);
void FUN_00c5a150(Object00cb65f0 *object);
Object016b9108 *FUN_00c54fd0(void *, const Name &name);
void FUN_00c54fe0(Object00cb65f0 *object);
Object016b9108 *FUN_00d45e30(void *, const Name &name);
void FUN_00d45fb0(Object00cb65f0 *object);
Object016b9108 *FUN_00d45fc0(void *, const Name &name);
void FUN_00d461a0(Object00cb65f0 *object);
Object016b9108 *FUN_00d0b590(void *, const Name &name);
void FUN_00d0b7e0(Object00cb65f0 *object);
Object016b9108 *FUN_00c1de30(void *, const Name &name);
void FUN_00c1df80(Object00cb65f0 *object);
Object016b9108 *FUN_00e63af0(void *, const Name &name);
void FUN_00e63c80(Object00cb65f0 *object);
Object016b9108 *FUN_00c1df90(void *, const Name &name);
void FUN_00c1e110(Object00cb65f0 *object);
Object016b9108 *FUN_00d1f600(void *, const Name &name);
void FUN_00d1f7c0(Object00cb65f0 *object);
Object016b9108 *FUN_00e94b50(void *, const Name &name);
void FUN_00e94ca0(Object00cb65f0 *object);
Object016b9108 *FUN_00e94e70(void *, const Name &name);
void FUN_00e94ff0(Object00cb65f0 *object);
Object016b9108 *FUN_00d303c0(void *, const Name &name);
void FUN_00d30540(Object00cb65f0 *object);
Object016b9108 *FUN_00d42af0(void *, const Name &name);
void FUN_00d42ca0(Object00cb65f0 *object);
Object016b9108 *FUN_00d6de50(void *, const Name &name);
void FUN_00d6e020(Object00cb65f0 *object);
Object016b9108 *FUN_00e97eb0(void *, const Name &name);
void FUN_00e980c0(Object00cb65f0 *object);
Object016b9108 *FUN_00c68d00(void *, const Name &name);
void FUN_00c68f20(Object00cb65f0 *object);
Object016b9108 *FUN_00c68720(void *, const Name &name);
void FUN_00c688b0(Object00cb65f0 *object);
Object016b9108 *FUN_00c688c0(void *, const Name &name);
void FUN_00c68af0(Object00cb65f0 *object);
Object016b9108 *FUN_00d64f10(void *, const Name &name);
void FUN_00d650d0(Object00cb65f0 *object);
Object016b9108 *FUN_00e96920(void *, const Name &name);
void FUN_00e96a70(Object00cb65f0 *object);
Object016b9108 *FUN_00c5f1d0(void *, const Name &name);
void FUN_00c5f330(Object00cb65f0 *object);
Object016b9108 *FUN_00c5f340(void *, const Name &name);
void FUN_00c5f490(Object00cb65f0 *object);
Object016b9108 *FUN_00c296e0(void *, const Name &name);
void FUN_00c29890(Object00cb65f0 *object);
Object016b9108 *FUN_00c29a60(void *, const Name &name);
void FUN_00c29bf0(Object00cb65f0 *object);
Object016b9108 *FUN_00e643c0(void *, const Name &name);
void FUN_00e64530(Object00cb65f0 *object);
Object016b9108 *FUN_00e64640(void *, const Name &name);
void FUN_00e64790(Object00cb65f0 *object);
Object016b9108 *FUN_00e647d0(void *, const Name &name);
void FUN_00e64940(Object00cb65f0 *object);
Object016b9108 *FUN_00d51fd0(void *, const Name &name);
void FUN_00d52150(Object00cb65f0 *object);
Object016b9108 *FUN_00c81980(void *, const Name &name);
void FUN_00c81ad0(Object00cb65f0 *object);
Object016b9108 *FUN_00d48310(void *, const Name &name);
void FUN_00d48460(Object00cb65f0 *object);
Object016b9108 *FUN_00c1f3b0(void *, const Name &name);
void FUN_00c1f5d0(Object00cb65f0 *object);
Object016b9108 *FUN_00c81e30(void *, const Name &name);
void FUN_00c81f80(Object00cb65f0 *object);
Object016b9108 *FUN_00e63ed0(void *, const Name &name);
void FUN_00e64090(Object00cb65f0 *object);
Object016b9108 *FUN_00e64c80(void *, const Name &name);
void FUN_00e64df0(Object00cb65f0 *object);
Object016b9108 *FUN_00e988c0(void *, const Name &name);
void FUN_00e98af0(Object00cb65f0 *object);
Object016b9108 *FUN_00cbd730(void *, const Name &name);
void FUN_00cbd990(Object00cb65f0 *object);
Object016b9108 *FUN_00df3830(void *, const Name &name);
void FUN_00df39b0(Object00cb65f0 *object);
Object016b9108 *FUN_00d00a40(void *, const Name &name);
void FUN_00d00ca0(Object00cb65f0 *object);
Object016b9108 *FUN_00c2a5d0(void *, const Name &name);
void FUN_00c2a720(Object00cb65f0 *object);
Object016b9108 *FUN_00d48670(void *, const Name &name);
void FUN_00d48840(Object00cb65f0 *object);
Object016b9108 *FUN_00d48af0(void *, const Name &name);
void FUN_00d48cc0(Object00cb65f0 *object);
Object016b9108 *FUN_00d881a0(void *, const Name &name);
void FUN_00d88300(Object00cb65f0 *object);
Object016b9108 *FUN_00d88310(void *, const Name &name);
void FUN_00d88590(Object00cb65f0 *object);
Object016b9108 *FUN_00d86010(void *, const Name &name);
void FUN_00d86280(Object00cb65f0 *object);
Object016b9108 *FUN_00d85e70(void *, const Name &name);
void FUN_00d86000(Object00cb65f0 *object);
Object016b9108 *FUN_00d7f280(void *, const Name &name);
void FUN_00d7f440(Object00cb65f0 *object);
Object016b9108 *FUN_00d85060(void *, const Name &name);
void FUN_00d85220(Object00cb65f0 *object);
Object016b9108 *FUN_00e57d60(void *, const Name &name);
void FUN_00e57eb0(Object00cb65f0 *object);
Object016b9108 *FUN_00e5a170(void *, const Name &name);
void FUN_00e5a340(Object00cb65f0 *object);
Object016b9108 *FUN_00e5acb0(void *, const Name &name);
void FUN_00e5ae90(Object00cb65f0 *object);
Object016b9108 *FUN_00c91c60(void *, const Name &name);
void FUN_00c91db0(Object00cb65f0 *object);
Object016b9108 *FUN_00c91dc0(void *, const Name &name);
void FUN_00c91f10(Object00cb65f0 *object);
Object016b9108 *FUN_00c925d0(void *, const Name &name);
void FUN_00c92720(Object00cb65f0 *object);
Object016b9108 *FUN_00c92e70(void *, const Name &name);
void FUN_00c92fc0(Object00cb65f0 *object);
Object016b9108 *FUN_00c932a0(void *, const Name &name);
void FUN_00c93420(Object00cb65f0 *object);
Object016b9108 *FUN_00c64bc0(void *, const Name &name);
void FUN_00c64d10(Object00cb65f0 *object);
Object016b9108 *FUN_00cc9e40(void *, const Name &name);
void FUN_00cc9f90(Object00cb65f0 *object);
Object016b9108 *FUN_00c93570(void *, const Name &name);
void FUN_00c936c0(Object00cb65f0 *object);
Object016b9108 *FUN_00c23b00(void *, const Name &name);
void FUN_00c23c60(Object00cb65f0 *object);
Object016b9108 *FUN_00c23c70(void *, const Name &name);
void FUN_00c23dc0(Object00cb65f0 *object);
Object016b9108 *FUN_00c23ea0(void *, const Name &name);
void FUN_00c23ff0(Object00cb65f0 *object);
Object016b9108 *FUN_00c24610(void *, const Name &name);
void FUN_00c24790(Object00cb65f0 *object);
Object016b9108 *FUN_00d8ae20(void *, const Name &name);
void FUN_00d8af70(Object00cb65f0 *object);
Object016b9108 *FUN_00ca2720(void *, const Name &name);
void FUN_00ca2870(Object00cb65f0 *object);
Object016b9108 *FUN_00ca2960(void *, const Name &name);
void FUN_00ca2bb0(Object00cb65f0 *object);
Object016b9108 *FUN_00d48d60(void *, const Name &name);
void FUN_00d48ee0(Object00cb65f0 *object);
Object016b9108 *FUN_00d49070(void *, const Name &name);
void FUN_00d49250(Object00cb65f0 *object);
Object016b9108 *FUN_00d48ef0(void *, const Name &name);
void FUN_00d49060(Object00cb65f0 *object);
Object016b9108 *FUN_00e96f30(void *, const Name &name);
void FUN_00e97110(Object00cb65f0 *object);
Object016b9108 *FUN_00d0daf0(void *, const Name &name);
void FUN_00d0dd90(Object00cb65f0 *object);
Object016b9108 *FUN_00d0dda0(void *, const Name &name);
void FUN_00d0def0(Object00cb65f0 *object);
Object016b9108 *FUN_00e5b650(void *, const Name &name);
void FUN_00e5b7d0(Object00cb65f0 *object);
Object016b9108 *FUN_00d4d250(void *, const Name &name);
void FUN_00d4d3a0(Object00cb65f0 *object);
Object016b9108 *FUN_00c250f0(void *, const Name &name);
void FUN_00c25240(Object00cb65f0 *object);
Object016b9108 *FUN_00c25350(void *, const Name &name);
void FUN_00c254d0(Object00cb65f0 *object);
Object016b9108 *FUN_00d637b0(void *, const Name &name);
void FUN_00d63910(Object00cb65f0 *object);
Object016b9108 *FUN_00d63920(void *, const Name &name);
void FUN_00d63a90(Object00cb65f0 *object);
Object016b9108 *FUN_00d63aa0(void *, const Name &name);
void FUN_00d63c10(Object00cb65f0 *object);
Object016b9108 *FUN_00d63c20(void *, const Name &name);
void FUN_00d63da0(Object00cb65f0 *object);
Object016b9108 *FUN_00d63db0(void *, const Name &name);
void FUN_00d63f00(Object00cb65f0 *object);
Object016b9108 *FUN_00d64040(void *, const Name &name);
void FUN_00d641d0(Object00cb65f0 *object);
Object016b9108 *FUN_00d56990(void *, const Name &name);
void FUN_00d56b00(Object00cb65f0 *object);
Object016b9108 *FUN_00d56b10(void *, const Name &name);
void FUN_00d56c60(Object00cb65f0 *object);
Object016b9108 *FUN_00e97800(void *, const Name &name);
void FUN_00e97950(Object00cb65f0 *object);
Object016b9108 *FUN_00d57060(void *, const Name &name);
void FUN_00d571c0(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_00c52960();
void FUN_00c5a380();
void FUN_00d00e40();
void FUN_00d52460();
void FUN_00c2f210(Object016b9108 *(*create)(Type00503fb0 *, const Name &),
                  void (*destroy)(Object016b9108 *), int flags);
void FUN_00c7aee0();
void FUN_00d76a10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d76fb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d781a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d7cdd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d70d10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d74760(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d7a090(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d7b980(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d7f5b0();
void FUN_00c2a990(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e53e00();
void FUN_00e58dd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00c93c40();
void FUN_00d1ffc0();
void FUN_00c21190(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cbf840();
void FUN_00ca4420();
void FUN_00ceb0b0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cebf60(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf2ea0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd7680(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccb200(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e8efc0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cef4c0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd5ca0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd66d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ceeba0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ced910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ce9810(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cea8c0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd0750(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd1390(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd1910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd2510(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd2de0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccdee0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccee50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccf5d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccffd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccdac0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd54f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e90550(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e90e90(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e92100(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cd3b40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e93480(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e93be0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ccbc40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cccd40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfb350(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cee470(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf5df0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf67f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfe520(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf8500(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf8d10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfa050(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfa910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfbc40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cfc5d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf9690(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cf0010(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e03660();
void FUN_00be6470(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00be8ef0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bdbb50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00be1050(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00be42d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00be4d30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00be58a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bdc120(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bdd2f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00dfdaf0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bde850(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bf0510(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bf1e30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bf7f50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bf5f90(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bea510(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e01820(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e01d40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00e029f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00dff610(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bedcb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00befa80(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00dfe9a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bf9780(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfaa60(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfb3e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfbd60(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfc6e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfd060(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfd9e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00bfe2a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00d15970();
void FUN_00e5fd10();
/* the calls after the last registration (0xe5374a, 0xe5374f; 0xe5377e a tail jump) */
void FUN_00d57330();
void FUN_00d5d260();
void FUN_00c15920(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of ConfigData hands the registry as its ninth argument: D_57ac998,
 * an 8-byte object: its vptr 0x16d2da8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016d2d98;
extern Object016d2d98 D_57ac998;

/* derived names: the object the registration of SceneRoot hands the registry as its ninth argument: D_17ac840,
 * an 8-byte object: its vptr 0x16ba430 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ba420;
extern Object016ba420 D_17ac840;

/* derived names: the object the registration of Texture hands the registry as its ninth argument: D_57ac870,
 * an 8-byte object: its vptr 0x16baa90 alone; its class is not modelled here, so it is declared and its address passed */
class Object016baa80;
extern Object016baa80 D_57ac870;

/* derived names: the object the registration of TextureArray hands the registry as its ninth argument: D_57ac9b0,
 * an 8-byte object: its vptr 0x16be3f8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016be3e8;
extern Object016be3e8 D_57ac9b0;

/* derived names: the object the registration of GeometryBuffer hands the registry as its ninth argument: D_17ac788,
 * an 8-byte object: its vptr 0x16b8710 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8700;
extern Object016b8700 D_17ac788;

/* derived names: the object the registration of InstancePatchExt hands the registry as its ninth argument: D_57ac9a0,
 * an 8-byte object: its vptr 0x16bdf88 alone; its class is not modelled here, so it is declared and its address passed */
class Object016bdf78;
extern Object016bdf78 D_57ac9a0;

/* derived names: the object the registration of BoundingVolume hands the registry as its ninth argument: D_57ac9b8,
 * an 8-byte object: its vptr 0x16d32c8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016d32b8;
extern Object016d32b8 D_57ac9b8;

/* derived names: the object the registration of OccluderVolume hands the registry as its ninth argument: D_17ac7e8,
 * an 8-byte object: its vptr 0x16b9150 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b9140;
extern Object016b9140 D_17ac7e8;

/* derived names: the object the registration of SHBlend hands the registry as its ninth argument: D_17ac848,
 * an 8-byte object: its vptr 0x16ba4d8 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ba4c8;
extern Object016ba4c8 D_17ac848;

/* derived names: the object the registration of SwingBuffer hands the registry as its ninth argument: D_57ac8b8,
 * an 8-byte object: its vptr 0x16bae00 alone; its class is not modelled here, so it is declared and its address passed */
class Object016badf0;
extern Object016badf0 D_57ac8b8;

/* derived names: the object the registration of FurEffectBuffer hands the registry as its ninth argument: D_57ac8b0,
 * an 8-byte object: its vptr 0x16bad08 alone; its class is not modelled here, so it is declared and its address passed */
class Object016bacf8;
extern Object016bacf8 D_57ac8b0;

/* derived names: the object the registration of CustomShader hands the registry as its ninth argument: D_17ac770,
 * an 8-byte object: its vptr 0x16b8348 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8338;
extern Object016b8338 D_17ac770;

/* derived names: the object the registration of Mesh hands the registry as its ninth argument: D_17ac7b0,
 * an 8-byte object: its vptr 0x16b8c60 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8c50;
extern Object016b8c50 D_17ac7b0;

/* derived names: the object the registration of Skeleton hands the registry as its ninth argument: D_17ac850,
 * an 8-byte object: its vptr 0x16ba6a0 alone; its class is not modelled here, so it is declared and its address passed */
class Object016ba690;
extern Object016ba690 D_17ac850;

/* derived names: the object the registration of SkinCluster hands the registry as its ninth argument: D_57ac9a8,
 * an 8-byte object: its vptr 0x16be300 alone; its class is not modelled here, so it is declared and its address passed */
class Object016be2f0;
extern Object016be2f0 D_57ac9a8;

/* derived names: the object the registration of SkinMesh hands the registry as its ninth argument: D_17ac858,
 * an 8-byte object: its vptr 0x16d2338 alone; its class is not modelled here, so it is declared and its address passed */
class Object016d2328;
extern Object016d2328 D_17ac858;

/* derived names: the object the registration of SphereOccluderExt hands the registry as its ninth argument: D_17ac860,
 * an 8-byte object: its vptr 0x16baa10 alone; its class is not modelled here, so it is declared and its address passed */
class Object016baa00;
extern Object016baa00 D_17ac860;

/* the registered types of ConfigData, RenderSettings, ObjectArrayBase, ObjectArray, ReferenceArray, Task, TaskManager, EntityExt, BoundingBoxCalculator, InstanceCtx, SceneRoot, Projector, Camera, ForceEmitter, CameraController, RenderBatch, ShadingGroup, RenderShape, RenderResource, RenderViewport, Texture, TextureArray, GeometryBuffer, InstanceBuffer, InstanceBuffer2, StreamBuffer, ShadowGeometry, ActionHandler, EventHandlerExt, Decal, DecalGroup, Instance, InstanceGroup, InstancePatchExt, SkinningSettings, LightingSettings, CommonShaderSettings, CascadeSettings, LightProbe, IndirectVolume, LightVolumeExt, BoundingVolume, OccluderVolume, FogVolume, Portal, EffectRenderer, SHBlend, SHGrid, SwingCommonParam, SwingExt, SwingBuffer, GrassType, FurType, FurEffectBuffer, CloudEffect, ScreenEffect, UnderwaterPostEffect, MaterialTexture, Material, MaterialDesc, MaterialCompositeLayer, MaterialComposite, ExtraMaterialData, ParticleMaterialDefinition, MaterialDefinitionLayer, CustomShaderParam, CustomShaderTexture, CustomShader, CustomShaderLibrary, World, Mesh, Model, Bone, Skeleton, SkeletonDataBind, SkinCluster, RdNode, Ragdoll, FacialWeightMap, SkinMesh, DebugMeshDisp, DebugMesh, SphereOccluderParamElem, SphereOccluderParam, SphereOccluderBoneParamElem, SphereOccluderBoneParam, SphereOccluderParamSet, SphereOccluderExt, SoundBuffer, Sound, SoundContext, SoundParam */
extern Type00503fb0 *D_598cb18; /* derived name */
extern Type00503fb0 *D_59485d0; /* derived name */
extern Type00503fb0 *D_59459e0; /* derived name */
extern Type00503fb0 *D_59459e8; /* derived name */
extern Type00503fb0 *D_59459f0; /* derived name */
extern Type00503fb0 *D_5989ad0; /* derived name */
extern Type00503fb0 *D_5989c00; /* derived name */
extern Type00503fb0 *D_59391e0; /* derived name */
extern Type00503fb0 *D_5939088; /* derived name */
extern Type00503fb0 *D_5948af8; /* derived name */
extern Type00503fb0 *D_5948b00; /* derived name */
extern Type00503fb0 *D_5947380; /* derived name */
extern Type00503fb0 *D_5938308; /* derived name */
extern Type00503fb0 *D_5a8cc40; /* derived name */
extern Type00503fb0 *D_5938310; /* derived name */
extern Type00503fb0 *D_5948178; /* derived name */
extern Type00503fb0 *D_5a8d7e0; /* derived name */
extern Type00503fb0 *D_5a8d7e8; /* derived name */
extern Type00503fb0 *D_5948890; /* derived name */
extern Type00503fb0 *D_59488e8; /* derived name */
extern Type00503fb0 *D_5989e80; /* derived name */
extern Type00503fb0 *D_5a8dba0; /* derived name */
extern Type00503fb0 *D_593a510; /* derived name */
extern Type00503fb0 *D_593a180; /* derived name */
extern Type00503fb0 *D_593a188; /* derived name */
extern Type00503fb0 *D_5949608; /* derived name */
extern Type00503fb0 *D_5a8d800; /* derived name */
extern Type00503fb0 *D_59394c0; /* derived name */
extern Type00503fb0 *D_59394c8; /* derived name */
extern Type00503fb0 *D_5938700; /* derived name */
extern Type00503fb0 *D_5938708; /* derived name */
extern Type00503fb0 *D_5a8cef0; /* derived name */
extern Type00503fb0 *D_5a8cef8; /* derived name */
extern Type00503fb0 *D_5a8cf00; /* derived name */
extern Type00503fb0 *D_5949068; /* derived name */
extern Type00503fb0 *D_593a8b8; /* derived name */
extern Type00503fb0 *D_5948c30; /* derived name */
extern Type00503fb0 *D_59383c8; /* derived name */
extern Type00503fb0 *D_593a930; /* derived name */
extern Type00503fb0 *D_5a8cdc0; /* derived name */
extern Type00503fb0 *D_5a8cf38; /* derived name */
extern Type00503fb0 *D_5a8dbb8; /* derived name */
extern Type00503fb0 *D_5945a40; /* derived name */
extern Type00503fb0 *D_598c4b8; /* derived name */
extern Type00503fb0 *D_5946de0; /* derived name */
extern Type00503fb0 *D_59389c0; /* derived name */
extern Type00503fb0 *D_5948c38; /* derived name */
extern Type00503fb0 *D_5948d78; /* derived name */
extern Type00503fb0 *D_598a628; /* derived name */
extern Type00503fb0 *D_598a630; /* derived name */
extern Type00503fb0 *D_598a600; /* derived name */
extern Type00503fb0 *D_598a5f8; /* derived name */
extern Type00503fb0 *D_598a580; /* derived name */
extern Type00503fb0 *D_598a590; /* derived name */
extern Type00503fb0 *D_598cda8; /* derived name */
extern Type00503fb0 *D_598cde0; /* derived name */
extern Type00503fb0 *D_598cf20; /* derived name */
extern Type00503fb0 *D_593aa90; /* derived name */
extern Type00503fb0 *D_593aa98; /* derived name */
extern Type00503fb0 *D_593ab08; /* derived name */
extern Type00503fb0 *D_593ab10; /* derived name */
extern Type00503fb0 *D_593ab18; /* derived name */
extern Type00503fb0 *D_593a048; /* derived name */
extern Type00503fb0 *D_5945a58; /* derived name */
extern Type00503fb0 *D_593ab20; /* derived name */
extern Type00503fb0 *D_59383e8; /* derived name */
extern Type00503fb0 *D_59383f0; /* derived name */
extern Type00503fb0 *D_59383f8; /* derived name */
extern Type00503fb0 *D_5938400; /* derived name */
extern Type00503fb0 *D_598a9f0; /* derived name */
extern Type00503fb0 *D_59453d0; /* derived name */
extern Type00503fb0 *D_59453d8; /* derived name */
extern Type00503fb0 *D_5948eb8; /* derived name */
extern Type00503fb0 *D_5948ec8; /* derived name */
extern Type00503fb0 *D_5948ec0; /* derived name */
extern Type00503fb0 *D_5a8da68; /* derived name */
extern Type00503fb0 *D_59473c0; /* derived name */
extern Type00503fb0 *D_59473c8; /* derived name */
extern Type00503fb0 *D_598cf38; /* derived name */
extern Type00503fb0 *D_5948f08; /* derived name */
extern Type00503fb0 *D_59385b0; /* derived name */
extern Type00503fb0 *D_59385b8; /* derived name */
extern Type00503fb0 *D_5949538; /* derived name */
extern Type00503fb0 *D_5949540; /* derived name */
extern Type00503fb0 *D_5949548; /* derived name */
extern Type00503fb0 *D_5949550; /* derived name */
extern Type00503fb0 *D_5949558; /* derived name */
extern Type00503fb0 *D_5949560; /* derived name */
extern Type00503fb0 *D_5949078; /* derived name */
extern Type00503fb0 *D_5949080; /* derived name */
extern Type00503fb0 *D_5a8db98; /* derived name */
extern Type00503fb0 *D_59490a8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598cd88 (guard 0x598cd80), 0x5948708 (guard 0x5948700), 0x5945a00 (guard 0x59459f8), 0x57fd1b0 (guard 0x57fd1a8), 0x5945a10 (guard 0x5945a08), 0x57c93b0 (guard 0x57c93a8), 0x5946dd8 (guard 0x5946dd0), 0x57ca868 (guard 0x57ca860), 0x57ca3b8 (guard 0x57ca3b0), 0x581b900 (guard 0x581b8f8), 0x5819a18 (guard 0x5819a10), 0x58b6598 (guard 0x58b6590), 0x593a578 (guard 0x593a570), 0x57ca858 (guard 0x57ca850), 0x5938360 (guard 0x5938358), 0x5938320 (guard 0x5938318), 0x580e608 (guard 0x580e600), 0x598aa00 (guard 0x598a9f8), 0x59383a0 (guard 0x5938398), 0x593ab00 (guard 0x593aaf8), 0x57ce7a8 (guard 0x57ce7a0), 0x5948190 (guard 0x5948188), 0x5a8d7f8 (guard 0x5a8d7f0), 0x593a568 (guard 0x593a560), 0x593a1c8 (guard 0x593a1c0), 0x581fa70 (guard 0x581fa68), 0x59488f8 (guard 0x59488f0), 0x5a8dbb0 (guard 0x5a8dba8), 0x57ca528 (guard 0x57ca520), 0x593a1b8 (guard 0x593a1b0), 0x593a300 (guard 0x593a2f8), 0x581b920 (guard 0x581b918), 0x5a8da60 (guard 0x5a8da58), 0x5939528 (guard 0x5939520), 0x5939570 (guard 0x5939568), 0x58193c0 (guard 0x58193b8), 0x5819508 (guard 0x5819500), 0x5a8cf10 (guard 0x5a8cf08), 0x5a8cf20 (guard 0x5a8cf18), 0x5a8cf30 (guard 0x5a8cf28), 0x5939360 (guard 0x5939358), 0x5939370 (guard 0x5939368), 0x5939380 (guard 0x5939378), 0x593aa70 (guard 0x593aa68), 0x57cf300 (guard 0x57cf2f8), 0x5939208 (guard 0x5939200), 0x5a8d070 (guard 0x5a8d068), 0x593a8a0 (guard 0x593a898), 0x5945a50 (guard 0x5945a48), 0x598c5f8 (guard 0x598c5f0), 0x5946df0 (guard 0x5946de8), 0x581b248 (guard 0x581b240), 0x5948d70 (guard 0x5948d68), 0x5948eb0 (guard 0x5948ea8), 0x5809440 (guard 0x5809438), 0x57db370 (guard 0x57db368), 0x5809430 (guard 0x5809428), 0x58343c8 (guard 0x58343c0), 0x598a610 (guard 0x598a608), 0x598a620 (guard 0x598a618), 0x598a338 (guard 0x598a330), 0x57db380 (guard 0x57db378), 0x598a5f0 (guard 0x598a5e8), 0x598cdb8 (guard 0x598cdb0), 0x598cf18 (guard 0x598cf10), 0x598cf30 (guard 0x598cf28), 0x593aaf0 (guard 0x593aae8), 0x593ab38 (guard 0x593ab30), 0x593ab48 (guard 0x593ab40), 0x593ab58 (guard 0x593ab50), 0x58216f8 (guard 0x58216f0), 0x5945a68 (guard 0x5945a60), 0x593ac90 (guard 0x593ac88), 0x5938410 (guard 0x5938408), 0x5938420 (guard 0x5938418), 0x5938598 (guard 0x5938590), 0x59385a8 (guard 0x59385a0), 0x59394a8 (guard 0x59394a0), 0x598aa10 (guard 0x598aa08), 0x57db570 (guard 0x57db568), 0x59453e8 (guard 0x59453e0), 0x57cb0b8 (guard 0x57cb0b0), 0x5948ed8 (guard 0x5948ed0), 0x5948ee8 (guard 0x5948ee0), 0x5949040 (guard 0x5949038), 0x58188b0 (guard 0x58188a8), 0x58188d0 (guard 0x58188c8), 0x5947500 (guard 0x59474f8), 0x58222c0 (guard 0x58222b8), 0x59455c8 (guard 0x59455c0), 0x5949050 (guard 0x5949048), 0x59386f0 (guard 0x59386e8), 0x57c9c58 (guard 0x57c9c50), 0x5949570 (guard 0x5949568), 0x5949580 (guard 0x5949578), 0x5949590 (guard 0x5949588), 0x59495a0 (guard 0x5949598), 0x59495b0 (guard 0x59495a8), 0x5949600 (guard 0x59495f8), 0x5949090 (guard 0x5949088), 0x59490a0 (guard 0x5949098), 0x59391f8 (guard 0x59391f0), 0x59491e8 (guard 0x59491e0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &configDataName() /* derived name */
{
    static Name D_598cd88("ConfigData", false);
    return D_598cd88;
}

inline const Name &renderSettingsName() /* derived name */
{
    static Name D_5948708("RenderSettings", false);
    return D_5948708;
}

inline const Name &objectArrayBaseName() /* derived name */
{
    static Name D_5945a00("ObjectArrayBase", false);
    return D_5945a00;
}

inline const Name &objectArrayName() /* derived name */
{
    static Name D_57fd1b0("ObjectArray", false);
    return D_57fd1b0;
}

inline const Name &referenceArrayName() /* derived name */
{
    static Name D_5945a10("ReferenceArray", false);
    return D_5945a10;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &taskManagerName() /* derived name */
{
    static Name D_5946dd8("TaskManager", false);
    return D_5946dd8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &boundingBoxCalculatorName() /* derived name */
{
    static Name D_581b900("BoundingBoxCalculator", false);
    return D_581b900;
}

inline const Name &instanceCtxName() /* derived name */
{
    static Name D_5819a18("InstanceCtx", false);
    return D_5819a18;
}

inline const Name &animationDataBindName() /* derived name */
{
    static Name D_58b6598("AnimationDataBind", false);
    return D_58b6598;
}

inline const Name &geometryBufferName() /* derived name */
{
    static Name D_593a578("GeometryBuffer", false);
    return D_593a578;
}

inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

inline const Name &projectorName() /* derived name */
{
    static Name D_5938360("Projector", false);
    return D_5938360;
}

inline const Name &cascadeSettingsName() /* derived name */
{
    static Name D_5938320("CascadeSettings", false);
    return D_5938320;
}

inline const Name &cameraName() /* derived name */
{
    static Name D_580e608("Camera", false);
    return D_580e608;
}

inline const Name &forceEmitterName() /* derived name */
{
    static Name D_598aa00("ForceEmitter", false);
    return D_598aa00;
}

inline const Name &cameraControllerName() /* derived name */
{
    static Name D_59383a0("CameraController", false);
    return D_59383a0;
}

inline const Name &materialName() /* derived name */
{
    static Name D_593ab00("Material", false);
    return D_593ab00;
}

inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

inline const Name &renderBatchName() /* derived name */
{
    static Name D_5948190("RenderBatch", false);
    return D_5948190;
}

inline const Name &shadingGroupName() /* derived name */
{
    static Name D_5a8d7f8("ShadingGroup", false);
    return D_5a8d7f8;
}

inline const Name &renderShapeName() /* derived name */
{
    static Name D_593a568("RenderShape", false);
    return D_593a568;
}

inline const Name &renderResourceName() /* derived name */
{
    static Name D_593a1c8("RenderResource", false);
    return D_593a1c8;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &renderViewportName() /* derived name */
{
    static Name D_59488f8("RenderViewport", false);
    return D_59488f8;
}

inline const Name &textureArrayName() /* derived name */
{
    static Name D_5a8dbb0("TextureArray", false);
    return D_5a8dbb0;
}

inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &instanceBufferName() /* derived name */
{
    static Name D_593a1b8("InstanceBuffer", false);
    return D_593a1b8;
}

inline const Name &instanceBuffer2Name() /* derived name */
{
    static Name D_593a300("InstanceBuffer2", false);
    return D_593a300;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &shadowGeometryName() /* derived name */
{
    static Name D_5a8da60("ShadowGeometry", false);
    return D_5a8da60;
}

inline const Name &actionHandlerName() /* derived name */
{
    static Name D_5939528("ActionHandler", false);
    return D_5939528;
}

inline const Name &eventHandlerExtName() /* derived name */
{
    static Name D_5939570("EventHandlerExt", false);
    return D_5939570;
}

inline const Name &decalName() /* derived name */
{
    static Name D_58193c0("Decal", false);
    return D_58193c0;
}

inline const Name &decalGroupName() /* derived name */
{
    static Name D_5819508("DecalGroup", false);
    return D_5819508;
}

inline const Name &instanceName() /* derived name */
{
    static Name D_5a8cf10("Instance", false);
    return D_5a8cf10;
}

inline const Name &instanceGroupName() /* derived name */
{
    static Name D_5a8cf20("InstanceGroup", false);
    return D_5a8cf20;
}

inline const Name &instancePatchExtName() /* derived name */
{
    static Name D_5a8cf30("InstancePatchExt", false);
    return D_5a8cf30;
}

inline const Name &skinningSettingsName() /* derived name */
{
    static Name D_5939360("SkinningSettings", false);
    return D_5939360;
}

inline const Name &lightingSettingsName() /* derived name */
{
    static Name D_5939370("LightingSettings", false);
    return D_5939370;
}

inline const Name &commonShaderSettingsName() /* derived name */
{
    static Name D_5939380("CommonShaderSettings", false);
    return D_5939380;
}

inline const Name &lightProbeName() /* derived name */
{
    static Name D_593aa70("LightProbe", false);
    return D_593aa70;
}

inline const Name &lightName() /* derived name */
{
    static Name D_57cf300("Light", false);
    return D_57cf300;
}

inline const Name &indirectVolumeName() /* derived name */
{
    static Name D_5939208("IndirectVolume", false);
    return D_5939208;
}

inline const Name &lightVolumeExtName() /* derived name */
{
    static Name D_5a8d070("LightVolumeExt", false);
    return D_5a8d070;
}

inline const Name &boundingVolumeName() /* derived name */
{
    static Name D_593a8a0("BoundingVolume", false);
    return D_593a8a0;
}

inline const Name &occluderVolumeName() /* derived name */
{
    static Name D_5945a50("OccluderVolume", false);
    return D_5945a50;
}

inline const Name &fogVolumeName() /* derived name */
{
    static Name D_598c5f8("FogVolume", false);
    return D_598c5f8;
}

inline const Name &portalName() /* derived name */
{
    static Name D_5946df0("Portal", false);
    return D_5946df0;
}

inline const Name &effectRendererName() /* derived name */
{
    static Name D_581b248("EffectRenderer", false);
    return D_581b248;
}

inline const Name &sHBlendName() /* derived name */
{
    static Name D_5948d70("SHBlend", false);
    return D_5948d70;
}

inline const Name &sHGridName() /* derived name */
{
    static Name D_5948eb0("SHGrid", false);
    return D_5948eb0;
}

inline const Name &swingCommonParamName() /* derived name */
{
    static Name D_5809440("SwingCommonParam", false);
    return D_5809440;
}

inline const Name &swingTypeName() /* derived name */
{
    static Name D_57db370("SwingType", false);
    return D_57db370;
}

inline const Name &swingExtName() /* derived name */
{
    static Name D_5809430("SwingExt", false);
    return D_5809430;
}

inline const Name &windRecvExtName() /* derived name */
{
    static Name D_58343c8("WindRecvExt", false);
    return D_58343c8;
}

inline const Name &grassTypeName() /* derived name */
{
    static Name D_598a610("GrassType", false);
    return D_598a610;
}

inline const Name &swingBufferName() /* derived name */
{
    static Name D_598a620("SwingBuffer", false);
    return D_598a620;
}

inline const Name &swingParamName() /* derived name */
{
    static Name D_598a338("SwingParam", false);
    return D_598a338;
}

inline const Name &furTypeName() /* derived name */
{
    static Name D_57db380("FurType", false);
    return D_57db380;
}

inline const Name &furEffectBufferName() /* derived name */
{
    static Name D_598a5f0("FurEffectBuffer", false);
    return D_598a5f0;
}

inline const Name &cloudEffectName() /* derived name */
{
    static Name D_598cdb8("CloudEffect", false);
    return D_598cdb8;
}

inline const Name &screenEffectName() /* derived name */
{
    static Name D_598cf18("ScreenEffect", false);
    return D_598cf18;
}

inline const Name &underwaterPostEffectName() /* derived name */
{
    static Name D_598cf30("UnderwaterPostEffect", false);
    return D_598cf30;
}

inline const Name &materialTextureName() /* derived name */
{
    static Name D_593aaf0("MaterialTexture", false);
    return D_593aaf0;
}

inline const Name &materialDescName() /* derived name */
{
    static Name D_593ab38("MaterialDesc", false);
    return D_593ab38;
}

inline const Name &materialCompositeLayerName() /* derived name */
{
    static Name D_593ab48("MaterialCompositeLayer", false);
    return D_593ab48;
}

inline const Name &materialCompositeName() /* derived name */
{
    static Name D_593ab58("MaterialComposite", false);
    return D_593ab58;
}

inline const Name &extraMaterialDataName() /* derived name */
{
    static Name D_58216f8("ExtraMaterialData", false);
    return D_58216f8;
}

inline const Name &particleMaterialDefinitionName() /* derived name */
{
    static Name D_5945a68("ParticleMaterialDefinition", false);
    return D_5945a68;
}

inline const Name &materialDefinitionLayerName() /* derived name */
{
    static Name D_593ac90("MaterialDefinitionLayer", false);
    return D_593ac90;
}

inline const Name &customShaderParamName() /* derived name */
{
    static Name D_5938410("CustomShaderParam", false);
    return D_5938410;
}

inline const Name &customShaderTextureName() /* derived name */
{
    static Name D_5938420("CustomShaderTexture", false);
    return D_5938420;
}

inline const Name &customShaderName() /* derived name */
{
    static Name D_5938598("CustomShader", false);
    return D_5938598;
}

inline const Name &customShaderLibraryName() /* derived name */
{
    static Name D_59385a8("CustomShaderLibrary", false);
    return D_59385a8;
}

inline const Name &environmentName() /* derived name */
{
    static Name D_59394a8("Environment", false);
    return D_59394a8;
}

inline const Name &worldName() /* derived name */
{
    static Name D_598aa10("World", false);
    return D_598aa10;
}

inline const Name &meshName() /* derived name */
{
    static Name D_57db570("Mesh", false);
    return D_57db570;
}

inline const Name &modelName() /* derived name */
{
    static Name D_59453e8("Model", false);
    return D_59453e8;
}

inline const Name &boneName() /* derived name */
{
    static Name D_57cb0b8("Bone", false);
    return D_57cb0b8;
}

inline const Name &skeletonDataBindName() /* derived name */
{
    static Name D_5948ed8("SkeletonDataBind", false);
    return D_5948ed8;
}

inline const Name &skeletonName() /* derived name */
{
    static Name D_5948ee8("Skeleton", false);
    return D_5948ee8;
}

inline const Name &skinClusterName() /* derived name */
{
    static Name D_5949040("SkinCluster", false);
    return D_5949040;
}

inline const Name &rdNodeName() /* derived name */
{
    static Name D_58188b0("RdNode", false);
    return D_58188b0;
}

inline const Name &constraintName() /* derived name */
{
    static Name D_58188d0("Constraint", false);
    return D_58188d0;
}

inline const Name &ragdollName() /* derived name */
{
    static Name D_5947500("Ragdoll", false);
    return D_5947500;
}

inline const Name &facialWeightMapName() /* derived name */
{
    static Name D_58222c0("FacialWeightMap", false);
    return D_58222c0;
}

inline const Name &vertexClusterParamName() /* derived name */
{
    static Name D_59455c8("VertexClusterParam", false);
    return D_59455c8;
}

inline const Name &skinMeshName() /* derived name */
{
    static Name D_5949050("SkinMesh", false);
    return D_5949050;
}

inline const Name &debugMeshDispName() /* derived name */
{
    static Name D_59386f0("DebugMeshDisp", false);
    return D_59386f0;
}

inline const Name &debugMeshName() /* derived name */
{
    static Name D_57c9c58("DebugMesh", false);
    return D_57c9c58;
}

inline const Name &sphereOccluderParamElemName() /* derived name */
{
    static Name D_5949570("SphereOccluderParamElem", false);
    return D_5949570;
}

inline const Name &sphereOccluderParamName() /* derived name */
{
    static Name D_5949580("SphereOccluderParam", false);
    return D_5949580;
}

inline const Name &sphereOccluderBoneParamElemName() /* derived name */
{
    static Name D_5949590("SphereOccluderBoneParamElem", false);
    return D_5949590;
}

inline const Name &sphereOccluderBoneParamName() /* derived name */
{
    static Name D_59495a0("SphereOccluderBoneParam", false);
    return D_59495a0;
}

inline const Name &sphereOccluderParamSetName() /* derived name */
{
    static Name D_59495b0("SphereOccluderParamSet", false);
    return D_59495b0;
}

inline const Name &sphereOccluderExtName() /* derived name */
{
    static Name D_5949600("SphereOccluderExt", false);
    return D_5949600;
}

inline const Name &soundBufferName() /* derived name */
{
    static Name D_5949090("SoundBuffer", false);
    return D_5949090;
}

inline const Name &soundName() /* derived name */
{
    static Name D_59490a0("Sound", false);
    return D_59490a0;
}

inline const Name &soundContextName() /* derived name */
{
    static Name D_59391f8("SoundContext", false);
    return D_59391f8;
}

inline const Name &soundParamName() /* derived name */
{
    static Name D_59491e8("SoundParam", false);
    return D_59491e8;
}

/* derived names: the named values of "sound", "sound_mode", "physics", "language", "monitor", "fullscreen", "flags", "flags", "taskFlags", "flags", "flags", "projType", "mode", "type", "format", "flags", "type", "data_flag", "dataFormat", "debugFlags", "flags", "action", "processTiming", "flags", "decalMask", "deferredShader", "flags", "flags", "flags", "flags", "flags", "flag", "flag", "flags", "simFlags", "status", "simFlags", "type", "layerFlags", "pass", "flags", "flags", "rdNodeFlags", "skinFlags", "category", "cmd", "flags": guarded static tables (0x598cb28, guard 0x598cb20, vtable 0x16c72e0; 0x598cb58, guard 0x598cb50, vtable 0x16c72e0; 0x598cb88, guard 0x598cb80, vtable 0x16c72e0; 0x598cbb8, guard 0x598cbb0, vtable 0x16c72e0; 0x598cbe8, guard 0x598cbe0, vtable 0x16c73f0; 0x598cc20, guard 0x598cc18, vtable 0x16c73a8; 0x598cc60, guard 0x598cc58, vtable 0x16c7020; 0x59485e0, guard 0x59485d8, vtable 0x16c7020; 0x5989ae0, guard 0x5989ad8, vtable 0x16c7020; 0x5989c20, guard 0x5989c18, vtable 0x16c7020; 0x5948b10, guard 0x5948b08, vtable 0x16c7020; 0x5947390, guard 0x5947388, vtable 0x16c72e0; 0x5938330, guard 0x5938328, vtable 0x16c72e0; 0x5938370, guard 0x5938368, vtable 0x16c72e0; 0x593a520, guard 0x593a518, vtable 0x16c74e0; 0x593a1d8, guard 0x593a1d0, vtable 0x16c7020; 0x5949618, guard 0x5949610, vtable 0x16c73f0; 0x5949650, guard 0x5949648, vtable 0x16c7020; 0x5949778, guard 0x5949770, vtable 0x16cac28; 0x5a8d810, guard 0x5a8d808, vtable 0x16c7020; 0x5a8d938, guard 0x5a8d930, vtable 0x16c7020; 0x59394d8, guard 0x59394d0, vtable 0x16cb078; 0x5939538, guard 0x5939530, vtable 0x16c73f0; 0x5938718, guard 0x5938710, vtable 0x16c7020; 0x5938840, guard 0x5938838, vtable 0x16c7020; 0x593a8c8, guard 0x593a8c0, vtable 0x16c72e0; 0x593a948, guard 0x593a940, vtable 0x16c7020; 0x5a8cdd0, guard 0x5a8cdc8, vtable 0x16c7020; 0x5a8cf48, guard 0x5a8cf40, vtable 0x16c7020; 0x598c4d0, guard 0x598c4c8, vtable 0x16c7020; 0x59389d0, guard 0x59389c8, vtable 0x16c7020; 0x5948c48, guard 0x5948c40, vtable 0x16c7020; 0x5948d88, guard 0x5948d80, vtable 0x16c7020; 0x598a640, guard 0x598a638, vtable 0x16c7020; 0x598a768, guard 0x598a760, vtable 0x16c7020; 0x598a5b0, guard 0x598a5a8, vtable 0x16c73a8; 0x598cdf0, guard 0x598cde8, vtable 0x16c7020; 0x593aaa8, guard 0x593aaa0, vtable 0x16c74e0; 0x593ab68, guard 0x593ab60, vtable 0x16c7020; 0x5938430, guard 0x5938428, vtable 0x16c73a8; 0x5938470, guard 0x5938468, vtable 0x16c7020; 0x5a8da78, guard 0x5a8da70, vtable 0x16c7020; 0x59473d8, guard 0x59473d0, vtable 0x16c7020; 0x5948f18, guard 0x5948f10, vtable 0x16c7020; 0x59385c8, guard 0x59385c0, vtable 0x16c7020; 0x59495c0, guard 0x59495b8, vtable 0x16c73a8; 0x59490c0, guard 0x59490b8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &soundNames0598cb28() /* derived name */
{
    static Object016c72e0 D_598cb28;
    return D_598cb28;
}

inline Object016c72e0 &sound_modeNames0598cb58() /* derived name */
{
    static Object016c72e0 D_598cb58;
    return D_598cb58;
}

inline Object016c72e0 &physicsNames0598cb88() /* derived name */
{
    static Object016c72e0 D_598cb88;
    return D_598cb88;
}

inline Object016c72e0 &languageNames0598cbb8() /* derived name */
{
    static Object016c72e0 D_598cbb8;
    return D_598cbb8;
}

inline Object016c73f0 &monitorNames0598cbe8() /* derived name */
{
    static Object016c73f0 D_598cbe8;
    return D_598cbe8;
}

inline Object016c73a8 &fullscreenNames0598cc20() /* derived name */
{
    static Object016c73a8 D_598cc20;
    return D_598cc20;
}

inline Object016c7020 &flagsNames0598cc60() /* derived name */
{
    static Object016c7020 D_598cc60;
    return D_598cc60;
}

inline Object016c7020 &flagsNames059485e0() /* derived name */
{
    static Object016c7020 D_59485e0;
    return D_59485e0;
}

inline Object016c7020 &taskFlagsNames05989ae0() /* derived name */
{
    static Object016c7020 D_5989ae0;
    return D_5989ae0;
}

inline Object016c7020 &flagsNames05989c20() /* derived name */
{
    static Object016c7020 D_5989c20;
    return D_5989c20;
}

inline Object016c7020 &flagsNames05948b10() /* derived name */
{
    static Object016c7020 D_5948b10;
    return D_5948b10;
}

inline Object016c72e0 &projTypeNames05947390() /* derived name */
{
    static Object016c72e0 D_5947390;
    return D_5947390;
}

inline Object016c72e0 &modeNames05938330() /* derived name */
{
    static Object016c72e0 D_5938330;
    return D_5938330;
}

inline Object016c72e0 &typeNames05938370() /* derived name */
{
    static Object016c72e0 D_5938370;
    return D_5938370;
}

inline Object016c74e0 &formatNames0593a520() /* derived name */
{
    static Object016c74e0 D_593a520;
    return D_593a520;
}

inline Object016c7020 &flagsNames0593a1d8() /* derived name */
{
    static Object016c7020 D_593a1d8;
    return D_593a1d8;
}

inline Object016c73f0 &typeNames05949618() /* derived name */
{
    static Object016c73f0 D_5949618;
    return D_5949618;
}

inline Object016c7020 &data_flagNames05949650() /* derived name */
{
    static Object016c7020 D_5949650;
    return D_5949650;
}

inline Object016cac28 &dataFormatNames05949778() /* derived name */
{
    static Object016cac28 D_5949778;
    return D_5949778;
}

inline Object016c7020 &debugFlagsNames05a8d810() /* derived name */
{
    static Object016c7020 D_5a8d810;
    return D_5a8d810;
}

inline Object016c7020 &flagsNames05a8d938() /* derived name */
{
    static Object016c7020 D_5a8d938;
    return D_5a8d938;
}

inline Object016cb078 &actionNames059394d8() /* derived name */
{
    static Object016cb078 D_59394d8;
    return D_59394d8;
}

inline Object016c73f0 &processTimingNames05939538() /* derived name */
{
    static Object016c73f0 D_5939538;
    return D_5939538;
}

inline Object016c7020 &flagsNames05938718() /* derived name */
{
    static Object016c7020 D_5938718;
    return D_5938718;
}

inline Object016c7020 &decalMaskNames05938840() /* derived name */
{
    static Object016c7020 D_5938840;
    return D_5938840;
}

inline Object016c72e0 &deferredShaderNames0593a8c8() /* derived name */
{
    static Object016c72e0 D_593a8c8;
    return D_593a8c8;
}

inline Object016c7020 &flagsNames0593a948() /* derived name */
{
    static Object016c7020 D_593a948;
    return D_593a948;
}

inline Object016c7020 &flagsNames05a8cdd0() /* derived name */
{
    static Object016c7020 D_5a8cdd0;
    return D_5a8cdd0;
}

inline Object016c7020 &flagsNames05a8cf48() /* derived name */
{
    static Object016c7020 D_5a8cf48;
    return D_5a8cf48;
}

inline Object016c7020 &flagsNames0598c4d0() /* derived name */
{
    static Object016c7020 D_598c4d0;
    return D_598c4d0;
}

inline Object016c7020 &flagsNames059389d0() /* derived name */
{
    static Object016c7020 D_59389d0;
    return D_59389d0;
}

inline Object016c7020 &flagNames05948c48() /* derived name */
{
    static Object016c7020 D_5948c48;
    return D_5948c48;
}

inline Object016c7020 &flagNames05948d88() /* derived name */
{
    static Object016c7020 D_5948d88;
    return D_5948d88;
}

inline Object016c7020 &flagsNames0598a640() /* derived name */
{
    static Object016c7020 D_598a640;
    return D_598a640;
}

inline Object016c7020 &simFlagsNames0598a768() /* derived name */
{
    static Object016c7020 D_598a768;
    return D_598a768;
}

inline Object016c73a8 &statusNames0598a5b0() /* derived name */
{
    static Object016c73a8 D_598a5b0;
    return D_598a5b0;
}

inline Object016c7020 &simFlagsNames0598cdf0() /* derived name */
{
    static Object016c7020 D_598cdf0;
    return D_598cdf0;
}

inline Object016c74e0 &typeNames0593aaa8() /* derived name */
{
    static Object016c74e0 D_593aaa8;
    return D_593aaa8;
}

inline Object016c7020 &layerFlagsNames0593ab68() /* derived name */
{
    static Object016c7020 D_593ab68;
    return D_593ab68;
}

inline Object016c73a8 &passNames05938430() /* derived name */
{
    static Object016c73a8 D_5938430;
    return D_5938430;
}

inline Object016c7020 &flagsNames05938470() /* derived name */
{
    static Object016c7020 D_5938470;
    return D_5938470;
}

inline Object016c7020 &flagsNames05a8da78() /* derived name */
{
    static Object016c7020 D_5a8da78;
    return D_5a8da78;
}

inline Object016c7020 &rdNodeFlagsNames059473d8() /* derived name */
{
    static Object016c7020 D_59473d8;
    return D_59473d8;
}

inline Object016c7020 &skinFlagsNames05948f18() /* derived name */
{
    static Object016c7020 D_5948f18;
    return D_5948f18;
}

inline Object016c7020 &categoryNames059385c8() /* derived name */
{
    static Object016c7020 D_59385c8;
    return D_59385c8;
}

inline Object016c73a8 &cmdNames059495c0() /* derived name */
{
    static Object016c73a8 D_59495c0;
    return D_59495c0;
}

inline Object016c7020 &flagsNames059490c0() /* derived name */
{
    static Object016c7020 D_59490c0;
    return D_59490c0;
}

/* derived names: the registration of the class "ConfigData" under "Object", the first of the names at 0x5949950 (0x98 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sound" at +0x24 (kind 0x0, flags 0x0, on the table soundNames); "sound_mode" at +0x28 (kind 0x0, flags 0x0, on the table sound_modeNames); "physics" at +0x2c (kind 0x0, flags 0x0, on the table physicsNames); "physicsIteration" at +0x30 (kind 0x0, flags 0x0); "language" at +0x34 (kind 0x0, flags 0x0, on the table languageNames); "width" at +0x38 (kind 0x1, flags 0x0); "height" at +0x3c (kind 0x1, flags 0x0); "targetWidth" at +0x40 (kind 0x1, flags 0x0); "targetHeight" at +0x44 (kind 0x1, flags 0x0); "frameXOfs" at +0x48 (kind 0x0, flags 0x0); "frameYOfs" at +0x4c (kind 0x0, flags 0x0); "frameXScl" at +0x50 (kind 0x0, flags 0x0); "frameYScl" at +0x54 (kind 0x0, flags 0x0); "screenShotSize" at +0x58 (kind 0x0, flags 0x0); "screenShotReduction" at +0x5c (kind 0x0, flags 0x0); "customSsFilename" at +0x60 (kind 0xa, flags 0x2); "monitor" at +0x64 (kind 0x0, flags 0x0, on the table monitorNames); "fullscreen" at +0x68 (kind 0x0, flags 0x0, on the table fullscreenNames); "flags" at +0x6c (kind 0x1, flags 0x0, on the table flagsNames); "cmdGameModule" at +0x88 (kind 0xa, flags 0x3); "gameModule" at +0x8c (kind 0xa, flags 0x0); "cmdHistory" at +0x70 (kind 0xa, flags 0x10001); then the registry's entry (0xe13b98) */
inline void registerConfigData()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cb18) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &soundTable = soundNames0598cb28();
        if (soundTable.size() == 0) {
            soundTable.add(Name("Null"), 0);
            soundTable.add(Name("Sndx"), 1);
        }
        Object016c72e0 &sound_modeTable = sound_modeNames0598cb58();
        if (sound_modeTable.size() == 0) {
            sound_modeTable.add(Name("Full"), 0);
            sound_modeTable.add(Name("NoBGM"), 1);
        }
        Object016c72e0 &physicsTable = physicsNames0598cb88();
        if (physicsTable.size() == 0) {
            physicsTable.add(Name("Null"), 0);
            physicsTable.add(Name("Havok"), 1);
        }
        Object016c72e0 &languageTable = languageNames0598cbb8();
        if (languageTable.size() == 0) {
            languageTable.add(Name("English"), 0);
            languageTable.add(Name("Japanese"), 1);
        }
        Object016c73f0 &monitorTable = monitorNames0598cbe8();
        if (monitorTable.size() == 0) {
            monitorTable.add(Name("Primary"), 0);
            monitorTable.add(Name("Secondary"), 1);
            monitorTable.add(Name("Tertiary"), 2);
        }
        Object016c73a8 &fullscreenTable = fullscreenNames0598cc20();
        if (fullscreenTable.size() == 0) {
            fullscreenTable.add(Name("Windowed"), 0);
            fullscreenTable.add(Name("Fullscreen"), 1);
            fullscreenTable.add(Name("PureFS"), 2);
            fullscreenTable.add(Name("MonitorTestMode"), 3);
        }
        Object016c7020 &flagsTable = flagsNames0598cc60();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("SkinningGPU"), 0, 0, 0);
            flagsTable.set(Name("DX11DebugRuntime"), 1, 0, 0);
            flagsTable.set(Name("NoEditor"), 2, 0, 0);
            flagsTable.set(Name("ShowDebugWithoutEditor"), 3, 0, 0);
            flagsTable.set(Name("ExhibitionMode"), 4, 0, 0);
        }
        field.setNamed(0x0, 0x0, &soundTable, Name("sound", false), 0x24);
        fields.push(field);
        field.setNamed(0x0, 0x0, &sound_modeTable, Name("sound_mode", false), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &physicsTable, Name("physics", false), 0x2c);
        fields.push(field);
        field.set(0x0, 0x0, Name("physicsIteration", false), noTypeName(), 0x30);
        fields.push(field);
        field.setNamed(0x0, 0x0, &languageTable, Name("language", false), 0x34);
        fields.push(field);
        field.set(0x1, 0x0, Name("width", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x1, 0x0, Name("height", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x1, 0x0, Name("targetWidth", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x0, Name("targetHeight", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x0, Name("frameXOfs", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("frameYOfs", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x0, Name("frameXScl", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("frameYScl", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x0, Name("screenShotSize", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("screenShotReduction", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0xa, 0x2, Name("customSsFilename", false), noTypeName(), 0x60);
        fields.push(field);
        field.setNamed(0x0, 0x0, &monitorTable, Name("monitor", false), 0x64);
        fields.push(field);
        field.setNamed(0x0, 0x0, &fullscreenTable, Name("fullscreen", false), 0x68);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x6c);
        fields.push(field);
        field.set(0xa, 0x3, Name("cmdGameModule", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0xa, 0x0, Name("gameModule", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0xa, 0x10001, Name("cmdHistory", false), noTypeName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_598cb18 = FUN_00cbb0e0(D_5945a38, configDataName(), D_5949950[0].index, 0x98, &fields,
                                 0x1, FUN_00e53790, FUN_00e538e0, &D_57ac998, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RenderSettings" under "Object", the first of the names at 0x5949950 (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); "normalMaxAniso" at +0x28 (kind 0x1, flags 0x0); "materialMaxAniso" at +0x2c (kind 0x1, flags 0x0); "normalLoadBias" at +0x30 (kind 0x4, flags 0x0); "normalMaxLod" at +0x34 (kind 0x4, flags 0x0); "materialLoadBias" at +0x38 (kind 0x4, flags 0x0); "materialMaxLod" at +0x3c (kind 0x4, flags 0x0); "shadowMapSize" at +0x44 (kind 0x1, flags 0x0); "particleAutoDecay" at +0x40 (kind 0x4, flags 0x2); then the registry's entry (0xe14de5) */
inline void registerRenderSettings()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59485d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames059485e0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("AnisoNormal"), 0, 0, 0);
            flagsTable.set(Name("AnisoMaterial"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("normalMaxAniso", false), noTypeName(), 0x28, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("materialMaxAniso", false), noTypeName(), 0x2c, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("normalLoadBias", false), noTypeName(), 0x30, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("normalMaxLod", false), noTypeName(), 0x34, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("materialLoadBias", false), noTypeName(), 0x38, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("materialMaxLod", false), noTypeName(), 0x3c, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("shadowMapSize", false), noTypeName(), 0x44, 1);
        fields.push(field);
        field.set(0x4, 0x2, Name("particleAutoDecay", false), noTypeName(), 0x40, 1);
        fields.push(field);
        fields.lock.unlock();
        D_59485d0 = FUN_00cbb0e0(D_5945a38, renderSettingsName(), D_5949950[0].index, 0x48, &fields,
                                 0x1, FUN_00d24840, FUN_00d24a10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ObjectArrayBase" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe1514f) */
inline void registerObjectArrayBase()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59459e0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_59459e0 = FUN_00cbb0e0(D_5945a38, objectArrayBaseName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00cb7500, FUN_00cb7510, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ObjectArray" under "ObjectArrayBase" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "objects" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe15568) */
inline void registerObjectArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59459e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("objects", false), D_5949950[0], 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59459e8 = FUN_00cbb0e0(D_5945a38, objectArrayName(), objectArrayBaseName().index, 0x40,
                                 &fields, 0x100, FUN_00cb7520, FUN_00cb76a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ReferenceArray" under "ObjectArrayBase" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "objects" at +0x28 (kind 0xc, flags 0x10014); then the registry's entry (0xe159f8) */
inline void registerReferenceArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59459f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10014, Name("objects", false), D_5949950[0], 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59459f0 = FUN_00cbb0e0(D_5945a38, referenceArrayName(), objectArrayBaseName().index, 0x40,
                                 &fields, 0x100, FUN_00cb76b0, FUN_00cb7830, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Task" under "Object", the first of the names at 0x5949950 (0x98 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "taskFlags" at +0x84 (kind 0x1, flags 0x0, on the table taskFlagsNames); "dependencies" at +0x28 (kind 0xc, flags 0x10004); then the registry's entry (0xe16335) */
inline void registerTask()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5989ad0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &taskFlagsTable = taskFlagsNames05989ae0();
        if (taskFlagsTable.size() == 0) {
            taskFlagsTable.set(Name("Suspend"), 0, 0, 0);
            taskFlagsTable.set(Name("NoSync"), 1, 0, 0);
            taskFlagsTable.set(Name("DelayedSync"), 2, 0, 0);
            taskFlagsTable.set(Name("UseScript"), 3, 1, 0);
            taskFlagsTable.set(Name("CoreTask"), 4, 1, 0);
        }
        field.setNamed(0x1, 0x0, &taskFlagsTable, Name("taskFlags", false), 0x84);
        fields.push(field);
        field.set(0xc, 0x10004, Name("dependencies", false), taskName(), 0x28, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5989ad0 = FUN_00cbb0e0(D_5945a38, taskName(), D_5949950[0].index, 0x98, &fields, 0x40,
                                 FUN_00d68450, FUN_00d68460, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "TaskManager" under "Object", the first of the names at 0x5949950 (0x1c0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "tasks" at +0x28 (kind 0xc, flags 0x10000); "flags" at +0x100 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe16c06) */
inline void registerTaskManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5989c00) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05989c20();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("SingleThreaded"), 0, 0, 0);
            flagsTable.set(Name("SuspendScriptTasks"), 1, 1, 0);
            flagsTable.set(Name("OnlyCoreTasks"), 2, 1, 0);
            flagsTable.set(Name("ScriptBehindPhysics"), 3, 0, 0);
        }
        field.set(0xc, 0x10000, Name("tasks", false), taskName(), 0x28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_5989c00 = FUN_00cbb0e0(D_5945a38, taskManagerName(), D_5949950[0].index, 0x1c0, &fields,
                                 0x1, FUN_00d69050, FUN_00d69060, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EntityExt" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "parentEntity" at +0x28 (kind 0xc, flags 0x20005); then the registry's entry (0xe1710f) */
inline void registerEntityExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59391e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x20005, Name("parentEntity", false), entityName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59391e0 = FUN_00cbb0e0(D_5945a38, entityExtName(), D_5949950[0].index, 0x38, &fields,
                                 0x2000, FUN_00c5a000, FUN_00c5a150, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BoundingBoxCalculator" under "Object", the first of the names at 0x5949950 (0x28 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe1747f) */
inline void registerBoundingBoxCalculator()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5939088) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5939088 = FUN_00cbb0e0(D_5945a38, boundingBoxCalculatorName(), D_5949950[0].index, 0x28,
                                 &fields, 0x80, FUN_00c54fd0, FUN_00c54fe0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "InstanceCtx" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); "baseName" at +0x28 (kind 0xa, flags 0x4); "position" at +0x30 (kind 0x7, flags 0x0); "rotation" at +0x40 (kind 0x7, flags 0x20); "scale" at +0x50 (kind 0x7, flags 0x0); "clone" at +0x60 (kind 0xc, flags 0x3); "source" at +0x68 (kind 0xc, flags 0x13); then the registry's entry (0xe18391) */
inline void registerInstanceCtx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948af8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05948b10();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("DoNotClone"), 0, 0, 0);
            flagsTable.set(Name("AssetMatching"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        field.set(0xa, 0x4, Name("baseName", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x0, Name("position", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("scale", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x3, Name("clone", false), entityName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x13, Name("source", false), entityName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_5948af8 = FUN_00cbb0e0(D_5945a38, instanceCtxName(), D_5949950[0].index, 0x70, &fields,
                                 0x100, FUN_00d45e30, FUN_00d45fb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SceneRoot" under "Entity" (0x280 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "childSelection" at +0x220 (kind 0x0, flags 0x0); "animDataBinds" at +0x240 (kind 0xc, flags 0x10000); "geometryBuffer" at +0x258 (kind 0xc, flags 0x51); "baseName" at +0x260 (kind 0xa, flags 0x1); "instanceCtx" at +0x268 (kind 0xc, flags 0x10000); then the registry's entry (0xe18f38) */
inline void registerSceneRoot()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948b00) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("childSelection", false), noTypeName(), 0x220);
        fields.push(field);
        field.set(0xc, 0x10000, Name("animDataBinds", false), animationDataBindName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x51, Name("geometryBuffer", false), geometryBufferName(), 0x258);
        fields.push(field);
        field.set(0xa, 0x1, Name("baseName", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0xc, 0x10000, Name("instanceCtx", false), instanceCtxName(), 0x268);
        fields.push(field);
        fields.lock.unlock();
        D_5948b00 = FUN_00cbb0e0(D_5945a38, sceneRootName(), entityName().index, 0x280, &fields,
                                 0x800, FUN_00d45fc0, FUN_00d461a0, &D_17ac840, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Projector" under "Entity" (0x430 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "projType" at +0x3f8 (kind 0x0, flags 0x0, on the table projTypeNames); "fov" at +0x400 (kind 0x4, flags 0x0); "zoom" at +0x410 (kind 0x4, flags 0x0); "aspect" at +0x414 (kind 0x4, flags 0x0); "minz" at +0x418 (kind 0x4, flags 0x0); "maxz" at +0x41c (kind 0x4, flags 0x0); "screenOffset" at +0x3f0 (kind 0x5, flags 0x0); "lodBias" at +0x424 (kind 0x4, flags 0x2); then the registry's entry (0xe1a02c) */
inline void registerProjector()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5947380) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &projTypeTable = projTypeNames05947390();
        if (projTypeTable.size() == 0) {
            projTypeTable.add(Name("Perspective"), 0);
            projTypeTable.add(Name("Ortho"), 1);
        }
        field.setNamed(0x0, 0x0, &projTypeTable, Name("projType", false), 0x3f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("fov", false), noTypeName(), 0x400);
        fields.push(field);
        field.set(0x4, 0x0, Name("zoom", false), noTypeName(), 0x410);
        fields.push(field);
        field.set(0x4, 0x0, Name("aspect", false), noTypeName(), 0x414);
        fields.push(field);
        field.set(0x4, 0x0, Name("minz", false), noTypeName(), 0x418);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxz", false), noTypeName(), 0x41c);
        fields.push(field);
        field.set(0x5, 0x0, Name("screenOffset", false), noTypeName(), 0x3f0);
        fields.push(field);
        field.set(0x4, 0x2, Name("lodBias", false), noTypeName(), 0x424);
        fields.push(field);
        fields.lock.unlock();
        D_5947380 = FUN_00cbb0e0(D_5945a38, projectorName(), entityName().index, 0x430, &fields,
                                 0x100, FUN_00d0b590, FUN_00d0b7e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Camera" under "Projector" (0x510 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "DOFParams" at +0x460 (kind 0x7, flags 0x0); "wipeParams" at +0x4c0 (kind 0x7, flags 0x0); "blackoutParams" at +0x4d0 (kind 0x7, flags 0x0); "waterBlackoutParams" at +0x4e0 (kind 0x7, flags 0x0); "cascades" at +0x500 (kind 0xc, flags 0x0); "mode" at +0x4f4 (kind 0x0, flags 0x2, on the table modeNames); "distance" at +0x4f0 (kind 0x4, flags 0x2); then the registry's entry (0xe1afca) */
inline void registerCamera()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938308) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("DOFParams", false), noTypeName(), 0x460);
        fields.push(field);
        field.set(0x7, 0x0, Name("wipeParams", false), noTypeName(), 0x4c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("blackoutParams", false), noTypeName(), 0x4d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("waterBlackoutParams", false), noTypeName(), 0x4e0);
        fields.push(field);
        field.set(0xc, 0x0, Name("cascades", false), cascadeSettingsName(), 0x500);
        fields.push(field);
        Object016c72e0 &modeTable = modeNames05938330();
        if (modeTable.size() == 0) {
            modeTable.add(Name("FPS"), 0);
            modeTable.add(Name("Maya"), 1);
        }
        field.setNamed(0x0, 0x2, &modeTable, Name("mode", false), 0x4f4);
        fields.push(field);
        field.set(0x4, 0x2, Name("distance", false), noTypeName(), 0x4f0);
        fields.push(field);
        fields.lock.unlock();
        D_5938308 = FUN_00cbb0e0(D_5945a38, cameraName(), projectorName().index, 0x510, &fields,
                                 0x20, FUN_00c1de30, FUN_00c1df80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ForceEmitter" under "EntityExt" (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "force" at +0x40 (kind 0x7, flags 0x0); "position" at +0x50 (kind 0x7, flags 0x0); "range" at +0x60 (kind 0x4, flags 0x0); "falloutRange" at +0x64 (kind 0x4, flags 0x0); then the registry's entry (0xe1b9a3) */
inline void registerForceEmitter()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cc40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("force", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("position", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("range", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("falloutRange", false), noTypeName(), 0x64);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cc40 = FUN_00cbb0e0(D_5945a38, forceEmitterName(), entityExtName().index, 0x70,
                                 &fields, 0x8, FUN_00e63af0, FUN_00e63c80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CameraController" under "EntityExt" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x34 (kind 0x0, flags 0x0, on the table typeNames); "lookAtOffset" at +0x40 (kind 0x7, flags 0x0); "baseOffset" at +0x50 (kind 0x7, flags 0x0); then the registry's entry (0xe1c30a) */
inline void registerCameraController()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938310) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &typeTable = typeNames05938370();
        if (typeTable.size() == 0) {
            typeTable.add(Name("FreeCamera"), 0);
            typeTable.add(Name("FollowCamera"), 1);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x34);
        fields.push(field);
        field.set(0x7, 0x0, Name("lookAtOffset", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("baseOffset", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5938310 = FUN_00cbb0e0(D_5945a38, cameraControllerName(), entityExtName().index, 0x60,
                                 &fields, 0x20, FUN_00c1df90, FUN_00c1e110, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RenderBatch" under "Object", the first of the names at 0x5949950 (0xe0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "material" at +0x50 (kind 0xc, flags 0x10); "materialDefinition" at +0x28 (kind 0xc, flags 0x14); "materialLocalDef" at +0x30 (kind 0xc, flags 0x10); "materialOverride" at +0x38 (kind 0xc, flags 0x3); "primType" at +0x58 (kind 0x0, flags 0x41); "start" at +0x5c (kind 0x1, flags 0x41); "numTris" at +0x60 (kind 0x1, flags 0x41); then the registry's entry (0xe1d157) */
inline void registerRenderBatch()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948178) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10, Name("material", false), materialName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x14, Name("materialDefinition", false), materialDefinitionName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10, Name("materialLocalDef", false), materialDefinitionName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x3, Name("materialOverride", false), materialDefinitionName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x41, Name("primType", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x1, 0x41, Name("start", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x1, 0x41, Name("numTris", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_5948178 = FUN_00cbb0e0(D_5945a38, renderBatchName(), D_5949950[0].index, 0xe0, &fields,
                                 0x100, FUN_00d1f600, FUN_00d1f7c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ShadingGroup" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "start" at +0x24 (kind 0x1, flags 0x1); "numPrims" at +0x28 (kind 0x1, flags 0x1); "primType" at +0x2c (kind 0x0, flags 0x1); "material" at +0x30 (kind 0xc, flags 0x5); "materialDefinition" at +0x38 (kind 0xc, flags 0x5); then the registry's entry (0xe1dc73) */
inline void registerShadingGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d7e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x1, Name("start", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x1, Name("numPrims", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x0, 0x1, Name("primType", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x5, Name("material", false), materialName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x5, Name("materialDefinition", false), materialDefinitionName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d7e0 = FUN_00cbb0e0(D_5945a38, shadingGroupName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00e94b50, FUN_00e94ca0, 0, 10);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RenderShape" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "baseVertexIndex" at +0x24 (kind 0x1, flags 0x1); "baseElemIndex" at +0x28 (kind 0x1, flags 0x1); "numVerts" at +0x2c (kind 0x1, flags 0x1); "numElems" at +0x30 (kind 0x1, flags 0x1); "shadingGroups" at +0x38 (kind 0xc, flags 0x10001); then the registry's entry (0xe1e777) */
inline void registerRenderShape()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d7e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x1, Name("baseVertexIndex", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x1, Name("baseElemIndex", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x1, Name("numVerts", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x1, Name("numElems", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x10001, Name("shadingGroups", false), shadingGroupName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d7e8 = FUN_00cbb0e0(D_5945a38, renderShapeName(), D_5949950[0].index, 0x50, &fields,
                                 0x100, FUN_00e94e70, FUN_00e94ff0, 0, 10);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RenderResource" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe1eadf) */
inline void registerRenderResource()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948890) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5948890 = FUN_00cbb0e0(D_5945a38, renderResourceName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00d303c0, FUN_00d30540, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RenderViewport" under "RenderResource" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "xoff" at +0x44 (kind 0x0, flags 0x0); "yoff" at +0x48 (kind 0x0, flags 0x0); "width" at +0x4c (kind 0x1, flags 0x1); "height" at +0x50 (kind 0x1, flags 0x1); "texture" at +0x88 (kind 0xc, flags 0x0); "backTexture" at +0x80 (kind 0xc, flags 0x0); then the registry's entry (0xe1f767) */
inline void registerRenderViewport()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59488e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("xoff", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x0, Name("yoff", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x1, 0x1, Name("width", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x1, 0x1, Name("height", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("texture", false), textureName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x0, Name("backTexture", false), textureName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_59488e8 = FUN_00cbb0e0(D_5945a38, renderViewportName(), renderResourceName().index, 0x90,
                                 &fields, 0x100, FUN_00d42af0, FUN_00d42ca0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Texture" under "RenderResource" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "size" at +0x5c (kind 0x1, flags 0x3); then the registry's entry (0xe1fcac) */
inline void registerTexture()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5989e80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x3, Name("size", false), noTypeName(), 0x5c);
        fields.push(field);
        fields.lock.unlock();
        D_5989e80 = FUN_00cbb0e0(D_5945a38, textureName(), renderResourceName().index, 0x90,
                                 &fields, 0x100, FUN_00d6de50, FUN_00d6e020, &D_57ac870, 10);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "TextureArray" under "Texture" (0xa8 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "textures" at +0x90 (kind 0xc, flags 0x10000); then the registry's entry (0xe20208) */
inline void registerTextureArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8dba0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("textures", false), textureName(), 0x90, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5a8dba0 = FUN_00cbb0e0(D_5945a38, textureArrayName(), textureName().index, 0xa8, &fields,
                                 0x100, FUN_00e97eb0, FUN_00e980c0, &D_57ac9b0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GeometryBuffer" under "RenderResource" (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "format" at +0x40 (kind 0x0, flags 0x51, on the table formatNames); "verts" at +0x48 (kind 0xc, flags 0x51); "elems" at +0x50 (kind 0xc, flags 0x51); "auxBuf" at +0x58 (kind 0xc, flags 0x10); "extBufs" at +0x60 (kind 0xc, flags 0x10010); "shapes" at +0x80 (kind 0xc, flags 0x10051); then the registry's entry (0xe211bd) */
inline void registerGeometryBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a510) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &formatTable = formatNames0593a520();
        if (formatTable.size() == 0) {
            formatTable.add(Name("Simple"), 0);
            formatTable.add(Name("Mesh"), 1);
            formatTable.add(Name("Particle"), 2);
            formatTable.add(Name("Cloth"), 3);
        }
        field.setNamed(0x0, 0x51, &formatTable, Name("format", false), 0x40);
        fields.push(field);
        field.set(0xc, 0x51, Name("verts", false), streamBufferName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x51, Name("elems", false), streamBufferName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x10, Name("auxBuf", false), streamBufferName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10010, Name("extBufs", false), streamBufferName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x10051, Name("shapes", false), renderShapeName(), 0x80);
        fields.push(field);
        fields.lock.unlock();
        D_593a510 = FUN_00cbb0e0(D_5945a38, geometryBufferName(), renderResourceName().index, 0xa0,
                                 &fields, 0x100, FUN_00c68d00, FUN_00c68f20, &D_17ac788, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "InstanceBuffer" under "RenderResource" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe21595) */
inline void registerInstanceBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a180) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_593a180 = FUN_00cbb0e0(D_5945a38, instanceBufferName(), renderResourceName().index, 0x40,
                                 &fields, 0x100, FUN_00c68720, FUN_00c688b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "InstanceBuffer2" under "RenderResource" (0xb0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x40 (kind 0x1, flags 0x0, on the table flagsNames); "localMin" at +0x50 (kind 0x7, flags 0x1); "localMax" at +0x60 (kind 0x7, flags 0x1); then the registry's entry (0xe21fbf) */
inline void registerInstanceBuffer2()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a188) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0593a1d8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("UseEnvironmentForces"), 0, 0, 0);
            flagsTable.set(Name("EFurSimulation"), 1, 0, 0);
            flagsTable.set(Name("EGrassSimulation"), 2, 0, 0);
            flagsTable.set(Name("DisableSimulation"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x40);
        fields.push(field);
        field.set(0x7, 0x1, Name("localMin", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x1, Name("localMax", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_593a188 = FUN_00cbb0e0(D_5945a38, instanceBuffer2Name(), renderResourceName().index, 0xb0,
                                 &fields, 0x100, FUN_00c688c0, FUN_00c68af0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "StreamBuffer" under "RenderResource" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "data" at +0x50 (kind 0xb, flags 0x1); "type" at +0x40 (kind 0x0, flags 0x1, on the table typeNames); "stride" at +0x44 (kind 0x1, flags 0x1); "num" at +0x48 (kind 0x1, flags 0x1); "data_flag" at +0x5c (kind 0x1, flags 0x0, on the table data_flagNames); "dataFormat" at +0x84 (kind 0x0, flags 0x1, on the table dataFormatNames); then the registry's entry (0xe235d7) */
inline void registerStreamBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949608) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xb, 0x1, Name("data", false), noTypeName(), 0x50);
        fields.push(field);
        Object016c73f0 &typeTable = typeNames05949618();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Static"), 0);
            typeTable.add(Name("Dynamic"), 1);
            typeTable.add(Name("DynamicEx"), 2);
        }
        field.setNamed(0x0, 0x1, &typeTable, Name("type", false), 0x40);
        fields.push(field);
        field.set(0x1, 0x1, Name("stride", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x1, 0x1, Name("num", false), noTypeName(), 0x48);
        fields.push(field);
        Object016c7020 &data_flagTable = data_flagNames05949650();
        if (data_flagTable.size() == 0) {
            data_flagTable.set(Name("DontRelease"), 0, 0, 0);
            data_flagTable.set(Name("DeviceMemory"), 1, 0, 0);
            data_flagTable.set(Name("GPURead"), 2, 0, 0);
            data_flagTable.set(Name("GPUWrite"), 3, 0, 0);
            data_flagTable.set(Name("Resource"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &data_flagTable, Name("data_flag", false), 0x5c);
        fields.push(field);
        Object016cac28 &dataFormatTable = dataFormatNames05949778();
        if (dataFormatTable.size() == 0) {
            dataFormatTable.add(Name("Uknown"), 0);
            dataFormatTable.add(Name("R8G8B8A8_Unorm"), 1);
            dataFormatTable.add(Name("R16G16B16A16_Float"), 2);
            dataFormatTable.add(Name("R16_Float"), 3);
            dataFormatTable.add(Name("R8_Unorm"), 4);
            dataFormatTable.add(Name("R32G32_Float"), 5);
            dataFormatTable.add(Name("R11G11B10_Float"), 6);
            dataFormatTable.add(Name("R32_Uint"), 7);
        }
        field.setNamed(0x0, 0x1, &dataFormatTable, Name("dataFormat", false), 0x84);
        fields.push(field);
        fields.lock.unlock();
        D_5949608 = FUN_00cbb0e0(D_5945a38, streamBufferName(), renderResourceName().index, 0x88,
                                 &fields, 0x100, FUN_00d64f10, FUN_00d650d0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ShadowGeometry" under "Entity" (0x310 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "selectedMesh" at +0x258 (kind 0xc, flags 0x1); "debugFlags" at +0x298 (kind 0x1, flags 0x2, on the table debugFlagsNames); "flags" at +0x29c (kind 0x1, flags 0x2, on the table flagsNames); "subdivThreshold" at +0x2b0 (kind 0x4, flags 0x0); then the registry's entry (0xe241a7) */
inline void registerShadowGeometry()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d800) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x1, Name("selectedMesh", false), renderExtName(), 0x258);
        fields.push(field);
        Object016c7020 &debugFlagsTable = debugFlagsNames05a8d810();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("ShowTriangles"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &debugFlagsTable, Name("debugFlags", false), 0x298);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05a8d938();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Generate"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &flagsTable, Name("flags", false), 0x29c);
        fields.push(field);
        field.set(0x4, 0x0, Name("subdivThreshold", false), noTypeName(), 0x2b0);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d800 = FUN_00cbb0e0(D_5945a38, shadowGeometryName(), entityName().index, 0x310,
                                 &fields, 0x100, FUN_00e96920, FUN_00e96a70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ActionHandler" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "event" at +0x24 (kind 0xa, flags 0x0); "sender" at +0x28 (kind 0xa, flags 0x0); "action" at +0x2c (kind 0x0, flags 0x0, on the table actionNames); "command" at +0x30 (kind 0xa, flags 0x0); "value" at +0x34 (kind 0xa, flags 0x0); "continue" at +0x38 (kind 0x0, flags 0x0); then the registry's entry (0xe25186) */
inline void registerActionHandler()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59394c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &actionTable = actionNames059394d8();
        if (actionTable.size() == 0) {
            actionTable.add(Name("Custom"), 0);
            actionTable.add(Name("SetProperty"), 1);
            actionTable.add(Name("SetPropertyToParam"), 2);
            actionTable.add(Name("DoScript"), 3);
            actionTable.add(Name("CallScript"), 4);
            actionTable.add(Name("Custom_After_CallScript"), 5);
        }
        field.set(0xa, 0x0, Name("event", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("sender", false), noTypeName(), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &actionTable, Name("action", false), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("command", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("value", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0x0, Name("continue", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_59394c0 = FUN_00cbb0e0(D_5945a38, actionHandlerName(), D_5949950[0].index, 0x50, &fields,
                                 0x100, FUN_00c5f1d0, FUN_00c5f330, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EventHandlerExt" under "EntityExt" (0x78 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "processTiming" at +0x68 (kind 0x0, flags 0x0, on the table processTimingNames); "handlers" at +0x50 (kind 0xc, flags 0x10400); "maxEvents" at +0x6c (kind 0x1, flags 0x0); "isFlushWhenDisconnected" at +0x70 (kind 0x0, flags 0x0); then the registry's entry (0xe25d32) */
inline void registerEventHandlerExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59394c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &processTimingTable = processTimingNames05939538();
        if (processTimingTable.size() == 0) {
            processTimingTable.add(Name("EventTask"), 0);
            processTimingTable.add(Name("PrePhysics"), 1);
            processTimingTable.add(Name("BeginFrame"), 2);
        }
        field.setNamed(0x0, 0x0, &processTimingTable, Name("processTiming", false), 0x68);
        fields.push(field);
        field.set(0xc, 0x10400, Name("handlers", false), actionHandlerName(), 0x50, 2);
        fields.push(field);
        field.set(0x1, 0x0, Name("maxEvents", false), noTypeName(), 0x6c, 1);
        fields.push(field);
        field.set(0x0, 0x0, Name("isFlushWhenDisconnected", false), noTypeName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_59394c8 = FUN_00cbb0e0(D_5945a38, eventHandlerExtName(), entityExtName().index, 0x78,
                                 &fields, 0x100, FUN_00c5f340, FUN_00c5f490, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Decal" under "Object", the first of the names at 0x5949950 (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "definition" at +0x28 (kind 0xc, flags 0x10); "flags" at +0x30 (kind 0x1, flags 0x0, on the table flagsNames); "position" at +0x34 (kind 0x6, flags 0x0); "rotation" at +0x40 (kind 0x6, flags 0x0); "scale" at +0x4c (kind 0x6, flags 0x0); "threshold" at +0x58 (kind 0x4, flags 0x0); "acosthreshold" at +0x5c (kind 0x4, flags 0x1); "specularIntensity" at +0x60 (kind 0x4, flags 0x0); "roughnessScale" at +0x64 (kind 0x4, flags 0x0); "bumpScale" at +0x68 (kind 0x4, flags 0x0); "emissiveIntensity" at +0x6c (kind 0x4, flags 0x0); "alphathreshold" at +0x70 (kind 0x4, flags 0x0); "color" at +0x80 (kind 0x7, flags 0x0); "decalMask" at +0x90 (kind 0x1, flags 0x0, on the table decalMaskNames); then the registry's entry (0xe27dc7) */
inline void registerDecal()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938700) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10, Name("definition", false), materialDefinitionName(), 0x28);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05938718();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("TexDiffuse"), 0, 0, 0);
            flagsTable.set(Name("TexNormal"), 1, 0, 0);
            flagsTable.set(Name("TexSpecular"), 2, 0, 0);
            flagsTable.set(Name("TexRoughness"), 3, 0, 0);
            flagsTable.set(Name("TexEmissive"), 4, 0, 0);
            flagsTable.set(Name("UseSpecularIntensity"), 5, 0, 0);
            flagsTable.set(Name("UseRoughnessScale"), 6, 0, 0);
            flagsTable.set(Name("UseBumpScale"), 7, 0, 0);
            flagsTable.set(Name("UseEmissiveIntensity"), 8, 0, 0);
            flagsTable.set(Name("UseAlphaThreshold"), 9, 0, 0);
            flagsTable.set(Name("UseBatchColor"), 10, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x30);
        fields.push(field);
        field.set(0x6, 0x0, Name("position", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x6, 0x0, Name("rotation", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x6, 0x0, Name("scale", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("threshold", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x1, Name("acosthreshold", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("specularIntensity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("roughnessScale", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("bumpScale", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("emissiveIntensity", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("alphathreshold", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x0, Name("color", false), noTypeName(), 0x80);
        fields.push(field);
        Object016c7020 &decalMaskTable = decalMaskNames05938840();
        if (decalMaskTable.size() == 0) {
            decalMaskTable.set(Name("Default"), 0, 0, 0);
            decalMaskTable.set(Name("Movable"), 1, 0, 0);
            decalMaskTable.set(Name("Boy"), 2, 0, 0);
            decalMaskTable.set(Name("Condor"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &decalMaskTable, Name("decalMask", false), 0x90);
        fields.push(field);
        fields.lock.unlock();
        D_5938700 = FUN_00cbb0e0(D_5945a38, decalName(), D_5949950[0].index, 0xa0, &fields, 0x100,
                                 FUN_00c296e0, FUN_00c29890, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalGroup" under "Entity" (0x270 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "decals" at +0x238 (kind 0xc, flags 0x10000); then the registry's entry (0xe28325) */
inline void registerDecalGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938708) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("decals", false), decalName(), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_5938708 = FUN_00cbb0e0(D_5945a38, decalGroupName(), entityName().index, 0x270, &fields,
                                 0x100, FUN_00c29a60, FUN_00c29bf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Instance" under "Object", the first of the names at 0x5949950 (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "position" at +0x24 (kind 0x6, flags 0x0); "rotation" at +0x30 (kind 0x6, flags 0x0); "scale" at +0x3c (kind 0x6, flags 0x0); then the registry's entry (0xe28af3) */
inline void registerInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cef0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("position", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x6, 0x0, Name("rotation", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x6, 0x0, Name("scale", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cef0 = FUN_00cbb0e0(D_5945a38, instanceName(), D_5949950[0].index, 0x48, &fields,
                                 0x100, FUN_00e643c0, FUN_00e64530, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "InstanceGroup" under "Entity" (0x260 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe28ec5) */
inline void registerInstanceGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cef8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5a8cef8 = FUN_00cbb0e0(D_5945a38, instanceGroupName(), entityName().index, 0x260, &fields,
                                 0x100, FUN_00e64640, FUN_00e64790, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "InstancePatchExt" under "EntityExt" (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "InstanceModel" at +0x38 (kind 0xc, flags 0x4); "InstanceModelName" at +0x40 (kind 0xa, flags 0x0); "InstanceBuf2" at +0x48 (kind 0xc, flags 0x40); "InstanceParamName" at +0x50 (kind 0xa, flags 0x0); then the registry's entry (0xe2985e) */
inline void registerInstancePatchExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cf00) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("InstanceModel", false), sceneRootName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("InstanceModelName", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x40, Name("InstanceBuf2", false), instanceBuffer2Name(), 0x48);
        fields.push(field);
        field.set(0xa, 0x0, Name("InstanceParamName", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cf00 = FUN_00cbb0e0(D_5945a38, instancePatchExtName(), entityExtName().index, 0x58,
                                 &fields, 0x100, FUN_00e647d0, FUN_00e64940, &D_57ac9a0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SkinningSettings" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "recalculateNormals" at +0x24 (kind 0x0, flags 0x0); "viewDistanceScale" at +0x30 (kind 0x7, flags 0x0); "vertexBlurTransparencyStrength" at +0x40 (kind 0x4, flags 0x0); "vertexBlurMotionScale" at +0x44 (kind 0x4, flags 0x0); "skinWindIntensity" at +0x48 (kind 0x4, flags 0x0); "skinWindLimit" at +0x4c (kind 0x4, flags 0x0); "skinWindRatio" at +0x50 (kind 0x4, flags 0x0); "skinWindSpeed" at +0x54 (kind 0x4, flags 0x0); "skinWindHardness" at +0x58 (kind 0x4, flags 0x0); "skinWindTextureAnimationSpeed" at +0x5c (kind 0x4, flags 0x0); "skinWindMaxFrameSkip" at +0x60 (kind 0x1, flags 0x0); "skinWindNumFrames" at +0x64 (kind 0x1, flags 0x0); then the registry's entry (0xe2addd) */
inline void registerSkinningSettings()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949068) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("recalculateNormals", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x7, 0x0, Name("viewDistanceScale", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("vertexBlurTransparencyStrength", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("vertexBlurMotionScale", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindIntensity", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindLimit", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindRatio", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindSpeed", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindHardness", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("skinWindTextureAnimationSpeed", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x1, 0x0, Name("skinWindMaxFrameSkip", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x1, 0x0, Name("skinWindNumFrames", false), noTypeName(), 0x64);
        fields.push(field);
        fields.lock.unlock();
        D_5949068 = FUN_00cbb0e0(D_5945a38, skinningSettingsName(), D_5949950[0].index, 0x70,
                                 &fields, 0x100, FUN_00d51fd0, FUN_00d52150, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "LightingSettings" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "ambientBlendRate" at +0x28 (kind 0x4, flags 0x0); "ambientShadowBias" at +0x2c (kind 0x4, flags 0x0); "waterRoughnessOffset" at +0x30 (kind 0x4, flags 0x0); "deferredShader" at +0x24 (kind 0x0, flags 0x0, on the table deferredShaderNames); "pointLightOccluder" at +0x40 (kind 0x7, flags 0x0); "pointLightOccluderJointNames[0]" at +0x50 (kind 0xa, flags 0x0); "pointLightOccluderRadius[0]" at +0x60 (kind 0x4, flags 0x0); "pointLightOccluderJointNames[1]" at +0x54 (kind 0xa, flags 0x0); "pointLightOccluderRadius[1]" at +0x64 (kind 0x4, flags 0x0); "pointLightOccluderJointNames[2]" at +0x58 (kind 0xa, flags 0x0); "pointLightOccluderRadius[2]" at +0x68 (kind 0x4, flags 0x0); "pointLightOccluderJointNames[3]" at +0x5c (kind 0xa, flags 0x0); "pointLightOccluderRadius[3]" at +0x6c (kind 0x4, flags 0x0); then the registry's entry (0xe2c5ec) */
inline void registerLightingSettings()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a8b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("ambientBlendRate", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("ambientShadowBias", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("waterRoughnessOffset", false), noTypeName(), 0x30);
        fields.push(field);
        Object016c72e0 &deferredShaderTable = deferredShaderNames0593a8c8();
        if (deferredShaderTable.size() == 0) {
            deferredShaderTable.add(Name("PS"), 0);
            deferredShaderTable.add(Name("CS"), 1);
        }
        field.setNamed(0x0, 0x0, &deferredShaderTable, Name("deferredShader", false), 0x24);
        fields.push(field);
        field.set(0x7, 0x0, Name("pointLightOccluder", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x0, Name("pointLightOccluderJointNames[0]", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointLightOccluderRadius[0]", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("pointLightOccluderJointNames[1]", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointLightOccluderRadius[1]", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xa, 0x0, Name("pointLightOccluderJointNames[2]", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointLightOccluderRadius[2]", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0xa, 0x0, Name("pointLightOccluderJointNames[3]", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointLightOccluderRadius[3]", false), noTypeName(), 0x6c);
        fields.push(field);
        fields.lock.unlock();
        D_593a8b8 = FUN_00cbb0e0(D_5945a38, lightingSettingsName(), D_5949950[0].index, 0x70,
                                 &fields, 0x100, FUN_00c81980, FUN_00c81ad0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CommonShaderSettings" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "treeHorizontalDitherThreshold" at +0x24 (kind 0x4, flags 0x0); "treeViewNormalDotExponent" at +0x28 (kind 0x4, flags 0x0); "treeClutIndexScale" at +0x2c (kind 0x4, flags 0x0); "treeClut" at +0x30 (kind 0xc, flags 0x0); then the registry's entry (0xe2cf79) */
inline void registerCommonShaderSettings()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948c30) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("treeHorizontalDitherThreshold", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("treeViewNormalDotExponent", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("treeClutIndexScale", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x0, Name("treeClut", false), textureName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5948c30 = FUN_00cbb0e0(D_5945a38, commonShaderSettingsName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_00d48310, FUN_00d48460, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CascadeSettings" under "Object", the first of the names at 0x5949950 (0x120 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "enableSunShadow" at +0x24 (kind 0x0, flags 0x0); "splitDistances" at +0x30 (kind 0x7, flags 0x0); "biasAdd" at +0x40 (kind 0x7, flags 0x0); "biasMul" at +0x50 (kind 0x7, flags 0x0); "numCascades" at +0x60 (kind 0x1, flags 0x0); "minDistance" at +0x64 (kind 0x4, flags 0x0); "behindRange" at +0x68 (kind 0x4, flags 0x0); "useGlobalShadow" at +0xc0 (kind 0x0, flags 0x0); "globalShadowCenter" at +0xd0 (kind 0x7, flags 0x0); "globalShadowRadius" at +0xe0 (kind 0x4, flags 0x0); "globalShadowBehindDistance" at +0xe8 (kind 0x4, flags 0x0); "createGlobalShadow" at +0xe4 (kind 0x0, flags 0x2); "useGlobalShadow2" at +0xec (kind 0x0, flags 0x0); "globalShadowCenter2" at +0xf0 (kind 0x7, flags 0x0); "globalShadowRadius2" at +0x100 (kind 0x4, flags 0x0); "globalShadowBehindDistance2" at +0x108 (kind 0x4, flags 0x0); "createGlobalShadow2" at +0x104 (kind 0x0, flags 0x2); "cascadeEditMode" at +0x10c (kind 0x0, flags 0x2); "globalShadowTex" at +0x70 (kind 0xc, flags 0x2); "globalShadowTex2" at +0x78 (kind 0xc, flags 0x2); then the registry's entry (0xe2f125) */
inline void registerCascadeSettings()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59383c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("enableSunShadow", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x7, 0x0, Name("splitDistances", false), noTypeName(), 0x30, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("biasAdd", false), noTypeName(), 0x40, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("biasMul", false), noTypeName(), 0x50, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("numCascades", false), noTypeName(), 0x60, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("minDistance", false), noTypeName(), 0x64, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("behindRange", false), noTypeName(), 0x68, 1);
        fields.push(field);
        field.set(0x0, 0x0, Name("useGlobalShadow", false), noTypeName(), 0xc0, 2);
        fields.push(field);
        field.set(0x7, 0x0, Name("globalShadowCenter", false), noTypeName(), 0xd0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("globalShadowRadius", false), noTypeName(), 0xe0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("globalShadowBehindDistance", false), noTypeName(), 0xe8, 2);
        fields.push(field);
        field.set(0x0, 0x2, Name("createGlobalShadow", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x0, 0x0, Name("useGlobalShadow2", false), noTypeName(), 0xec, 4);
        fields.push(field);
        field.set(0x7, 0x0, Name("globalShadowCenter2", false), noTypeName(), 0xf0, 4);
        fields.push(field);
        field.set(0x4, 0x0, Name("globalShadowRadius2", false), noTypeName(), 0x100, 4);
        fields.push(field);
        field.set(0x4, 0x0, Name("globalShadowBehindDistance2", false), noTypeName(), 0x108, 4);
        fields.push(field);
        field.set(0x0, 0x2, Name("createGlobalShadow2", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x0, 0x2, Name("cascadeEditMode", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0xc, 0x2, Name("globalShadowTex", false), textureName(), 0x70, 2);
        fields.push(field);
        field.set(0xc, 0x2, Name("globalShadowTex2", false), textureName(), 0x78, 4);
        fields.push(field);
        fields.lock.unlock();
        D_59383c8 = FUN_00cbb0e0(D_5945a38, cascadeSettingsName(), D_5949950[0].index, 0x120,
                                 &fields, 0x100, FUN_00c1f3b0, FUN_00c1f5d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "LightProbe" under "Entity" (0x2e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "offset" at +0x260 (kind 0x7, flags 0x0); "size" at +0x240 (kind 0x7, flags 0x0); "projectionOffset" at +0x2c0 (kind 0x7, flags 0x0); "projectionSize" at +0x2b0 (kind 0x7, flags 0x0); "radius" at +0x250 (kind 0x4, flags 0x0); "glossScale" at +0x288 (kind 0x4, flags 0x0); "glossBias" at +0x28c (kind 0x4, flags 0x0); "cubeMap" at +0x280 (kind 0xc, flags 0x0); "priority" at +0x294 (kind 0x4, flags 0x0); "previewMip" at +0x290 (kind 0x4, flags 0x2); "flags" at +0x2a0 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe3096e) */
inline void registerLightProbe()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a930) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("offset", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x7, 0x0, Name("size", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x7, 0x0, Name("projectionOffset", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("projectionSize", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("glossScale", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x4, 0x0, Name("glossBias", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0xc, 0x0, Name("cubeMap", false), textureName(), 0x280);
        fields.push(field);
        field.set(0x4, 0x0, Name("priority", false), noTypeName(), 0x294);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0593a948();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Generate"), 0, 2, 0);
            flagsTable.set(Name("Updated"), 1, 2, 0);
            flagsTable.set(Name("Cylinder"), 2, 0, 0);
            flagsTable.set(Name("Disable"), 3, 0, 0);
            flagsTable.set(Name("GenerateRoom"), 4, 2, 0);
            flagsTable.set(Name("HighResolution"), 5, 0, 0);
            flagsTable.set(Name("SeparateProjection"), 6, 0, 0);
        }
        field.set(0x4, 0x2, Name("previewMip", false), noTypeName(), 0x290);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x2a0);
        fields.push(field);
        fields.lock.unlock();
        D_593a930 = FUN_00cbb0e0(D_5945a38, lightProbeName(), entityName().index, 0x2e0, &fields,
                                 0x100, FUN_00c81e30, FUN_00c81f80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "IndirectVolume" under "Entity" (0x2f0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "size" at +0x2d0 (kind 0x7, flags 0x0); "testLight" at +0x298 (kind 0xc, flags 0x0); "flags" at +0x2e0 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe313a3) */
inline void registerIndirectVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cdc0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("size", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("testLight", false), lightName(), 0x298);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05a8cdd0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ShowBox"), 0, 0, 0);
            flagsTable.set(Name("ShowGrid"), 1, 0, 0);
            flagsTable.set(Name("Generate"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x2e0);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cdc0 = FUN_00cbb0e0(D_5945a38, indirectVolumeName(), entityName().index, 0x2f0,
                                 &fields, 0x100, FUN_00e63ed0, FUN_00e64090, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "LightVolumeExt" under "EntityExt" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x34 (kind 0x1, flags 0x0, on the table flagsNames); "color" at +0x38 (kind 0x9, flags 0x0); then the registry's entry (0xe31bbb) */
inline void registerLightVolumeExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8cf38) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05a8cf48();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disable"), 0, 0, 0);
            flagsTable.set(Name("CastShadow"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x34);
        fields.push(field);
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5a8cf38 = FUN_00cbb0e0(D_5945a38, lightVolumeExtName(), entityExtName().index, 0x40,
                                 &fields, 0x100, FUN_00e64c80, FUN_00e64df0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BoundingVolume" under "Entity" (0x270 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "size" at +0x240 (kind 0x7, flags 0x0); "radius" at +0x250 (kind 0x4, flags 0x0); "planes" at +0x258 (kind 0x7, flags 0x10001); then the registry's entry (0xe323ec) */
inline void registerBoundingVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8dbb8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("size", false), noTypeName(), 0x240, 16);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x7, 0x10001, Name("planes", false), noTypeName(), 0x258);
        fields.push(field);
        fields.lock.unlock();
        D_5a8dbb8 = FUN_00cbb0e0(D_5945a38, boundingVolumeName(), entityName().index, 0x270,
                                 &fields, 0x100, FUN_00e988c0, FUN_00e98af0, &D_57ac9b8, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "OccluderVolume" under "Entity" (0x2b0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "baseMesh" at +0x238 (kind 0xc, flags 0x0); "score" at +0x2ac (kind 0x4, flags 0x2); then the registry's entry (0xe32ab6) */
inline void registerOccluderVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945a40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("baseMesh", false), renderExtName(), 0x238, 16);
        fields.push(field);
        field.set(0x4, 0x2, Name("score", false), noTypeName(), 0x2ac);
        fields.push(field);
        fields.lock.unlock();
        D_5945a40 = FUN_00cbb0e0(D_5945a38, occluderVolumeName(), entityName().index, 0x2b0,
                                 &fields, 0x100, FUN_00cbd730, FUN_00cbd990, &D_17ac7e8, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FogVolume" under "Entity" (0x250 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x248 (kind 0x1, flags 0x0, on the table flagsNames); "density" at +0x24c (kind 0x4, flags 0x0); then the registry's entry (0xe33250) */
inline void registerFogVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c4b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0598c4d0();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 2, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("density", false), noTypeName(), 0x24c);
        fields.push(field);
        fields.lock.unlock();
        D_598c4b8 = FUN_00cbb0e0(D_5945a38, fogVolumeName(), entityName().index, 0x250, &fields,
                                 0x100, FUN_00df3830, FUN_00df39b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Portal" under "OccluderVolume" (0x2b0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe33625) */
inline void registerPortal()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946de0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5946de0 = FUN_00cbb0e0(D_5945a38, portalName(), occluderVolumeName().index, 0x2b0,
                                 &fields, 0x100, FUN_00d00a40, FUN_00d00ca0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EffectRenderer" under "Entity" (0x240 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x238 (kind 0x1, flags 0x0, on the table flagsNames); "alive" at +0x23c (kind 0x0, flags 0x2); then the registry's entry (0xe33dcb) */
inline void registerEffectRenderer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59389c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames059389d0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ComputeFirstStage"), 0, 0, 0);
            flagsTable.set(Name("ComputeBeforeTileCull"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x238);
        fields.push(field);
        field.set(0x0, 0x2, Name("alive", false), noTypeName(), 0x23c);
        fields.push(field);
        fields.lock.unlock();
        D_59389c0 = FUN_00cbb0e0(D_5945a38, effectRendererName(), entityName().index, 0x240,
                                 &fields, 0x100, FUN_00c2a5d0, FUN_00c2a720, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SHBlend" under "Entity" (0x290 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "Flag" at +0x238 (kind 0x1, flags 0x0, on the table flagNames); "SHBuffers0" at +0x240 (kind 0xc, flags 0x0); "SHBuffers1" at +0x248 (kind 0xc, flags 0x0); "SHBuffers2" at +0x250 (kind 0xc, flags 0x0); "SHBuffers3" at +0x258 (kind 0xc, flags 0x0); "SHBuffers4" at +0x260 (kind 0xc, flags 0x0); "SHBufferSize" at +0x268 (kind 0x0, flags 0x3); "BlendFrom" at +0x26c (kind 0x0, flags 0x2); "BlendTo" at +0x270 (kind 0x0, flags 0x2); "BlendSpeed" at +0x274 (kind 0x4, flags 0x0); "BlendWeight" at +0x278 (kind 0x4, flags 0x3); then the registry's entry (0xe358eb) */
inline void registerSHBlend()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948c38) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagTable = flagNames05948c48();
        if (flagTable.size() == 0) {
            flagTable.set(Name("Disable"), 0, 0, 0);
            flagTable.set(Name("Bake0"), 1, 2, 0);
            flagTable.set(Name("Bake1"), 2, 2, 0);
            flagTable.set(Name("Bake2"), 3, 2, 0);
            flagTable.set(Name("Bake3"), 4, 2, 0);
            flagTable.set(Name("Bake4"), 5, 2, 0);
            flagTable.set(Name("Clear0"), 6, 2, 0);
            flagTable.set(Name("Clear1"), 7, 2, 0);
            flagTable.set(Name("Clear2"), 8, 2, 0);
            flagTable.set(Name("Clear3"), 9, 2, 0);
            flagTable.set(Name("Clear4"), 10, 2, 0);
            flagTable.set(Name("TestBake"), 11, 2, 0);
        }
        field.setNamed(0x1, 0x0, &flagTable, Name("Flag", false), 0x238);
        fields.push(field);
        field.set(0xc, 0x0, Name("SHBuffers0", false), streamBufferName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x0, Name("SHBuffers1", false), streamBufferName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x0, Name("SHBuffers2", false), streamBufferName(), 0x250);
        fields.push(field);
        field.set(0xc, 0x0, Name("SHBuffers3", false), streamBufferName(), 0x258);
        fields.push(field);
        field.set(0xc, 0x0, Name("SHBuffers4", false), streamBufferName(), 0x260);
        fields.push(field);
        field.set(0x0, 0x3, Name("SHBufferSize", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x0, 0x2, Name("BlendFrom", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x0, 0x2, Name("BlendTo", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x0, Name("BlendSpeed", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x4, 0x3, Name("BlendWeight", false), noTypeName(), 0x278);
        fields.push(field);
        fields.lock.unlock();
        D_5948c38 = FUN_00cbb0e0(D_5945a38, sHBlendName(), entityName().index, 0x290, &fields,
                                 0x100, FUN_00d48670, FUN_00d48840, &D_17ac848, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SHGrid" under "Entity" (0x280 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "Flag" at +0x238 (kind 0x1, flags 0x2, on the table flagNames); "ProbeDiv" at +0x240 (kind 0x7, flags 0x0); "Textures" at +0x250 (kind 0xc, flags 0x10000); "IndexTexs" at +0x268 (kind 0xc, flags 0x10000); then the registry's entry (0xe3646d) */
inline void registerSHGrid()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948d78) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagTable = flagNames05948d88();
        if (flagTable.size() == 0) {
            flagTable.set(Name("Uninitialized"), 0, 0, 0);
            flagTable.set(Name("Disable"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &flagTable, Name("Flag", false), 0x238);
        fields.push(field);
        field.set(0x7, 0x0, Name("ProbeDiv", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x10000, Name("Textures", false), textureName(), 0x250);
        fields.push(field);
        field.set(0xc, 0x10000, Name("IndexTexs", false), textureName(), 0x268);
        fields.push(field);
        fields.lock.unlock();
        D_5948d78 = FUN_00cbb0e0(D_5945a38, sHGridName(), entityName().index, 0x280, &fields, 0x100,
                                 FUN_00d48af0, FUN_00d48cc0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SwingCommonParam" under "Object", the first of the names at 0x5949950 (0x28 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe36b37) */
inline void registerSwingCommonParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a628) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0598a640();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disabled"), 0, 0, 0);
            flagsTable.set(Name("ShowDebug"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_598a628 = FUN_00cbb0e0(D_5945a38, swingCommonParamName(), D_5949950[0].index, 0x28,
                                 &fields, 0x100, FUN_00d881a0, FUN_00d88300, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SwingExt" under "WindRecvExt" (0x1d0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "simFlags" at +0x178 (kind 0x1, flags 0x0, on the table simFlagsNames); "simPos" at +0x190 (kind 0x7, flags 0x2); "simRot" at +0x180 (kind 0x7, flags 0x22); "wRot" at +0x1b0 (kind 0x7, flags 0x23); "wRotLerp" at +0x1c0 (kind 0x4, flags 0x0); "moveScale" at +0x1a0 (kind 0x4, flags 0x0); "swingType" at +0x170 (kind 0xc, flags 0x0); "particleName" at +0x1c4 (kind 0xa, flags 0x0); then the registry's entry (0xe37d7d) */
inline void registerSwingExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a630) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &simFlagsTable = simFlagsNames0598a768();
        if (simFlagsTable.size() == 0) {
            simFlagsTable.set(Name("Disabled"), 0, 0, 0);
            simFlagsTable.set(Name("NotJoint"), 1, 0, 0);
            simFlagsTable.set(Name("Tree"), 2, 0, 0);
            simFlagsTable.set(Name("ShowDebug"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &simFlagsTable, Name("simFlags", false), 0x178);
        fields.push(field);
        field.set(0x7, 0x2, Name("simPos", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x7, 0x22, Name("simRot", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x7, 0x23, Name("wRot", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("wRotLerp", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveScale", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0xc, 0x0, Name("swingType", false), swingTypeName(), 0x170);
        fields.push(field);
        field.set(0xa, 0x0, Name("particleName", false), noTypeName(), 0x1c4);
        fields.push(field);
        fields.lock.unlock();
        D_598a630 = FUN_00cbb0e0(D_5945a38, swingExtName(), windRecvExtName().index, 0x1d0, &fields,
                                 0x100, FUN_00d88310, FUN_00d88590, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SwingBuffer" under "InstanceBuffer2" (0x240 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "simulationS" at +0xb8 (kind 0xc, flags 0x51); "simulationD" at +0xb0 (kind 0xc, flags 0x12); "simulationR" at +0xc0 (kind 0xc, flags 0x12); "wind" at +0xc8 (kind 0xc, flags 0x12); "emitter" at +0xd0 (kind 0xc, flags 0x12); "params" at +0xd8 (kind 0xc, flags 0x0); "grassType" at +0xe0 (kind 0xc, flags 0x0); "fadeLength" at +0x228 (kind 0x4, flags 0x0); "fadeValue" at +0x22c (kind 0x4, flags 0x3); then the registry's entry (0xe38f90) */
inline void registerSwingBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a600) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x51, Name("simulationS", false), streamBufferName(), 0xb8);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationD", false), streamBufferName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x12, Name("simulationR", false), streamBufferName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x12, Name("wind", false), streamBufferName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x12, Name("emitter", false), streamBufferName(), 0xd0);
        fields.push(field);
        field.set(0xc, 0x0, Name("params", false), swingTypeName(), 0xd8);
        fields.push(field);
        field.set(0xc, 0x0, Name("grassType", false), grassTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeLength", false), noTypeName(), 0x228);
        fields.push(field);
        field.set(0x4, 0x3, Name("fadeValue", false), noTypeName(), 0x22c);
        fields.push(field);
        fields.lock.unlock();
        D_598a600 = FUN_00cbb0e0(D_5945a38, swingBufferName(), instanceBuffer2Name().index, 0x240,
                                 &fields, 0x100, FUN_00d86010, FUN_00d86280, &D_57ac8b8, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GrassType" under "Object", the first of the names at 0x5949950 (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "accelStep" at +0x24 (kind 0x4, flags 0x0); "accelMax" at +0x28 (kind 0x4, flags 0x0); "accelDamping" at +0x2c (kind 0x4, flags 0x0); "windToSpeed" at +0x30 (kind 0x4, flags 0x0); "slowFrame" at +0x34 (kind 0x4, flags 0x0); "skipFrame" at +0x38 (kind 0x4, flags 0x0); "animThreshold" at +0x3c (kind 0x4, flags 0x0); "animDamping" at +0x40 (kind 0x4, flags 0x0); then the registry's entry (0xe39ef5) */
inline void registerGrassType()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a5f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("accelStep", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("accelMax", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("accelDamping", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("windToSpeed", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("slowFrame", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("skipFrame", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("animThreshold", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("animDamping", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_598a5f8 = FUN_00cbb0e0(D_5945a38, grassTypeName(), D_5949950[0].index, 0x48, &fields,
                                 0x100, FUN_00d85e70, FUN_00d86000, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FurType" under "Object", the first of the names at 0x5949950 (0xe0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "furScale" at +0x30 (kind 0x7, flags 0x0); "furParam" at +0x40 (kind 0x7, flags 0x0); "furForce" at +0x50 (kind 0x4, flags 0x0); "furAnimRanges" at +0xa8 (kind 0x4, flags 0x10000); "waterIn" at +0xc8 (kind 0xc, flags 0x0); "waterOut" at +0xd0 (kind 0xc, flags 0x0); then the registry's entry (0xe3ab91) */
inline void registerFurType()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a580) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("furScale", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x0, Name("furParam", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("furForce", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x10000, Name("furAnimRanges", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0xc, 0x0, Name("waterIn", false), swingParamName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x0, Name("waterOut", false), swingParamName(), 0xd0);
        fields.push(field);
        fields.lock.unlock();
        D_598a580 = FUN_00cbb0e0(D_5945a38, furTypeName(), D_5949950[0].index, 0xe0, &fields, 0x100,
                                 FUN_00d7f280, FUN_00d7f440, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FurEffectBuffer" under "EntityExt" (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "status" at +0x68 (kind 0x0, flags 0x2, on the table statusNames); "buffers" at +0x38 (kind 0xc, flags 0x10000); "hashIDs" at +0x50 (kind 0x1, flags 0x10000); then the registry's entry (0xe3b64d) */
inline void registerFurEffectBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a590) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &statusTable = statusNames0598a5b0();
        if (statusTable.size() == 0) {
            statusTable.add(Name("Initialize"), 0);
            statusTable.add(Name("Reset"), 1);
            statusTable.add(Name("Done"), 2);
            statusTable.add(Name("Editor"), 3);
        }
        field.setNamed(0x0, 0x2, &statusTable, Name("status", false), 0x68);
        fields.push(field);
        field.set(0xc, 0x10000, Name("buffers", false), streamBufferName(), 0x38);
        fields.push(field);
        field.set(0x1, 0x10000, Name("hashIDs", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_598a590 = FUN_00cbb0e0(D_5945a38, furEffectBufferName(), entityExtName().index, 0x70,
                                 &fields, 0x100, FUN_00d85060, FUN_00d85220, &D_57ac8b0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CloudEffect" under "EffectRenderer" (0x3e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "height" at +0x330 (kind 0x4, flags 0x0); "sunDir" at +0x340 (kind 0x7, flags 0x0); "sunColor" at +0x334 (kind 0x9, flags 0x0); "ambColor" at +0x350 (kind 0x9, flags 0x0); "cloudColor" at +0x358 (kind 0x9, flags 0x0); "rayMinCloud" at +0x360 (kind 0x4, flags 0x0); "rayMaxCloud" at +0x364 (kind 0x4, flags 0x0); "rayDivCloud" at +0x368 (kind 0x4, flags 0x0); "rayAbsorbCloud" at +0x36c (kind 0x4, flags 0x0); "rayMaxSun" at +0x370 (kind 0x4, flags 0x0); "rayDivSun" at +0x374 (kind 0x4, flags 0x0); "rayAbsorbSun" at +0x378 (kind 0x4, flags 0x0); "noiseScale" at +0x380 (kind 0x7, flags 0x0); "noiseFreq" at +0x390 (kind 0x7, flags 0x0); "noisePosScale" at +0x3a0 (kind 0x4, flags 0x0); "noiseThickness" at +0x3a4 (kind 0x4, flags 0x0); "noiseSharpness" at +0x3a8 (kind 0x4, flags 0x0); "noiseTex" at +0x3b0 (kind 0xc, flags 0x0); "noiseTexScale" at +0x3b8 (kind 0x4, flags 0x0); "shiftDir" at +0x3c0 (kind 0x7, flags 0x0); "shiftAmount" at +0x3d0 (kind 0x4, flags 0x0); then the registry's entry (0xe3d9ad) */
inline void registerCloudEffect()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cda8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("height", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x7, 0x0, Name("sunDir", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x9, 0x0, Name("sunColor", false), noTypeName(), 0x334);
        fields.push(field);
        field.set(0x9, 0x0, Name("ambColor", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x9, 0x0, Name("cloudColor", false), noTypeName(), 0x358);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayMinCloud", false), noTypeName(), 0x360);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayMaxCloud", false), noTypeName(), 0x364);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayDivCloud", false), noTypeName(), 0x368);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayAbsorbCloud", false), noTypeName(), 0x36c);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayMaxSun", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayDivSun", false), noTypeName(), 0x374);
        fields.push(field);
        field.set(0x4, 0x0, Name("rayAbsorbSun", false), noTypeName(), 0x378);
        fields.push(field);
        field.set(0x7, 0x0, Name("noiseScale", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x7, 0x0, Name("noiseFreq", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x4, 0x0, Name("noisePosScale", false), noTypeName(), 0x3a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("noiseThickness", false), noTypeName(), 0x3a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("noiseSharpness", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0xc, 0x0, Name("noiseTex", false), textureName(), 0x3b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("noiseTexScale", false), noTypeName(), 0x3b8);
        fields.push(field);
        field.set(0x7, 0x0, Name("shiftDir", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("shiftAmount", false), noTypeName(), 0x3d0);
        fields.push(field);
        fields.lock.unlock();
        D_598cda8 = FUN_00cbb0e0(D_5945a38, cloudEffectName(), effectRendererName().index, 0x3e0,
                                 &fields, 0x100, FUN_00e57d60, FUN_00e57eb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ScreenEffect" under "EffectRenderer" (0x2c0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "simFlags" at +0x240 (kind 0x1, flags 0x0, on the table simFlagsNames); "w" at +0x244 (kind 0x1, flags 0x0); "h" at +0x248 (kind 0x1, flags 0x0); "texInput" at +0x258 (kind 0xc, flags 0x0); "texOutput" at +0x260 (kind 0xc, flags 0x0); "simulate" at +0x250 (kind 0xc, flags 0x0); then the registry's entry (0xe3e7ea) */
inline void registerScreenEffect()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cde0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &simFlagsTable = simFlagsNames0598cdf0();
        if (simFlagsTable.size() == 0)
            simFlagsTable.set(Name("StopSimulate"), 0, 2, 0);
        field.setNamed(0x1, 0x0, &simFlagsTable, Name("simFlags", false), 0x240);
        fields.push(field);
        field.set(0x1, 0x0, Name("w", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x1, 0x0, Name("h", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x0, Name("texInput", false), textureName(), 0x258);
        fields.push(field);
        field.set(0xc, 0x0, Name("texOutput", false), textureName(), 0x260);
        fields.push(field);
        field.set(0xc, 0x0, Name("simulate", false), streamBufferName(), 0x250);
        fields.push(field);
        fields.lock.unlock();
        D_598cde0 = FUN_00cbb0e0(D_5945a38, screenEffectName(), effectRendererName().index, 0x2c0,
                                 &fields, 0x100, FUN_00e5a170, FUN_00e5a340, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "UnderwaterPostEffect" under "EffectRenderer" (0x2c0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "offset" at +0x280 (kind 0x7, flags 0x2); "speed" at +0x290 (kind 0x7, flags 0x0); "scale" at +0x2a0 (kind 0x5, flags 0x0); "frequency" at +0x2a8 (kind 0x4, flags 0x0); "persistence" at +0x2ac (kind 0x4, flags 0x0); "octave" at +0x2b0 (kind 0x1, flags 0x0); then the registry's entry (0xe3f4bf) */
inline void registerUnderwaterPostEffect()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cf20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x2, Name("offset", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x7, 0x0, Name("speed", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x5, 0x0, Name("scale", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("frequency", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("persistence", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x1, 0x0, Name("octave", false), noTypeName(), 0x2b0);
        fields.push(field);
        fields.lock.unlock();
        D_598cf20 = FUN_00cbb0e0(D_5945a38, underwaterPostEffectName(), effectRendererName().index,
                                 0x2c0, &fields, 0x100, FUN_00e5acb0, FUN_00e5ae90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialTexture" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "type" at +0x24 (kind 0x0, flags 0x0, on the table typeNames); "index" at +0x28 (kind 0x0, flags 0x0); "texture" at +0x30 (kind 0xc, flags 0x4); then the registry's entry (0xe3ff96) */
inline void registerMaterialTexture()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593aa90) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &typeTable = typeNames0593aaa8();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Color"), 0);
            typeTable.add(Name("Normal"), 1);
            typeTable.add(Name("Specular"), 2);
            typeTable.add(Name("Blend"), 3);
            typeTable.add(Name("Custom"), 4);
        }
        field.setNamed(0x0, 0x0, &typeTable, Name("type", false), 0x24);
        fields.push(field);
        field.set(0x0, 0x0, Name("index", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x4, Name("texture", false), textureName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_593aa90 = FUN_00cbb0e0(D_5945a38, materialTextureName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_00c91c60, FUN_00c91db0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Material" under "RenderResource" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "color" at +0x70 (kind 0x9, flags 0x0); "textures" at +0x58 (kind 0xc, flags 0x10000); "definition" at +0x50 (kind 0xc, flags 0x0); then the registry's entry (0xe40801) */
inline void registerMaterial()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593aa98) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x9, 0x0, Name("color", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10000, Name("textures", false), materialTextureName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x0, Name("definition", false), materialDefinitionName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_593aa98 = FUN_00cbb0e0(D_5945a38, materialName(), renderResourceName().index, 0x80,
                                 &fields, 0x100, FUN_00c91dc0, FUN_00c91f10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialDesc" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "albedo" at +0x28 (kind 0xc, flags 0x0); "normal" at +0x30 (kind 0xc, flags 0x0); "specular" at +0x38 (kind 0xc, flags 0x0); "roughness" at +0x40 (kind 0xc, flags 0x0); "emissive" at +0x48 (kind 0xc, flags 0x0); then the registry's entry (0xe41377) */
inline void registerMaterialDesc()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593ab08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("albedo", false), textureName(), 0x28, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("normal", false), textureName(), 0x30, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("specular", false), textureName(), 0x38, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("roughness", false), textureName(), 0x40, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("emissive", false), textureName(), 0x48, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593ab08 = FUN_00cbb0e0(D_5945a38, materialDescName(), D_5949950[0].index, 0x50, &fields,
                                 0x100, FUN_00c925d0, FUN_00c92720, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialCompositeLayer" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "desc" at +0x28 (kind 0xc, flags 0x0); "mask" at +0x30 (kind 0xc, flags 0x0); "texTilePan" at +0x40 (kind 0x7, flags 0x0); then the registry's entry (0xe41b7b) */
inline void registerMaterialCompositeLayer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593ab10) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("desc", false), materialDescName(), 0x28, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("mask", false), textureName(), 0x30, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("texTilePan", false), noTypeName(), 0x40, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593ab10 = FUN_00cbb0e0(D_5945a38, materialCompositeLayerName(), D_5949950[0].index, 0x50,
                                 &fields, 0x100, FUN_00c92e70, FUN_00c92fc0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialComposite" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "layers" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe4206f) */
inline void registerMaterialComposite()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593ab18) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("layers", false), materialCompositeLayerName(), 0x28, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593ab18 = FUN_00cbb0e0(D_5945a38, materialCompositeName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00c932a0, FUN_00c93420, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ExtraMaterialData" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "fogCanceller" at +0x2c (kind 0x4, flags 0x0); "saoCanceller" at +0x30 (kind 0x4, flags 0x0); "backlightRange" at +0x3c (kind 0x4, flags 0x0); "backlightColor" at +0x34 (kind 0x9, flags 0x0); "rampRange" at +0x40 (kind 0x4, flags 0x0); "rampIntensity" at +0x44 (kind 0x4, flags 0x0); "albedoRatio" at +0x48 (kind 0x4, flags 0x0); "scatteringRange" at +0x4c (kind 0x4, flags 0x0); "backlightIndirectIntensity" at +0x50 (kind 0x4, flags 0x0); "backlightIndirectRampRange" at +0x54 (kind 0x4, flags 0x0); then the registry's entry (0xe432e1) */
inline void registerExtraMaterialData()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593a048) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("fogCanceller", false), noTypeName(), 0x2c, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("saoCanceller", false), noTypeName(), 0x30, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("backlightRange", false), noTypeName(), 0x3c, 1);
        fields.push(field);
        field.set(0x9, 0x0, Name("backlightColor", false), noTypeName(), 0x34, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("rampRange", false), noTypeName(), 0x40, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("rampIntensity", false), noTypeName(), 0x44, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("albedoRatio", false), noTypeName(), 0x48, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("scatteringRange", false), noTypeName(), 0x4c, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("backlightIndirectIntensity", false), noTypeName(), 0x50, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("backlightIndirectRampRange", false), noTypeName(), 0x54, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593a048 = FUN_00cbb0e0(D_5945a38, extraMaterialDataName(), D_5949950[0].index, 0x58,
                                 &fields, 0x100, FUN_00c64bc0, FUN_00c64d10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ParticleMaterialDefinition" under "MaterialDefinition" (0x5d0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe436b5) */
inline void registerParticleMaterialDefinition()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945a58) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5945a58 = FUN_00cbb0e0(D_5945a38, particleMaterialDefinitionName(),
                                 materialDefinitionName().index, 0x5d0, &fields, 0x100,
                                 FUN_00cc9e40, FUN_00cc9f90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialDefinitionLayer" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "texTilePan" at +0x30 (kind 0x7, flags 0x0); "uvScrollSpeed" at +0x40 (kind 0x5, flags 0x0); "mask" at +0x48 (kind 0xc, flags 0x0); "layerIndex" at +0x50 (kind 0xc, flags 0x0); "definition" at +0x58 (kind 0xc, flags 0x14); "layerFlags" at +0x60 (kind 0x1, flags 0x0, on the table layerFlagsNames); then the registry's entry (0xe444e9) */
inline void registerMaterialDefinitionLayer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_593ab20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("texTilePan", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x5, 0x0, Name("uvScrollSpeed", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x0, Name("mask", false), textureName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("layerIndex", false), textureName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x14, Name("definition", false), materialDefinitionName(), 0x58);
        fields.push(field);
        Object016c7020 &layerFlagsTable = layerFlagsNames0593ab68();
        if (layerFlagsTable.size() == 0) {
            layerFlagsTable.set(Name("MaskUV1"), 0, 0, 0);
            layerFlagsTable.set(Name("MultiplyBlend"), 2, 0, 0);
            layerFlagsTable.set(Name("SysUvScroll"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &layerFlagsTable, Name("layerFlags", false), 0x60, 1);
        fields.push(field);
        fields.lock.unlock();
        D_593ab20 = FUN_00cbb0e0(D_5945a38, materialDefinitionLayerName(), D_5949950[0].index, 0x70,
                                 &fields, 0x100, FUN_00c93570, FUN_00c936c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomShaderParam" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "parameterName" at +0x24 (kind 0xa, flags 0x0); "parameterOffset" at +0x28 (kind 0x1, flags 0x0); "parameterSize" at +0x2c (kind 0x1, flags 0x0); then the registry's entry (0xe44cc3) */
inline void registerCustomShaderParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59383e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("parameterName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x0, Name("parameterOffset", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("parameterSize", false), noTypeName(), 0x2c);
        fields.push(field);
        fields.lock.unlock();
        D_59383e8 = FUN_00cbb0e0(D_5945a38, customShaderParamName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_00c23b00, FUN_00c23c60, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomShaderTexture" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "parameterName" at +0x24 (kind 0xa, flags 0x0); "defaultTextureName" at +0x28 (kind 0xa, flags 0x0); then the registry's entry (0xe45311) */
inline void registerCustomShaderTexture()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59383f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("parameterName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("defaultTextureName", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59383f0 = FUN_00cbb0e0(D_5945a38, customShaderTextureName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_00c23c70, FUN_00c23dc0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomShader" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "path" at +0x24 (kind 0xa, flags 0x0); "hasCustomZPass" at +0x28 (kind 0x0, flags 0x0); "pass" at +0x2c (kind 0x0, flags 0x0, on the table passNames); "flags" at +0x30 (kind 0x1, flags 0x0, on the table flagsNames); "customParamDescArray" at +0x38 (kind 0xc, flags 0x10000); "customTextureDescArray" at +0x50 (kind 0xc, flags 0x10000); then the registry's entry (0xe462fd) */
inline void registerCustomShader()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59383f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("path", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x0, 0x0, Name("hasCustomZPass", false), noTypeName(), 0x28);
        fields.push(field);
        Object016c73a8 &passTable = passNames05938430();
        if (passTable.size() == 0) {
            passTable.add(Name("Forward"), 0);
            passTable.add(Name("ForwardTrans"), 1);
            passTable.add(Name("Deferred"), 2);
            passTable.add(Name("Water"), 3);
        }
        field.setNamed(0x0, 0x0, &passTable, Name("pass", false), 0x2c);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05938470();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("AmbientLighting"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x30);
        fields.push(field);
        field.set(0xc, 0x10000, Name("customParamDescArray", false), customShaderParamName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x10000, Name("customTextureDescArray", false), customShaderTextureName(),
                  0x50);
        fields.push(field);
        fields.lock.unlock();
        D_59383f8 = FUN_00cbb0e0(D_5945a38, customShaderName(), D_5949950[0].index, 0x70, &fields,
                                 0x20, FUN_00c23ea0, FUN_00c23ff0, &D_17ac770, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomShaderLibrary" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "shaders" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe467ff) */
inline void registerCustomShaderLibrary()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938400) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("shaders", false), customShaderName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5938400 = FUN_00cbb0e0(D_5945a38, customShaderLibraryName(), D_5949950[0].index, 0x40,
                                 &fields, 0x1, FUN_00c24610, FUN_00c24790, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "World" under "Entity" (0x8360 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "activeCamera" at +0x2c8 (kind 0xc, flags 0x0); "defaultLight" at +0x2d0 (kind 0xc, flags 0x0); "activeEnvironment" at +0x2e0 (kind 0xc, flags 0x0); "previousEnvironment" at +0x2e8 (kind 0xc, flags 0x0); "forceEmitters" at +0x2b0 (kind 0xc, flags 0x10001); "references" at +0x308 (kind 0xc, flags 0x10000); then the registry's entry (0xe47511) */
inline void registerWorld()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a9f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("activeCamera", false), cameraName(), 0x2c8);
        fields.push(field);
        field.set(0xc, 0x0, Name("defaultLight", false), lightName(), 0x2d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("activeEnvironment", false), environmentName(), 0x2e0);
        fields.push(field);
        field.set(0xc, 0x0, Name("previousEnvironment", false), environmentName(), 0x2e8);
        fields.push(field);
        field.set(0xc, 0x10001, Name("forceEmitters", false), forceEmitterName(), 0x2b0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("references", false), D_5949950[0], 0x308);
        fields.push(field);
        fields.lock.unlock();
        D_598a9f0 = FUN_00cbb0e0(D_5945a38, worldName(), entityName().index, 0x8360, &fields, 0x1,
                                 FUN_00d8ae20, FUN_00d8af70, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Mesh" under "Entity" (0x240 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "isClosed" at +0x23c (kind 0x0, flags 0x1); then the registry's entry (0xe47a5c) */
inline void registerMesh()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59453d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x1, Name("isClosed", false), noTypeName(), 0x23c);
        fields.push(field);
        fields.lock.unlock();
        D_59453d0 = FUN_00cbb0e0(D_5945a38, meshName(), entityName().index, 0x240, &fields, 0x400,
                                 FUN_00ca2720, FUN_00ca2870, &D_17ac7b0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Model" under "SceneRoot" (0x2c0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe47e25) */
inline void registerModel()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59453d8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_59453d8 = FUN_00cbb0e0(D_5945a38, modelName(), sceneRootName().index, 0x2c0, &fields,
                                 0x10, FUN_00ca2960, FUN_00ca2bb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Bone" under "Entity" (0x280 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "rootRotation" at +0x240 (kind 0x7, flags 0x21); "rootPosition" at +0x250 (kind 0x7, flags 0x1); "rootScale" at +0x260 (kind 0x7, flags 0x1); then the registry's entry (0xe485e9) */
inline void registerBone()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948eb8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x21, Name("rootRotation", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x7, 0x1, Name("rootPosition", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x7, 0x1, Name("rootScale", false), noTypeName(), 0x260);
        fields.push(field);
        fields.lock.unlock();
        D_5948eb8 = FUN_00cbb0e0(D_5945a38, boneName(), entityName().index, 0x280, &fields, 0x400,
                                 FUN_00d48d60, FUN_00d48ee0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Skeleton" under "Entity" (0x490 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "bones" at +0x238 (kind 0xc, flags 0x10001); "sklData" at +0x480 (kind 0xc, flags 0x0); "charaScale" at +0x258 (kind 0x4, flags 0x0); then the registry's entry (0xe48e54) */
inline void registerSkeleton()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948ec8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10001, Name("bones", false), boneName(), 0x238);
        fields.push(field);
        field.set(0xc, 0x0, Name("sklData", false), skeletonDataBindName(), 0x480);
        fields.push(field);
        field.set(0x4, 0x0, Name("charaScale", false), noTypeName(), 0x258, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5948ec8 = FUN_00cbb0e0(D_5945a38, skeletonName(), entityName().index, 0x490, &fields,
                                 0x10, FUN_00d49070, FUN_00d49250, &D_17ac850, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SkeletonDataBind" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "data" at +0x28 (kind 0xb, flags 0x1); then the registry's entry (0xe49333) */
inline void registerSkeletonDataBind()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948ec0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xb, 0x1, Name("data", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5948ec0 = FUN_00cbb0e0(D_5945a38, skeletonDataBindName(), D_5949950[0].index, 0x58,
                                 &fields, 0x10, FUN_00d48ef0, FUN_00d49060, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SkinCluster" under "Object", the first of the names at 0x5949950 (0x98 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "boneNames" at +0x28 (kind 0xa, flags 0x10201); "bindPoseMatrices" at +0x40 (kind 0x8, flags 0x10201); "numWeights" at +0x88 (kind 0x1, flags 0x1); "weights" at +0x58 (kind 0xb, flags 0x201); "flags" at +0x8c (kind 0x1, flags 0x1, on the table flagsNames); then the registry's entry (0xe49f12) */
inline void registerSkinCluster()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8da68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10201, Name("boneNames", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x8, 0x10201, Name("bindPoseMatrices", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x1, Name("numWeights", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0xb, 0x201, Name("weights", false), noTypeName(), 0x58);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05a8da78();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Weights_8"), 0, 0, 0);
        field.setNamed(0x1, 0x1, &flagsTable, Name("flags", false), 0x8c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8da68 = FUN_00cbb0e0(D_5945a38, skinClusterName(), D_5949950[0].index, 0x98, &fields,
                                 0x20, FUN_00e96f30, FUN_00e97110, &D_57ac9a8, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "RdNode" under "Entity" (0x350 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "boneName" at +0x23c (kind 0xa, flags 0x1); "stiffness" at +0x244 (kind 0x4, flags 0x0); "damping" at +0x248 (kind 0x4, flags 0x0); "active" at +0x238 (kind 0x0, flags 0x0); "rdNodeFlags" at +0x24c (kind 0x1, flags 0x0, on the table rdNodeFlagsNames); then the registry's entry (0xe4abda) */
inline void registerRdNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59473c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &rdNodeFlagsTable = rdNodeFlagsNames059473d8();
        if (rdNodeFlagsTable.size() == 0) {
            rdNodeFlagsTable.set(Name("SyncPivotToBindPose"), 0, 0, 0);
            rdNodeFlagsTable.set(Name("SyncPivotToAnimation"), 1, 0, 0);
        }
        field.set(0xa, 0x1, Name("boneName", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0x4, 0x0, Name("stiffness", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("damping", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x0, 0x0, Name("active", false), noTypeName(), 0x238);
        fields.push(field);
        field.setNamed(0x1, 0x0, &rdNodeFlagsTable, Name("rdNodeFlags", false), 0x24c);
        fields.push(field);
        fields.lock.unlock();
        D_59473c0 = FUN_00cbb0e0(D_5945a38, rdNodeName(), entityName().index, 0x350, &fields, 0x100,
                                 FUN_00d0daf0, FUN_00d0dd90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Ragdoll" under "Entity" (0x900 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "active" at +0x238 (kind 0x0, flags 0x0); "rdNodes" at +0x240 (kind 0xc, flags 0x10001); "parentIndices" at +0x260 (kind 0x0, flags 0x10003); "constraints" at +0x278 (kind 0xc, flags 0x10003); "constraintDataIndices" at +0x290 (kind 0x0, flags 0x10003); "enforceBones" at +0x2a8 (kind 0x0, flags 0x10002); "excludeEnforceBoneNames" at +0x2c0 (kind 0xa, flags 0x10002); then the registry's entry (0xe4ba65) */
inline void registerRagdoll()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59473c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("active", false), noTypeName(), 0x238, 32);
        fields.push(field);
        field.set(0xc, 0x10001, Name("rdNodes", false), rdNodeName(), 0x240, 16);
        fields.push(field);
        field.set(0x0, 0x10003, Name("parentIndices", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0xc, 0x10003, Name("constraints", false), constraintName(), 0x278);
        fields.push(field);
        field.set(0x0, 0x10003, Name("constraintDataIndices", false), noTypeName(), 0x290);
        fields.push(field);
        field.set(0x0, 0x10002, Name("enforceBones", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0xa, 0x10002, Name("excludeEnforceBoneNames", false), noTypeName(), 0x2c0);
        fields.push(field);
        fields.lock.unlock();
        D_59473c8 = FUN_00cbb0e0(D_5945a38, ragdollName(), entityName().index, 0x900, &fields, 0x10,
                                 FUN_00d0dda0, FUN_00d0def0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FacialWeightMap" under "Object", the first of the names at 0x5949950 (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe4bdcf) */
inline void registerFacialWeightMap()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cf38) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_598cf38 = FUN_00cbb0e0(D_5945a38, facialWeightMapName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_00e5b650, FUN_00e5b7d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SkinMesh" under "RenderExt" (0x270 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "skinCluster" at +0xf8 (kind 0xc, flags 0x51); "baseRenderable" at +0x100 (kind 0xc, flags 0x0); "skinFlags" at +0x188 (kind 0x1, flags 0x0, on the table skinFlagsNames); "windEnabled" at +0x1a0 (kind 0x0, flags 0x0); "windAnimationEnabled" at +0x1a4 (kind 0x0, flags 0x0); "vertexBlurEnabled" at +0x198 (kind 0x0, flags 0x2); "viewDistanceScaleRefMax" at +0x1b0 (kind 0x7, flags 0x0); "windRecv" at +0x250 (kind 0xc, flags 0x2); "windRecvBoneName" at +0x258 (kind 0xa, flags 0x0); "windParams" at +0x260 (kind 0xc, flags 0x0); "morphRate" at +0x1a8 (kind 0x4, flags 0x0); "shadingProbeId" at +0x160 (kind 0x0, flags 0x3); then the registry's entry (0xe4d5ef) */
inline void registerSkinMesh()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5948f08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &skinFlagsTable = skinFlagsNames05948f18();
        if (skinFlagsTable.size() == 0) {
            skinFlagsTable.set(Name("SkinningCPU"), 0, 0, 0);
            skinFlagsTable.set(Name("ViewDistanceScale"), 1, 0, 0);
            skinFlagsTable.set(Name("AmbientLighting"), 2, 3, 0);
            skinFlagsTable.set(Name("RecalculateNormal"), 3, 0, 0);
        }
        field.set(0xc, 0x51, Name("skinCluster", false), skinClusterName(), 0xf8);
        fields.push(field);
        field.set(0xc, 0x0, Name("baseRenderable", false), renderExtName(), 0x100);
        fields.push(field);
        field.setNamed(0x1, 0x0, &skinFlagsTable, Name("skinFlags", false), 0x188);
        fields.push(field);
        field.set(0x0, 0x0, Name("windEnabled", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x0, 0x0, Name("windAnimationEnabled", false), noTypeName(), 0x1a4);
        fields.push(field);
        field.set(0x0, 0x2, Name("vertexBlurEnabled", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x7, 0x0, Name("viewDistanceScaleRefMax", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0xc, 0x2, Name("windRecv", false), windRecvExtName(), 0x250);
        fields.push(field);
        field.set(0xa, 0x0, Name("windRecvBoneName", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0xc, 0x0, Name("windParams", false), vertexClusterParamName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("morphRate", false), noTypeName(), 0x1a8);
        fields.push(field);
        field.set(0x0, 0x3, Name("shadingProbeId", false), noTypeName(), 0x160);
        fields.push(field);
        fields.lock.unlock();
        D_5948f08 = FUN_00cbb0e0(D_5945a38, skinMeshName(), renderExtName().index, 0x270, &fields,
                                 0x20, FUN_00d4d250, FUN_00d4d3a0, &D_17ac858, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DebugMeshDisp" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "category" at +0x24 (kind 0x1, flags 0x0, on the table categoryNames); "category_sub" at +0x28 (kind 0x1, flags 0x2); then the registry's entry (0xe4ddc5) */
inline void registerDebugMeshDisp()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59385b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &categoryTable = categoryNames059385c8();
        if (categoryTable.size() == 0) {
            categoryTable.set(Name("Default"), 0, 0, 0);
            categoryTable.set(Name("Sound"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &categoryTable, Name("category", false), 0x24);
        fields.push(field);
        field.set(0x1, 0x2, Name("category_sub", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59385b0 = FUN_00cbb0e0(D_5945a38, debugMeshDispName(), D_5949950[0].index, 0x30, &fields,
                                 0x100, FUN_00c250f0, FUN_00c25240, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DebugMesh" under "RenderExt" (0x100 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "id" at +0xf8 (kind 0x1, flags 0x3); then the registry's entry (0xe4e309) */
inline void registerDebugMesh()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59385b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x3, Name("id", false), noTypeName(), 0xf8);
        fields.push(field);
        fields.lock.unlock();
        D_59385b8 = FUN_00cbb0e0(D_5945a38, debugMeshName(), renderExtName().index, 0x100, &fields,
                                 0x100, FUN_00c25350, FUN_00c254d0, 0, 1);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderParamElem" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "SphereOccluderHalfHeight" at +0x24 (kind 0x4, flags 0x0); "SphereOccluderRadius" at +0x28 (kind 0x4, flags 0x0); "SphereOccluderRotation" at +0x30 (kind 0x7, flags 0x20); "SphereOccluderTranslation" at +0x40 (kind 0x7, flags 0x0); then the registry's entry (0xe4ec6d) */
inline void registerSphereOccluderParamElem()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949538) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("SphereOccluderHalfHeight", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("SphereOccluderRadius", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x20, Name("SphereOccluderRotation", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x0, Name("SphereOccluderTranslation", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5949538 = FUN_00cbb0e0(D_5945a38, sphereOccluderParamElemName(), D_5949950[0].index, 0x50,
                                 &fields, 0x100, FUN_00d637b0, FUN_00d63910, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderParam" under "SphereOccluderParamElem" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "paramName" at +0x50 (kind 0xa, flags 0x0); then the registry's entry (0xe4f1b9) */
inline void registerSphereOccluderParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949540) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5949540 =
            FUN_00cbb0e0(D_5945a38, sphereOccluderParamName(), sphereOccluderParamElemName().index,
                         0x60, &fields, 0x100, FUN_00d63920, FUN_00d63a90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderBoneParamElem" under "SphereOccluderParamElem" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "boneName" at +0x50 (kind 0xa, flags 0x0); then the registry's entry (0xe4f6f9) */
inline void registerSphereOccluderBoneParamElem()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949548) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("boneName", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5949548 = FUN_00cbb0e0(D_5945a38, sphereOccluderBoneParamElemName(),
                                 sphereOccluderParamElemName().index, 0x60, &fields, 0x100,
                                 FUN_00d63aa0, FUN_00d63c10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderBoneParam" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "paramName" at +0x24 (kind 0xa, flags 0x0); "elems" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe4fd5d) */
inline void registerSphereOccluderBoneParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949550) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xc, 0x10000, Name("elems", false), sphereOccluderBoneParamElemName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5949550 = FUN_00cbb0e0(D_5945a38, sphereOccluderBoneParamName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00d63c20, FUN_00d63da0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderParamSet" under "Entity" (0x250 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "animName" at +0x238 (kind 0xa, flags 0x0); "params" at +0x240 (kind 0xc, flags 0x0); then the registry's entry (0xe50423) */
inline void registerSphereOccluderParamSet()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949558) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("animName", false), noTypeName(), 0x238);
        fields.push(field);
        field.set(0xc, 0x0, Name("params", false), objectArrayName(), 0x240);
        fields.push(field);
        fields.lock.unlock();
        D_5949558 = FUN_00cbb0e0(D_5945a38, sphereOccluderParamSetName(), entityName().index, 0x250,
                                 &fields, 0x100, FUN_00d63db0, FUN_00d63f00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SphereOccluderExt" under "EntityExt" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sphereOccluderParams" at +0x38 (kind 0xc, flags 0x12); "sphereOccluderParamName" at +0x34 (kind 0xa, flags 0x0); "objectIndex" at +0x40 (kind 0x0, flags 0x0); "cmd" at +0x44 (kind 0x0, flags 0x2, on the table cmdNames); then the registry's entry (0xe51067) */
inline void registerSphereOccluderExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949560) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x12, Name("sphereOccluderParams", false), objectArrayName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("sphereOccluderParamName", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x0, 0x0, Name("objectIndex", false), noTypeName(), 0x40);
        fields.push(field);
        Object016c73a8 &cmdTable = cmdNames059495c0();
        if (cmdTable.size() == 0) {
            cmdTable.add(Name("Empty"), 0);
            cmdTable.add(Name("ReloadFile"), 1);
            cmdTable.add(Name("SaveFile"), 2);
            cmdTable.add(Name("Update"), 3);
        }
        field.setNamed(0x0, 0x2, &cmdTable, Name("cmd", false), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_5949560 = FUN_00cbb0e0(D_5945a38, sphereOccluderExtName(), entityExtName().index, 0x60,
                                 &fields, 0x100, FUN_00d64040, FUN_00d641d0, &D_17ac860, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoundBuffer" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "data" at +0x28 (kind 0xb, flags 0x1); then the registry's entry (0xe51993) */
inline void registerSoundBuffer()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949078) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xb, 0x1, Name("data", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5949078 = FUN_00cbb0e0(D_5945a38, soundBufferName(), D_5949950[0].index, 0x58, &fields,
                                 0x100, FUN_00d56990, FUN_00d56b00, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Sound" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sbuf" at +0x38 (kind 0xc, flags 0x1); "streamResource" at +0x40 (kind 0xa, flags 0x1); then the registry's entry (0xe51ffd) */
inline void registerSound()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5949080) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x1, Name("sbuf", false), soundBufferName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x1, Name("streamResource", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5949080 = FUN_00cbb0e0(D_5945a38, soundName(), D_5949950[0].index, 0x50, &fields, 0x100,
                                 FUN_00d56b10, FUN_00d56c60, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoundContext" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sbuf" at +0x38 (kind 0xc, flags 0x1); "premixing" at +0x40 (kind 0xa, flags 0x0); "mastering" at +0x44 (kind 0xa, flags 0x0); "isActive" at +0x48 (kind 0x0, flags 0x0); then the registry's entry (0xe52979) */
inline void registerSoundContext()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8db98) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x1, Name("sbuf", false), soundBufferName(), 0x38);
        fields.push(field);
        field.set(0xa, 0x0, Name("premixing", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x0, Name("mastering", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x0, Name("isActive", false), noTypeName(), 0x48);
        fields.push(field);
        fields.lock.unlock();
        D_5a8db98 = FUN_00cbb0e0(D_5945a38, soundContextName(), D_5949950[0].index, 0x58, &fields,
                                 0x100, FUN_00e97800, FUN_00e97950, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoundParam" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "pname" at +0x28 (kind 0xa, flags 0x0); "pvalue" at +0x2c (kind 0x4, flags 0x0); "pstring" at +0x30 (kind 0xa, flags 0x0); "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe535cd) */
inline void registerSoundParam()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59490a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("pname", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("pvalue", false), noTypeName(), 0x2c, 1);
        fields.push(field);
        field.set(0xa, 0x0, Name("pstring", false), noTypeName(), 0x30);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames059490c0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Axis_X"), 0, 0, 0);
            flagsTable.set(Name("Axis_Y"), 1, 0, 0);
            flagsTable.set(Name("Axis_Z"), 2, 0, 0);
            flagsTable.set(Name("Axis_WORLD"), 3, 0, 0);
            flagsTable.set(Name("No_Calc"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_59490a8 = FUN_00cbb0e0(D_5945a38, soundParamName(), D_5949950[0].index, 0x38, &fields,
                                 0x100, FUN_00d57060, FUN_00d571c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "ConfigData" and "RenderSettings" and "ObjectArrayBase" and "ObjectArray" and "ReferenceArray" and "Task" and "TaskManager" and "EntityExt" and "BoundingBoxCalculator" and "InstanceCtx" and "SceneRoot" and "Projector" and "Camera" and "ForceEmitter" and "CameraController" and "RenderBatch" and "ShadingGroup" and "RenderShape" and "RenderResource" and "RenderViewport" and "Texture" and "TextureArray" and "GeometryBuffer" and "InstanceBuffer" and "InstanceBuffer2" and "StreamBuffer" and "ShadowGeometry" and "ActionHandler" and "EventHandlerExt" and "Decal" and "DecalGroup" and "Instance" and "InstanceGroup" and "InstancePatchExt" and "SkinningSettings" and "LightingSettings" and "CommonShaderSettings" and "CascadeSettings" and "LightProbe" and "IndirectVolume" and "LightVolumeExt" and "BoundingVolume" and "OccluderVolume" and "FogVolume" and "Portal" and "EffectRenderer" and "SHBlend" and "SHGrid" and "SwingCommonParam" and "SwingExt" and "SwingBuffer" and "GrassType" and "FurType" and "FurEffectBuffer" and "CloudEffect" and "ScreenEffect" and "UnderwaterPostEffect" and "MaterialTexture" and "Material" and "MaterialDesc" and "MaterialCompositeLayer" and "MaterialComposite" and "ExtraMaterialData" and "ParticleMaterialDefinition" and "MaterialDefinitionLayer" and "CustomShaderParam" and "CustomShaderTexture" and "CustomShader" and "CustomShaderLibrary" and "World" and "Mesh" and "Model" and "Bone" and "Skeleton" and "SkeletonDataBind" and "SkinCluster" and "RdNode" and "Ragdoll" and "FacialWeightMap" and "SkinMesh" and "DebugMeshDisp" and "DebugMesh" and "SphereOccluderParamElem" and "SphereOccluderParam" and "SphereOccluderBoneParamElem" and "SphereOccluderBoneParam" and "SphereOccluderParamSet" and "SphereOccluderExt" and "SoundBuffer" and "Sound" and "SoundContext" and "SoundParam", in this order */
// NONMATCHING: 10817/57329 in a mini of 198 units (round 2084C, e10c; 272777 bytes for 273081; c1f3b0 not
// defined): 71 of the 84 registration segments equal; the other 13 (from 0xe1bb9b, 0xe21712, 0xe2851b,
// 0xe30b6b, 0xe31dab, 0xe3ad96, 0xe3f6bb, 0xe4018b, 0xe4156b, 0xe446eb, 0xe47fa2, 0xe487db, 0xe4a10b) are
// 16 to 48 bytes short: the three-set class (round 2072C), the Name assignments keeping the old index after
// the lock inc where the base reloads it (`cmp [rbp-0xac], ebx` at 0xe1be0c).
void FUN_00e10cd0()
{
    registerConfigData();
    registerRenderSettings();
    registerObjectArrayBase();
    registerObjectArray();
    registerReferenceArray();
    registerTask();
    registerTaskManager();
    FUN_00c52960();
    registerEntityExt();
    registerBoundingBoxCalculator();
    registerInstanceCtx();
    registerSceneRoot();
    registerProjector();
    registerCamera();
    registerForceEmitter();
    registerCameraController();
    registerRenderBatch();
    registerShadingGroup();
    registerRenderShape();
    registerRenderResource();
    registerRenderViewport();
    registerTexture();
    registerTextureArray();
    registerGeometryBuffer();
    registerInstanceBuffer();
    registerInstanceBuffer2();
    registerStreamBuffer();
    registerShadowGeometry();
    registerActionHandler();
    registerEventHandlerExt();
    registerDecal();
    registerDecalGroup();
    registerInstance();
    registerInstanceGroup();
    registerInstancePatchExt();
    FUN_00c5a380();
    FUN_00d00e40();
    FUN_00d52460();
    registerSkinningSettings();
    registerLightingSettings();
    registerCommonShaderSettings();
    FUN_00c2f210(0, 0, 0x100);
    registerCascadeSettings();
    FUN_00c7aee0();
    registerLightProbe();
    registerIndirectVolume();
    registerLightVolumeExt();
    registerBoundingVolume();
    registerOccluderVolume();
    registerFogVolume();
    registerPortal();
    registerEffectRenderer();
    registerSHBlend();
    registerSHGrid();
    FUN_00d76a10(0, 0, 0x100);
    FUN_00d76fb0(0, 0, 0x100);
    FUN_00d781a0(0, 0, 0x100);
    FUN_00d7cdd0(0, 0, 0x100);
    FUN_00d70d10(0, 0, 0x100);
    FUN_00d74760(0, 0, 0x100);
    FUN_00d7a090(0, 0, 0x100);
    FUN_00d7b980(0, 0, 0x100);
    registerSwingCommonParam();
    registerSwingExt();
    registerSwingBuffer();
    registerGrassType();
    registerFurType();
    FUN_00d7f5b0();
    registerFurEffectBuffer();
    FUN_00c2a990(0, 0, 0x100);
    FUN_00e53e00();
    registerCloudEffect();
    FUN_00e58dd0(0, 0, 0x100);
    registerScreenEffect();
    registerUnderwaterPostEffect();
    registerMaterialTexture();
    registerMaterial();
    registerMaterialDesc();
    registerMaterialCompositeLayer();
    registerMaterialComposite();
    FUN_00c93c40();
    registerExtraMaterialData();
    registerParticleMaterialDefinition();
    registerMaterialDefinitionLayer();
    registerCustomShaderParam();
    registerCustomShaderTexture();
    registerCustomShader();
    registerCustomShaderLibrary();
    registerWorld();
    registerMesh();
    registerModel();
    registerBone();
    registerSkeleton();
    registerSkeletonDataBind();
    registerSkinCluster();
    registerRdNode();
    registerRagdoll();
    registerFacialWeightMap();
    FUN_00d1ffc0();
    registerSkinMesh();
    FUN_00c21190(0, 0, 0x100);
    registerDebugMeshDisp();
    registerDebugMesh();
    registerSphereOccluderParamElem();
    registerSphereOccluderParam();
    registerSphereOccluderBoneParamElem();
    registerSphereOccluderBoneParam();
    registerSphereOccluderParamSet();
    registerSphereOccluderExt();
    FUN_00cbf840();
    FUN_00ca4420();
    FUN_00ceb0b0(0, 0, 0x800);
    FUN_00cebf60(0, 0, 0x400);
    FUN_00cf2ea0(0, 0, 0x400);
    FUN_00cd7680(0, 0, 0x100);
    FUN_00ccb200(0, 0, 0x100);
    FUN_00e8efc0(0, 0, 0x100);
    FUN_00cef4c0(0, 0, 0x100);
    FUN_00cd5ca0(0, 0, 0x100);
    FUN_00cd66d0(0, 0, 0x100);
    FUN_00ceeba0(0, 0, 0x100);
    FUN_00ced910(0, 0, 0x100);
    FUN_00ce9810(0, 0, 0x100);
    FUN_00cea8c0(0, 0, 0x100);
    FUN_00cd0750(0, 0, 0x100);
    FUN_00cd1390(0, 0, 0x100);
    FUN_00cd1910(0, 0, 0x100);
    FUN_00cd2510(0, 0, 0x100);
    FUN_00cd2de0(0, 0, 0x100);
    FUN_00ccdee0(0, 0, 0x100);
    FUN_00ccee50(0, 0, 0x100);
    FUN_00ccf5d0(0, 0, 0x100);
    FUN_00ccffd0(0, 0, 0x100);
    FUN_00ccdac0(0, 0, 0x100);
    FUN_00cd54f0(0, 0, 0x100);
    FUN_00e90550(0, 0, 0x100);
    FUN_00e90e90(0, 0, 0x100);
    FUN_00e92100(0, 0, 0x100);
    FUN_00cd3b40(0, 0, 0x100);
    FUN_00e93480(0, 0, 0x100);
    FUN_00e93be0(0, 0, 0x100);
    FUN_00ccbc40(0, 0, 0x100);
    FUN_00cccd40(0, 0, 0x100);
    FUN_00cfb350(0, 0, 0x100);
    FUN_00cee470(0, 0, 0x100);
    FUN_00cf5df0(0, 0, 0x100);
    FUN_00cf67f0(0, 0, 0x100);
    FUN_00cfe520(0, 0, 0x100);
    FUN_00cf8500(0, 0, 0x100);
    FUN_00cf8d10(0, 0, 0x100);
    FUN_00cfa050(0, 0, 0x100);
    FUN_00cfa910(0, 0, 0x100);
    FUN_00cfbc40(0, 0, 0x100);
    FUN_00cfc5d0(0, 0, 0x100);
    FUN_00cf9690(0, 0, 0x100);
    FUN_00cf0010(0, 0, 0x100);
    FUN_00e03660();
    FUN_00be6470(0, 0, 0x100);
    FUN_00be8ef0(0, 0, 0x100);
    FUN_00bdbb50(0, 0, 0x100);
    FUN_00be1050(0, 0, 0x100);
    FUN_00be42d0(0, 0, 0x100);
    FUN_00be4d30(0, 0, 0x100);
    FUN_00be58a0(0, 0, 0x100);
    FUN_00bdc120(0, 0, 0x100);
    FUN_00bdd2f0(0, 0, 0x100);
    FUN_00dfdaf0(0, 0, 0x100);
    FUN_00bde850(0, 0, 0x100);
    FUN_00bf0510(0, 0, 0x100);
    FUN_00bf1e30(0, 0, 0x100);
    FUN_00bf7f50(0, 0, 0x100);
    FUN_00bf5f90(0, 0, 0x100);
    FUN_00bea510(0, 0, 0x100);
    FUN_00e01820(0, 0, 0x100);
    FUN_00e01d40(0, 0, 0x100);
    FUN_00e029f0(0, 0, 0x100);
    FUN_00dff610(0, 0, 0x100);
    FUN_00bedcb0(0, 0, 0x400);
    FUN_00befa80(0, 0, 0x100);
    FUN_00dfe9a0(0, 0, 0x100);
    FUN_00bf9780(0, 0, 0x100);
    FUN_00bfaa60(0, 0, 0x100);
    FUN_00bfb3e0(0, 0, 0x100);
    FUN_00bfbd60(0, 0, 0x100);
    FUN_00bfc6e0(0, 0, 0x100);
    FUN_00bfd060(0, 0, 0x100);
    FUN_00bfd9e0(0, 0, 0x100);
    FUN_00bfe2a0(0, 0, 0x100);
    FUN_00d15970();
    FUN_00e5fd10();
    registerSoundBuffer();
    registerSound();
    registerSoundContext();
    registerSoundParam();
    FUN_00d57330();
    FUN_00d5d260();
    FUN_00c15920(0, 0, 0x100);
}
