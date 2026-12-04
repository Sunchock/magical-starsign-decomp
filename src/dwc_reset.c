#include "types.h"
#include "wireless.h"

extern void func_0200be24(WxcBlockBuf *buf);
extern void func_0200be48(WxcWorkBuf *work);

/* Reverse emission order for mwccarm 1.2/sp4 */

void WxcProto_ResetWorkBuf(WxcWorkBuf *work) {
    func_0200be24(&work->buf0);
    func_0200be24(&work->buf1);
    func_0200be48(work);
    work->curIdx = 0xFFFE;
    work->unk_04 = 1;
    work->unk_08 = 0;
    work->unk_0c = 0;
    work->unk_10 = 0;
}
