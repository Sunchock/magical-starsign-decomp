#include "nns_res.h"
#include "types.h"

extern char data_02060e48[];
extern char data_02060e50[];
extern char data_02060e58[];
extern char data_02060e60[];
extern char data_02060e68[];
extern char data_02060e70[];

extern BOOL func_0200c720(ResTableObj *obj, const void *src);
extern BOOL func_0200c73c(ResTableObj *obj, const void *src);
extern BOOL func_0200c754(ResTableObj *obj, const void *src);
extern BOOL func_0200c770(ResTableObj *obj, const void *src);
extern BOOL func_0200c788(ResTableObj *obj, const void *src);

/* Reverse emission order for mwccarm 1.2/sp4 */

BOOL NnsObj_LoadFromReader(ResTableObj *obj, ResReaderBase *src) {
    ResReaderBase reader;
    void *chunk;

    func_0200c7a4(obj);
    func_0200c514(&reader);
    if (func_0200c4a8(&reader, src) != TRUE || func_0200c440(&reader, data_02060e48) != TRUE) {
        func_0200c504(&reader);
        return FALSE;
    }

    chunk = func_0200c300(&reader, data_02060e50);
    if (func_0200c788(obj, chunk) == TRUE) {
        chunk = func_0200c300(&reader, data_02060e58);
        if (func_0200c770(obj, chunk) != TRUE) {
            func_0200c504(&reader);
            return FALSE;
        }
    }

    chunk = func_0200c300(&reader, data_02060e60);
    if (func_0200c754(obj, chunk) == TRUE) {
        chunk = func_0200c300(&reader, data_02060e68);
        if (func_0200c73c(obj, chunk) != TRUE) {
            func_0200c504(&reader);
            return FALSE;
        }
    }

    chunk = func_0200c300(&reader, data_02060e70);
    if (func_0200c720(obj, chunk) != TRUE) {
        func_0200c504(&reader);
        return FALSE;
    }

    func_0200c504(&reader);
    return TRUE;
}
