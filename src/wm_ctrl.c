#include "types.h"

typedef struct WmCommState2 {
    u32 state;
    u32 timer;
} WmCommState2;

extern WmCommState2 data_021531ac;

/* Reverse emission order for mwccarm 1.2/sp4 */

void func_02006b98(void) {
}

void func_02006b78(u32 state) {
    if (data_021531ac.state != state) {
        data_021531ac.state = state;
        data_021531ac.timer = 0;
    }
}
