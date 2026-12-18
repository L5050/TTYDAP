#pragma once

#include <cstdint>
#include <ttyd/npcdrv.h>


namespace ttyd::battle_information {

extern "C" {
    
void BattleInformationSetDropMaterial(FbatBattleInformation* fbat_info);
int32_t BattleInformationGetResult(FbatBattleInformation* fbat_info);
// BattleInformationSetResult
// BattleInfomationSetBattleSetupInfo
// BattleInformationInit
void BattleInformationSetFirstAttack(FbatBattleInformation * fbat_info, uint32_t firstAttack);
// BattleInformationSetParty
// BattleInformationSetMode

}

}