#include "errorHandling.h"
#include "mod.h"
#include "hard_mode.h"
#include "tracker.h"
#include "patch.h"
#include "relmgr.h"
#include "visibility.h"
#include "ttyd/dispdrv.h"
#include "ttyd/mariost.h"
#include "ttyd/memory.h"
#include "ttyd/swdrv.h"
#include "ttyd/battle_database_common.h"
#include "ttyd/battle_information.h"

#include <gc/os.h>
#include <cstdio>
#include <cstring>

namespace mod
{
    KEEP_VAR Mod *gMod = nullptr;
    KEEP_VAR void (*mPFN_marioStMain_trampoline)() = nullptr;
    void (*g_BattleInit_trampoline)(FbatBattleInformation * info);
    BattleUnitKind *pit_floor_9_kinds[5];
    BattleUnitKind *pit_floor_19_kinds[5];
    BattleUnitKind *pit_floor_29_kinds[5];
    BattleUnitKind *pit_floor_39_kinds[5];
    BattleUnitKind *pit_floor_49_kinds[5];
    BattleUnitKind *pit_floor_59_kinds[5];
    BattleUnitKind *pit_floor_69_kinds[5];
    BattleUnitKind *pit_floor_79_kinds[5];
    BattleUnitKind *pit_floor_85_kinds[5];

    void BattleInit_hook(FbatBattleInformation * fbat_info)
    {
      ttyd::battle_database_common::BattleGroupSetup * setup = fbat_info->pNpcBattleInfo->pConfiguration;
      if (strstr(_globalWorkPtr->currentMapName, "jon") != 0)
      {
        switch (ttyd::swdrv::swByteGet(1321))
        {
        case 0: //testing
           pit_floor_85_kinds[0] = GetUnitKindById(BattleUnitType::BOWSER_CH_8);
           pit_floor_85_kinds[1] = GetUnitKindById(BattleUnitType::KAMMY_KOOPA);
           setup->num_enemies = 2;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_85_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_85_kinds[i];
            //setup->enemy_data[i].position.x += 50;
           }
           break;
        case 8:
           setup->num_enemies = 4;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            pit_floor_9_kinds[i] = GetUnitKindById(BattleUnitType::LORD_CRUMP_PROLOGUE);
            fbat_info->pNpcBattleInfo->wHeldItems[i] = 299;
            setup->enemy_data[i].unit_kind_params = pit_floor_9_kinds[i];
           }
          break;
        case 18:
           pit_floor_19_kinds[0] = GetUnitKindById(BattleUnitType::VIVIAN_CH_2);
           //pit_floor_19_kinds[1] = GetUnitKindById(BattleUnitType::MARILYN_CH_2);
           //pit_floor_19_kinds[2] = GetUnitKindById(BattleUnitType::BELDAM_CH_2);
           setup->num_enemies = 1;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_19_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_19_kinds[i];
           }
           break;
        case 28:
           pit_floor_29_kinds[0] = GetUnitKindById(BattleUnitType::BOWSER_CH_3);
           pit_floor_29_kinds[1] = GetUnitKindById(BattleUnitType::HOOKTAIL);
           setup->num_enemies = 2;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_29_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_29_kinds[i];
           }
           break;
        case 38:
           pit_floor_39_kinds[0] = GetUnitKindById(BattleUnitType::DOOPLISS_CH_4_FIGHT_1);
           pit_floor_39_kinds[1] = GetUnitKindById(BattleUnitType::ATOMIC_BOO);
           pit_floor_39_kinds[2] = GetUnitKindById(BattleUnitType::AMAZY_DAYZEE);
           setup->num_enemies = 3;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_39_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_39_kinds[i];
           }
           break;
        case 48:
           pit_floor_49_kinds[0] = GetUnitKindById(BattleUnitType::CORTEZ);
           setup->num_enemies = 1;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_49_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_49_kinds[i];
           }
           break;
        case 58:
           pit_floor_59_kinds[0] = GetUnitKindById(BattleUnitType::GUS);
           pit_floor_59_kinds[1] = GetUnitKindById(BattleUnitType::SMORG);
           setup->num_enemies = 2;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_59_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_59_kinds[i];
           }
           break;
        case 68:
           pit_floor_69_kinds[0] = GetUnitKindById(BattleUnitType::MAGNUS_2_0);
           setup->num_enemies = 1;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_69_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_69_kinds[i];
           }
           break;
        case 78:
           pit_floor_79_kinds[1] = GetUnitKindById(BattleUnitType::BONETAIL);
           pit_floor_79_kinds[0] = GetUnitKindById(BattleUnitType::GLOOMTAIL);
           setup->enemy_data[0].position.z -= 20;
           setup->enemy_data[0].position.x -= 50;
           setup->num_enemies = 2;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_79_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_79_kinds[i];
           }
           break;
        case 84:
           pit_floor_85_kinds[0] = GetUnitKindById(BattleUnitType::DOOPLISS_CH_8);
           setup->num_enemies = 1;
           for (int32_t i = 0; i < setup->num_enemies; i++)
           {
            setup->enemy_data[i].position.y = GetEnemyYPosition(pit_floor_85_kinds[i]->unit_type);
            setup->enemy_data[i].unit_kind_params = pit_floor_85_kinds[i];
            //setup->enemy_data[i].position.x += 50;
           }
           break;
        
        default:
          break;
        }
      }
      int32_t numEnemies = setup->num_enemies;

      for (int32_t i = 0; i < numEnemies; i++)
      {
        switch (setup->enemy_data[i].unit_kind_params->unit_type)
          {
          case BattleUnitType::ATOMIC_BOO:
          case BattleUnitType::BLOOPER:
          case BattleUnitType::GOLD_FUZZY:
          case BattleUnitType::HOOKTAIL:
          case BattleUnitType::BELDAM_CH_2:
          case BattleUnitType::BELDAM_CH_8:
          case BattleUnitType::MARILYN_CH_2:
          case BattleUnitType::MARILYN_CH_8:
          case BattleUnitType::MAGNUS:
          case BattleUnitType::BOWSER_CH_3:
          case BattleUnitType::RAWK_HAWK:
          case BattleUnitType::MACHO_GRUBBA:
          case BattleUnitType::DOOPLISS_CH_4_FIGHT_1:
          case BattleUnitType::DOOPLISS_CH_4_FIGHT_2:
          case BattleUnitType::CORTEZ:
          case BattleUnitType::SMORG:
          case BattleUnitType::MAGNUS_2_0:
          case BattleUnitType::GLOOMTAIL:
          case BattleUnitType::GRODUS:
          case BattleUnitType::BOWSER_CH_8:
          case BattleUnitType::KAMMY_KOOPA:
          case BattleUnitType::SHADOW_QUEEN_PHASE_1:
          case BattleUnitType::SHADOW_QUEEN_PHASE_2:
          case BattleUnitType::BONETAIL:
            ttyd::battle_information::BattleInformationSetFirstAttack(fbat_info, 0);
            break;
          
          default:
            break;
          }
      }
      return g_BattleInit_trampoline(fbat_info);
    }

    void main()
    {
      relMgr.loadCustomRel("custom");
      relMgr.loadCustomRel("custom2"); // no-op if absent; links after custom so it can import it

      // Run the init rel to handle function hooks/patches/etc
      relMgr.runInitRel();
      mod::hard_mode_main();
      g_BattleInit_trampoline = patch::hookFunction(ttyd::battle::BattleInit, BattleInit_hook);
    }

    void exit() {}

    KEEP_FUNC void updateEarly()
    {
        // Check the game heaps for errors
        checkHeaps();

        gMod->owr_mod_.Update();

        tracker::trackerPanelOverlayTick();

        //if (multiplayerEnabled())
            //ghosts::UpdateAll();

        // Register draw command
        ttyd::dispdrv::dispEntry(ttyd::dispdrv::CameraId::kDebug3d, 1, 0.f, draw, nullptr);

        /*
        if (multiplayerEnabled())
        {
            ttyd::dispdrv::dispEntry(ttyd::dispdrv::CameraId::k3d, 1, 0.f, ghosts::DrawAll, nullptr);
            ttyd::dispdrv::dispEntry(ttyd::dispdrv::CameraId::kDebug3d, 1, 100.0f, ghosts::DrawNameTagsAll, nullptr);
            ttyd::dispdrv::dispEntry(ttyd::dispdrv::CameraId::kDebug3d, 1, 200.0f, ghosts::DrawLobbyHud, nullptr);
        }
        */

        // Call the original function
        mPFN_marioStMain_trampoline();
    }

    KEEP_FUNC void draw(ttyd::dispdrv::CameraId layerId, void *user)
    {
        (void)layerId;
        (void)user;

        // Draw any error messages that occured this frame
        drawErrorMessages();
    }
} // namespace mod