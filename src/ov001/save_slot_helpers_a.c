#include "types.h"

extern void Ov010_PackSnapshot(u16 *dst);
extern void Ov010_CopyDualBuffers(u8 *dst);

/* Reverse emission order for mwccarm 1.2/sp4 */

void Save_PackSnapshotThunk(u16 *dst) {
    Ov010_PackSnapshot(dst);
}

void Save_CopyDualBuffersThunk(u8 *dst) {
    Ov010_CopyDualBuffers(dst);
}
