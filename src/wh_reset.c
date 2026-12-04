#include "types.h"
#include "wireless.h"

extern void (*data_0218e154)(const char *, ...);
extern u32 data_0218e168;
extern u32 data_0218e178;
extern char data_02060998[];
extern char data_020609b4[];

extern void func_020076e8(void);
extern BOOL func_02008158(void);
extern BOOL func_02008194(void);
extern BOOL func_02008cf8(void);
extern BOOL func_02008d34(void);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Wh_Finalize(void) {
    if (data_0218e168 == 1) {
        if (data_0218e154 != NULL) {
            data_0218e154(data_02060998);
        }
        return;
    }

    if (data_0218e154 != NULL) {
        data_0218e154(data_020609b4, data_0218e168);
    }

    if (data_0218e168 != 6 && data_0218e168 != 5 && data_0218e168 != 4) {
        func_02009388(3);
        func_020076e8();
        return;
    }

    func_02009388(3);
    switch (data_0218e178) {
    case 3:
        if (!func_02008194()) {
            func_020076e8();
        }
        break;
    case 1:
    case 5:
        if (!func_02008158()) {
            func_020076e8();
        }
        break;
    case 2:
        if (!func_02008d34()) {
            func_020076e8();
        }
        break;
    case 0:
    case 4:
        if (!func_02008cf8()) {
            func_020076e8();
        }
        break;
    }
}
