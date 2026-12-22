/*
 * Hunger & Thirst - unit hooks.
 *
 * Eating and drinking are credited through the aura apply hook so the manager
 * can restore satiety/hydration without the module inspecting spells itself.
 * The module no longer causes damage or death, so it needs no death hook.
 *
 * Released under the MIT license; see LICENSE.
 */

#include "HungerThirst.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldSession.h"

namespace HungerThirst
{
namespace
{
// Playerbot sessions are headless: their auras must not feed the gauges.
bool IsHeadless(Player* player)
{
    WorldSession* session = player->GetSession();
    return session && session->IsHeadless();
}

class HungerThirst_UnitScript : public UnitScript
{
public:
    HungerThirst_UnitScript() : UnitScript("HungerThirst_UnitScript", true,
        {
            UNITHOOK_ON_AURA_APPLY
        })
    {
    }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit->IsPlayer())
            return;

        Player* player = unit->ToPlayer();
        if (!IsHeadless(player))
            CreditConsumable(player, aura);
    }
};
}

void AddHungerThirstUnitScript()
{
    new HungerThirst_UnitScript();
}
}
