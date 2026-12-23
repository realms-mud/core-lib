//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";
virtual inherit "/lib/services/domains/sub-services/administration-menu.c";
virtual inherit "/lib/services/domains/sub-services/build-component-menu.c";
virtual inherit "/lib/services/domains/sub-services/building-menu.c";
virtual inherit "/lib/services/domains/sub-services/execute-build.c";
virtual inherit "/lib/services/domains/sub-services/henchman.c";
virtual inherit "/lib/services/domains/sub-services/hiring-menu.c";
virtual inherit "/lib/services/domains/sub-services/holdings-menu.c";
virtual inherit "/lib/services/domains/sub-services/section-menu.c";
virtual inherit "/lib/services/domains/sub-services/task-menu.c";
virtual inherit "/lib/services/domains/sub-services/top-level-menu.c";
virtual inherit "/lib/services/domains/sub-services/troops-menu.c";
virtual inherit "/lib/services/domains/sub-services/troop-equipment.c";
virtual inherit "/lib/services/domains/sub-services/units.c";
virtual inherit "/lib/services/domains/sub-services/unit-provider-grants.c";
virtual inherit "/lib/services/domains/sub-services/fixed-emplacement-crew.c";
virtual inherit "/lib/services/domains/sub-services/station-projections.c";
virtual inherit "/lib/services/domains/sub-services/structural-integrity.c";
virtual inherit "/lib/services/domains/sub-services/unit-campaigns.c";
virtual inherit "/lib/services/domains/sub-services/unit-commanders.c";
virtual inherit "/lib/services/domains/sub-services/unit-combat-bonuses.c";
virtual inherit "/lib/services/domains/sub-services/npc-campaigns.c";
virtual inherit "/lib/services/domains/sub-services/campaigns.c";
virtual inherit "/lib/services/domains/sub-services/resource-sites.c";
virtual inherit "/lib/services/domains/sub-services/domain-storehouse.c";
virtual inherit "/lib/services/domains/sub-services/workers-menu.c";

#include "/lib/services/domains/buildings.h"

/////////////////////////////////////////////////////////////////////////////
public nomask int getDomainStorageCapacity(string floorplan)
{
    int ret = 0;
    mapping blueprint = stringp(floorplan) &&
        member(BuildingBlueprints, floorplan) ?
        BuildingBlueprints[floorplan] : ([]);
    mapping effects = mappingp(blueprint["effects"]) ?
        blueprint["effects"] : ([]);
    string effect = floorplan == "lumber yard" ?
        "wood storage" : "material storage";
    mapping storage = mappingp(effects[effect]) ?
        effects[effect] : ([]);

    if (intp(storage["capacity"]) && storage["capacity"] > 0)
    {
        ret = storage["capacity"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerHolding(object player, string location)
{
    mapping ret = 0;
    int isAvailable = member(Locations, location);

    if (isAvailable && member(Locations[location], "required quest"))
    {
        string quest = Locations[location]["required quest"];
        string requiredState = Locations[location]["required quest state"];
        isAvailable = objectp(player) &&
            stringp(quest) && stringp(requiredState) &&
            function_exists("questState", player);

        if (isAvailable)
        {
            isAvailable = player->questState(quest) == requiredState;
        }
    }

    if (isAvailable)
    {
        ret = Locations[location] + ([]);
        ret["upgrades"] = ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getAuthoredHolding(string location)
{
    mapping ret = 0;

    if (member(AuthoredHoldings, location))
    {
        ret = AuthoredHoldings[location] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getLocationDisplayName(string location)
{
    string ret = 0;

    if (member(Locations, location))
    {
        ret = Locations[location]["name"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getFeatureDescription(string element)
{
    string ret = 0;

    if (member(CastleComponents, element))
    {
        ret = CastleComponents[element]["feature description"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validBuildings(mixed buildings)
{
    int ret = 0;

    string *buildingList = ({});
    if (stringp(buildings))
    {
        buildingList += ({ buildings });
    }
    else if(pointerp(buildings) && sizeof(buildings) &&
        stringp(buildings[0]))
    {
        buildingList += buildings;
    }

    if (sizeof(buildingList))
    {
        ret = 1;

        string *blueprints = m_indices(BuildingBlueprints);
        foreach(string building in buildingList)
        {
            ret &&= (member(blueprints, building) > -1);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validBuildingEffects(mapping effects)
{
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validTroopEffects(mapping effects)
{
    return 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getDomainFacilityActionDurationBonusForPlayer(
    object player, string action)
{
    int ret = 0;
    mapping effects = mappingp(BuildingBlueprints["workshop"]["effects"]) ?
        BuildingBlueprints["workshop"]["effects"] : ([]);
    mapping definition = mappingp(effects["craft siege equipment"]) ?
        effects["craft siege equipment"] : ([]);
    mapping holdings = objectp(player) &&
        function_exists("getDomainHoldingsForService", player) ?
        player->getDomainHoldingsForService() : ([]);

    if (stringp(action) && action == definition["action"] &&
        intp(definition["duration bonus"]) &&
        definition["duration bonus"] > 0 && mappingp(holdings))
    {
        foreach (string location, mapping holding in holdings)
        {
            mapping upgrades = mappingp(holding) &&
                mappingp(holding["upgrades"]) ?
                holding["upgrades"] : ([]);
            foreach (string element, mapping upgrade in upgrades)
            {
                mapping sections =
                    mappingp(upgrade) &&
                    mappingp(upgrade["selected sections"]) ?
                    upgrade["selected sections"] : ([]);
                if (mappingp(upgrade) &&
                    intp(upgrade["construction completion"]) &&
                    upgrade["construction completion"] <= time() &&
                    (!member(upgrade, "condition") ||
                        (intp(upgrade["condition"]) &&
                            upgrade["condition"] > 0 &&
                            upgrade["condition"] <= 100)))
                {
                    foreach (string section, mapping selection in sections)
                    {
                        if (mappingp(selection) &&
                            selection["selection"] == "workshop")
                        {
                            ret = definition["duration bonus"];
                        }
                    }
                }
            }
        }
    }
    return ret;
}
