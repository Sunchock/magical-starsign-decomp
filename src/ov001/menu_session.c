#include "types.h"

extern void func_ov001_021a5998(void);
extern void Menu_UpdateMainBg0Text(void);
extern void Menu_DispatchSubScreenState(void);
extern void Menu_DispatchMainScreenState(void);
extern void Menu_UpdateMainAltText(void);
extern void Menu_UpdateMainBg1AltText(void);
extern void func_ov001_021af7c4(void);
extern void func_ov001_021af6e8(void);
extern void func_ov001_02198ce0(void);
extern void func_ov001_0219801c(void);
extern void func_ov001_02197fa0(void);
extern void func_ov001_02199484(void);
extern void func_ov001_02197908(void);
extern void func_ov001_02197be4(void);
extern void func_ov001_021976a4(void);
extern void func_ov001_02197f5c(void);
extern void func_020029fc(void);
extern void func_020029d4(void);

void Menu_RunSession(void) {
    func_ov001_021a5998();
    Menu_UpdateMainBg0Text();
    Menu_DispatchSubScreenState();
    Menu_DispatchMainScreenState();
    Menu_UpdateMainAltText();
    Menu_UpdateMainBg1AltText();
    func_ov001_021af7c4();
    func_ov001_021af6e8();
    func_ov001_02198ce0();
    func_ov001_0219801c();
    func_ov001_02197fa0();
    func_ov001_02199484();
    func_ov001_02197908();
    func_ov001_02197be4();
    func_ov001_021976a4();
    func_ov001_02197f5c();
    func_020029fc();
    func_020029d4();
}
