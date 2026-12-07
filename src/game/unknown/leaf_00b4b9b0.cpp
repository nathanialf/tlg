/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b64f8.h"

/* derived names: the names of the four thresholds (the speed's and the
 * angular speed's, to release and to play) */
extern const char D_15ad8ff[20];
extern const char D_15ad913[24];
extern const char D_15ad92b[17];
extern const char D_15ad93c[21];

/* derived names: slot 14 of Object016b64f8 (its pointer at 0x16b6578): for
 * each of the four named values of the array at +0xa0 (each name a static
 * of the function made on its first use), the first element of that name:
 * a speed below a release threshold takes the state at +0x19c from 2 to 3
 * (+0xd0 set to 2) or from 0 to 1 (+0xd0 set to 4); a speed at a play
 * threshold takes it from 1 to 2 (+0xd0 set to 5) */
void FUN_00b4b9b0(Object016b64f8 *self, const Motion00b4b9b0 *motion) /* derived name */
{
    for (unsigned i = 0; i < self->arrayA0.size(); ++i) {
        ElementA0016ba7f8 *element = self->arrayA0.at(i).get();
        static const Name D_5833c38(D_15ad8ff, false);
        if (element->name == D_5833c38) {
            if (motion->velocity < self->arrayA0.at(i).get()->value) {
                if (self->state19c == 0) {
                    self->unknownD0 = 4;
                    self->state19c = 1;
                } else if (self->state19c == 2) {
                    self->unknownD0 = 2;
                    self->state19c = 3;
                }
            }
            break;
        }
    }
    for (unsigned i = 0; i < self->arrayA0.size(); ++i) {
        ElementA0016ba7f8 *element = self->arrayA0.at(i).get();
        static const Name D_5833c48(D_15ad913, false);
        if (element->name == D_5833c48) {
            if (motion->angularVelocity < self->arrayA0.at(i).get()->value) {
                if (self->state19c == 0) {
                    self->unknownD0 = 4;
                    self->state19c = 1;
                } else if (self->state19c == 2) {
                    self->unknownD0 = 2;
                    self->state19c = 3;
                }
            }
            break;
        }
    }
    for (unsigned i = 0; i < self->arrayA0.size(); ++i) {
        ElementA0016ba7f8 *element = self->arrayA0.at(i).get();
        static const Name D_5833c58(D_15ad92b, false);
        if (element->name == D_5833c58) {
            if (self->state19c == 1 && motion->velocity >= self->arrayA0.at(i).get()->value) {
                self->unknownD0 = 5;
                self->state19c = 2;
            }
            break;
        }
    }
    for (unsigned i = 0; i < self->arrayA0.size(); ++i) {
        ElementA0016ba7f8 *element = self->arrayA0.at(i).get();
        static const Name D_5833c68(D_15ad93c, false);
        if (element->name == D_5833c68) {
            if (self->state19c == 1 &&
                motion->angularVelocity >= self->arrayA0.at(i).get()->value) {
                self->unknownD0 = 5;
                self->state19c = 2;
            }
            break;
        }
    }
}
