#include "nns_res.h"
#include "types.h"

extern char data_02060e0c[];
extern char data_02060e14[];

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL NnsRes_LoadFromFile(ResLzBuf *res, ResReaderBase *path) {
    ResReaderBase reader;

    func_0200c590(res, 1);
    func_0200c514(&reader);
    if (func_0200c4a8(&reader, path) == TRUE) {
        if (func_0200c440(&reader, data_02060e0c) != TRUE) {
            func_0200c504(&reader);
            return FALSE;
        }
        {
            void *val = func_0200c300(&reader, data_02060e14);
            if (func_0200c544(res, val) == TRUE) {
                func_0200c504(&reader);
                return TRUE;
            }
        }
    }
    func_0200c504(&reader);
    return FALSE;
}
