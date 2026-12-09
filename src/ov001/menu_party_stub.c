#include "equip_stats.h"

extern void Menu_ComputeCurrentEquipBonuses(const Character *ch, EquipTargetStats *stats);

void Menu_ComputeCurrentEquipBonusesThunk(const Character *ch, EquipTargetStats *stats) {
    Menu_ComputeCurrentEquipBonuses(ch, stats);
}
