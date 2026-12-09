#include "types.h"

extern void Ov010_UnpackSnapshot(u16 *src);

void Save_UnpackSnapshotThunk(u16 *src) {
    Ov010_UnpackSnapshot(src);
}
