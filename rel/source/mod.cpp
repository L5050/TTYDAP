#include "errorHandling.h"
#include "mod.h"
#include "hard_mode.h"
#include "tracker.h"
#include "patch.h"
#include "relmgr.h"
#include "visibility.h"
#include "ttyd/dispdrv.h"
#include "ttyd/memory.h"
#include "ttyd/battle_information.h"

#include <gc/os.h>
#include <cstdio>
#include <cstring>

namespace mod
{
    KEEP_VAR Mod *gMod = nullptr;
    KEEP_VAR void (*mPFN_marioStMain_trampoline)() = nullptr;
    void (*g_BattleInit_trampoline)(FbatBattleInformation * info);

    void BattleInit_hook(FbatBattleInformation * fbat_info)
    {
      int32_t numEnemies = fbat_info->pNpcBattleInfo->pConfiguration->num_enemies;

      for (int32_t i = 0; i < numEnemies; i++)
      {
        switch (fbat_info->pNpcBattleInfo->pConfiguration->enemy_data[i].unit_kind_params->unit_type)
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