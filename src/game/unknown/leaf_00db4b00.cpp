/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"

// NONMATCHING: the walks of the log's events keep a second copy of the event for the compare with the next
// free one (the da4250/db4280 walk class, `xor eax, eax` beside the two zeros of the last chunk's arm) and the
// registers follow (3000 bytes against 2959 at stage 1)
/* derived name: closes the log on top of the recorder's stack: with a log
 * below it, its events are appended to that one (which then waits for one
 * event more unless the last appended closes a level, 0x80); with none,
 * its events are passed on to the listener, each by its kind with the
 * arguments it was recorded with, while the listener reads from the
 * recorder's replaying source (the event at +0x58); the log is then
 * destroyed and popped */
void FUN_00db4b00(Object016bb578 *self) /* derived name */
{
    EventLog016bb578 *log = self->logs.top;
    if (self->logs.count >= 2) {
        EventLog016bb578 &below = self->logs.at(self->logs.count - 2);
        if (log->events.top) {
            ChunkStack<Event016bb0c0, 32>::Chunk *chunk = log->events.first;
            for (Event016bb0c0 *e = chunk->start; e;) {
                below.events.push(*e);
                if (e == chunk->start + 31) {
                    chunk = chunk->next;
                    e = chunk ? chunk->start : 0;
                } else
                    ++e;
                if (e == log->events.free) {
                    e = 0;
                    chunk = 0;
                }
            }
        }
        if (below.events.top->kind != 0x80)
            ++below.pending;
    } else {
        self->listener->setSource(&self->replaySource);
        if (log->events.top) {
            ChunkStack<Event016bb0c0, 32>::Chunk *chunk = log->events.first;
            for (Event016bb0c0 *e = chunk->start; e;) {
                self->replaying = e;
                Listener016bb0c0 *listener = self->listener;
                switch (e->kind) {
                case 0:
                    listener->event0();
                    break;
                case 1:
                    listener->event1();
                    break;
                case 2:
                    listener->event2(e->value.arguments[0]);
                    break;
                case 3:
                    listener->event3();
                    break;
                case 4:
                    listener->event4();
                    break;
                case 5:
                    listener->event5();
                    break;
                case 6:
                    listener->event6();
                    break;
                case 7:
                    listener->event7();
                    break;
                case 8:
                    listener->event8();
                    break;
                case 9:
                    listener->event9();
                    break;
                case 10:
                    listener->event10();
                    break;
                case 11:
                    listener->event11();
                    break;
                case 12:
                    listener->event12();
                    break;
                case 13:
                    listener->event13();
                    break;
                case 14:
                    listener->event14();
                    break;
                case 15:
                    listener->event15();
                    break;
                case 16:
                    listener->event16();
                    break;
                case 17:
                    listener->event17();
                    break;
                case 18:
                    listener->event18();
                    break;
                case 19:
                    listener->event19();
                    break;
                case 20:
                    listener->event20();
                    break;
                case 21:
                    listener->event21();
                    break;
                case 22:
                    listener->event22();
                    break;
                case 23:
                    listener->event23(e->value.arguments[0]);
                    break;
                case 24:
                    listener->event24();
                    break;
                case 25:
                    listener->event25(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 26:
                    listener->event26();
                    break;
                case 27:
                    listener->event27();
                    break;
                case 28:
                    listener->event28();
                    break;
                case 29:
                    listener->event29();
                    break;
                case 30:
                    listener->event30();
                    break;
                case 31:
                    listener->event31();
                    break;
                case 32:
                    listener->event32();
                    break;
                case 33:
                    listener->event33();
                    break;
                case 34:
                    listener->event34();
                    break;
                case 35:
                    listener->event35();
                    break;
                case 36:
                    listener->event36();
                    break;
                case 37:
                    listener->event37(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 38:
                    listener->event38();
                    break;
                case 39:
                    listener->event39(e->value.arguments[0]);
                    break;
                case 40:
                    listener->event40();
                    break;
                case 41:
                    listener->event41();
                    break;
                case 42:
                    listener->event42();
                    break;
                case 43:
                    listener->event43();
                    break;
                case 44:
                    listener->event44();
                    break;
                case 45:
                    listener->event45();
                    break;
                case 46:
                    listener->event46();
                    break;
                case 47:
                    listener->event47(e->value.arguments[0]);
                    break;
                case 48:
                    listener->event48(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 49:
                    listener->event49(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 50:
                    listener->event50(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 51:
                    listener->event51();
                    break;
                case 52:
                    listener->event52();
                    break;
                case 53:
                    listener->event53(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 54:
                    listener->event54();
                    break;
                case 55:
                    listener->event55();
                    break;
                case 56:
                    listener->event56();
                    break;
                case 57:
                    listener->event57();
                    break;
                case 58:
                    listener->event58();
                    break;
                case 59:
                    listener->event59();
                    break;
                case 60:
                    listener->event60(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 61:
                    listener->event61();
                    break;
                case 62:
                    listener->event62();
                    break;
                case 63:
                    listener->event63();
                    break;
                case 64:
                    listener->event64(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 65:
                    listener->event65();
                    break;
                case 66:
                    listener->event66(e->value.arguments[0]);
                    break;
                case 67:
                    listener->event67();
                    break;
                case 68:
                    listener->event68();
                    break;
                case 69:
                    listener->event69();
                    break;
                case 70:
                    listener->event70(e->value.arguments[0]);
                    break;
                case 71:
                    listener->event71();
                    break;
                case 72:
                    listener->event72();
                    break;
                case 73:
                    listener->event73();
                    break;
                case 74:
                    listener->event74(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 75:
                    listener->event75();
                    break;
                case 76:
                    listener->event76(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 77:
                    listener->event77();
                    break;
                case 78:
                    listener->event78();
                    break;
                case 79:
                    listener->event79();
                    break;
                case 80:
                    listener->event80(e->value.arguments[0]);
                    break;
                case 81:
                    listener->event81();
                    break;
                case 82:
                    listener->event82();
                    break;
                case 83:
                    listener->event83(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 84:
                    listener->event84();
                    break;
                case 85:
                    listener->event85();
                    break;
                case 86:
                    listener->event86(e->value.arguments[0], e->value.arguments[1]);
                    break;
                case 87:
                    listener->event87();
                    break;
                case 88:
                    listener->event88();
                    break;
                case 89:
                    listener->event89();
                    break;
                case 90:
                    listener->event90();
                    break;
                case 91:
                    listener->event91();
                    break;
                case 92:
                    listener->event92();
                    break;
                case 93:
                    listener->event93();
                    break;
                case 94:
                    listener->event94();
                    break;
                case 95:
                    listener->event95();
                    break;
                case 96:
                    listener->event96(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 97:
                    listener->event97();
                    break;
                case 98:
                    listener->event98();
                    break;
                case 99:
                    listener->event99();
                    break;
                case 100:
                    listener->event100(*reinterpret_cast<float *>(e->value.arguments));
                    break;
                case 101:
                    listener->event101(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 102:
                    listener->event102(*reinterpret_cast<u64 *>(e->value.arguments),
                                       e->value.arguments[2]);
                    break;
                case 103:
                    listener->event103();
                    break;
                case 104:
                    listener->event104();
                    break;
                case 105:
                    listener->event105();
                    break;
                case 106:
                    listener->event106();
                    break;
                case 107:
                    listener->event107();
                    break;
                case 108:
                    listener->event108();
                    break;
                case 109:
                    listener->event109();
                    break;
                case 110:
                    listener->event110();
                    break;
                case 111:
                    listener->event111(e->value.arguments[0]);
                    break;
                case 112:
                    listener->event112(e->value.arguments[0]);
                    break;
                case 113:
                    listener->event113(e->value.arguments[0]);
                    break;
                case 114:
                    listener->event114(e->value.arguments[0]);
                    break;
                case 115:
                    listener->event115();
                    break;
                case 116:
                    listener->event116();
                    break;
                case 117:
                    listener->event117();
                    break;
                case 118:
                    listener->event118();
                    break;
                case 119:
                    listener->event119();
                    break;
                case 120:
                    listener->event120(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 121:
                    listener->event121(e->value.arguments[0]);
                    break;
                case 122:
                    listener->event122(e->value.arguments[0]);
                    break;
                case 123:
                    listener->event123();
                    break;
                case 124:
                    listener->event124();
                    break;
                case 125:
                    listener->event125();
                    break;
                case 126:
                    listener->event126(e->value.arguments[0]);
                    break;
                case 127:
                    listener->event127();
                    break;
                case 128:
                    listener->event128();
                    break;
                case 129:
                    listener->event129();
                    break;
                case 130:
                    listener->event130();
                    break;
                case 131:
                    listener->event131();
                    break;
                case 132:
                    listener->event132();
                    break;
                case 133:
                    listener->event133();
                    break;
                case 134:
                    listener->event134(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 135:
                    listener->event135();
                    break;
                case 136:
                    listener->event136(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 137:
                    listener->event137(*reinterpret_cast<u64 *>(e->value.arguments),
                                       *reinterpret_cast<u64 *>(e->value.arguments + 2));
                    break;
                case 138:
                    listener->event138();
                    break;
                case 139:
                    listener->event139(*reinterpret_cast<u64 *>(e->value.arguments));
                    break;
                case 140:
                    listener->event140();
                    break;
                case 141:
                    listener->event141(*reinterpret_cast<u64 *>(e->value.arguments),
                                       *reinterpret_cast<u64 *>(e->value.arguments + 2));
                    break;
                case 142:
                    listener->event142(*reinterpret_cast<u64 *>(e->value.arguments),
                                       *reinterpret_cast<u64 *>(e->value.arguments + 2));
                    break;
                case 143:
                    listener->event143(*reinterpret_cast<u64 *>(e->value.arguments),
                                       *reinterpret_cast<u64 *>(e->value.arguments + 2));
                    break;
                case 144:
                    listener->event144(*reinterpret_cast<u64 *>(e->value.arguments),
                                       *reinterpret_cast<u64 *>(e->value.arguments + 2));
                    break;
                }
                if (e == chunk->start + 31) {
                    chunk = chunk->next;
                    e = chunk ? chunk->start : 0;
                } else
                    ++e;
                if (e == log->events.free) {
                    e = 0;
                    chunk = 0;
                }
            }
        }
        self->listener->setSource(self->source);
    }
    self->logs.destroyTop();
}
