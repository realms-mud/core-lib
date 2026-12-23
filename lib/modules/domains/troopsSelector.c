//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Main Menu";
    Type = "Troop Management";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("domain");
    if (Service)
    {
        Data = Service->getTroopsMenu(User, Location);
    }
    if (!mappingp(Data) || !sizeof(Data))
    {
        Data = ([]);
        Description = "No troops are registered to this holding.";
    }
    else
    {
        Description = "Select a unit to inspect its posting.";
    }
    Data[to_string(sizeof(Data) + 1)] = ([
        "name": "Exit Troop Management Menu",
        "type": "exit",
        "description": "This option lets you exit the troop management menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = 1;
    object service = getService("domain");
    mapping holdings = ([]);

    if (User && member(Data, selection))
    {
        holdings = User->getDomainHoldingsForService();
        string type = Data[selection]["type"];
        string unitId = Data[selection]["unit id"];

        if (type == "unit")
        {
            tell_object(User,
                format(Data[selection]["description"], 78));
            ret = -1;
        }
        else if (type == "provider-warning")
        {
            tell_object(User,
                format(Data[selection]["description"], 78));
            ret = -1;
        }
        else if (type == "muster")
        {
            string deploymentId = sprintf("expedition:%s:%s:%d:%d",
                Location, unitId, time(), random(1000000));
            if (User->musterDomainUnit(Location, unitId, deploymentId))
            {
                tell_object(User, sprintf(
                    "%s is mustered for an expedition.\n",
                    Data[selection]["name"]));
            }
            else
            {
                tell_object(User, "That unit can no longer be mustered.\n");
            }
            ret = -1;
        }
        else if (type == "station-unit")
        {
            mapping station = Data[selection]["station"];
            if (service->stationDomainUnitForPlayer(User, Location, unitId,
                station))
            {
                tell_object(User, sprintf("%s is now stationed at %s.\n",
                    Data[selection]["name"], station["section"]));
            }
            else
            {
                tell_object(User, "That station is no longer available "
                    "for this unit.\n");
            }
            ret = -1;
        }
        else if (type == "assign-equipment-facility-staff")
        {
            if (service->assignDomainTroopEquipmentFacilityWorkerForPlayer(
                User, Location, Data[selection]["facility reference"],
                Data[selection]["roster id"]))
            {
                tell_object(User, "The qualified worker is assigned to "
                    "that equipment facility.\n");
            }
            else
            {
                tell_object(User, "That worker or equipment facility is no "
                    "longer eligible for assignment.\n");
            }
            ret = -1;
        }
        else if (type == "release-equipment-facility-staff")
        {
            if (service->releaseDomainTroopEquipmentFacilityWorkerForPlayer(
                User, Location, Data[selection]["facility reference"],
                Data[selection]["roster id"]))
            {
                tell_object(User, "The worker is released from that "
                    "equipment facility.\n");
            }
            else
            {
                tell_object(User, "That equipment facility assignment "
                    "could not be released.\n");
            }
            ret = -1;
        }
        else if (type == "equip-unit-material")
        {
            string material = Data[selection]["material"];
            if (service->equipDomainUnitForPlayer(User, Location, unitId,
                material))
            {
                tell_object(User, sprintf("%s now has the %s equipment "
                    "loadout per soldier.\n", Data[selection]["name"],
                    material));
            }
            else
            {
                tell_object(User, "That loadout requires completed, "
                    "operational weaponsmith and armorer facilities, "
                    "qualified staff assigned to those facilities, and "
                    "enough storehouse materials.\n");
            }
            ret = -1;
        }
        else if (type == "campaign")
        {
            tell_object(User,
                format(Data[selection]["description"], 78));
            ret = -1;
        }
        else if (type == "campaign-start")
        {
            string campaignId = sprintf("npc:%s:%d:%d", Location,
                time(), random(1000000000));
            if (service->startNpcDomainCampaign(
                User->getDomainUnitRosterForService(Location), campaignId,
                0, User, Location))
            {
                tell_object(User, "NPC campaign started. Commit an order "
                    "for each mustered unit.\n");
            }
            else
            {
                tell_object(User, "A campaign cannot start until at least "
                    "one stationed unit is available.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-order")
        {
            mapping campaign = User->getActiveDomainCampaign(Location);
            int orderCommitted =
                mappingp(campaign) &&
                campaign["target"] == "raider-frontier" ?
                service->commitPlayerNpcEnclaveCampaignOrder(User,
                    holdings, Location,
                    Data[selection]["campaign"], unitId,
                    Data[selection]["order"],
                    User->getDomainUnitRosterForService(Location)) :
                service->commitNpcDomainCampaignOrder(
                    User->getDomainUnitRosterForService(Location),
                    Data[selection]["campaign"], unitId,
                    Data[selection]["order"], User, Location);
            if (orderCommitted)
            {
                tell_object(User, sprintf("%s order committed.\n",
                    capitalize(Data[selection]["order"])));
            }
            else
            {
                tell_object(User, "That campaign order is no longer "
                    "available.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-enclave-start")
        {
            string campaignId = sprintf("enclave:%s:%d:%d",
                lower_case(User->RealName()), time(), random(1000000000));
            if (service->startPlayerNpcEnclaveCampaign(User, holdings,
                Location, unitId, campaignId,
                User->getDomainUnitRosterForService(Location)))
            {
                tell_object(User, sprintf("Campaign started against %s. "
                    "Commit an order for each mustered unit.\n",
                    Data[selection]["target name"]));
            }
            else
            {
                tell_object(User, "That enclave or force is no longer "
                    "eligible for a campaign.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-resolve")
        {
            mapping campaign = User->getActiveDomainCampaign(Location);
            mapping result =
                mappingp(campaign) &&
                campaign["target"] == "raider-frontier" ?
                service->resolvePlayerNpcEnclaveCampaign(User, holdings,
                    Location, Data[selection]["campaign"],
                    User->getDomainUnitRosterForService(Location)) :
                service->resolveNpcDomainCampaignRound(
                    User->getDomainUnitRosterForService(Location),
                    Data[selection]["campaign"],
                    Data[selection]["round id"], 0, User, Location);
            if (mappingp(result))
            {
                int enemyCasualties = intp(result["enemy casualties"]) ?
                    result["enemy casualties"] : 0;
                int friendlyCasualties =
                    mappingp(result["casualties"]) ?
                    sizeof(result["casualties"]) : 0;
                int retreated = pointerp(result["retreated units"]) ?
                    sizeof(result["retreated units"]) : 0;
                tell_object(User, sprintf("Campaign resolved: %s\n"
                    "Enemy casualties: %d; friendly casualties: %d; "
                    "withdrawn: %d unit(s).\n", result["objective"],
                    enemyCasualties, friendlyCasualties, retreated));
            }
            else
            {
                tell_object(User, "The campaign round is not ready to "
                    "resolve.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-start")
        {
            string campaignId = sprintf("warfare:%s:%d:%d",
                lower_case(User->RealName()), time(), random(1000000000));
            if (service->startPlayerDomainCampaign(User, holdings, Location,
                Data[selection]["defender holding"], unitId, campaignId,
                Data[selection]["target edge"]))
            {
                tell_object(User, sprintf("Campaign %s created against "
                    "%s. The selected unit has left its home defense. "
                    "Commit an assault or withdrawal order before "
                    "resolution.\n",
                    campaignId, Data[selection]["defender holding"]));
            }
            else
            {
                tell_object(User, "That campaign target or force is no "
                    "longer eligible.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-propose")
        {
            object defender = service->findOnlineDomainCampaignOwner(
                Data[selection]["defender owner"]);
            string campaignId = sprintf("pvp:%s:%d:%d",
                lower_case(User->RealName()), time(), random(1000000000));
            if (objectp(defender) &&
                service->proposePlayerDomainCampaign(User, defender,
                    Location, Data[selection]["defender holding"], unitId,
                    campaignId, Data[selection]["target edge"]))
            {
                tell_object(User, sprintf("Campaign proposal %s was sent "
                    "to %s. Both owners must be eligible, and the "
                    "defender must accept before forces are committed.\n",
                    campaignId, capitalize(defender->RealName())));
            }
            else
            {
                tell_object(User, "That owner or mapped target is no "
                    "longer eligible for a campaign proposal.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-accept")
        {
            if (service->acceptPlayerDomainCampaign(User, Location,
                Data[selection]["campaign"], unitId))
            {
                tell_object(User, "Campaign accepted. Both forces are "
                    "reserved for the 24-hour conflict window.\n");
            }
            else
            {
                tell_object(User, "That proposal or defending force is "
                    "no longer eligible.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-decline")
        {
            if (service->declinePlayerDomainCampaign(User, Location,
                Data[selection]["campaign"]))
            {
                tell_object(User, "Campaign proposal declined.\n");
            }
            else
            {
                tell_object(User, "That proposal is no longer available.\n");
            }
            ret = -1;
        }
        else if (type == "pvp-campaign-order")
        {
            if (service->commitConsentingDomainCampaignOrder(User,
                Location, Data[selection]["campaign"],
                Data[selection]["role"], Data[selection]["order"],
                Data[selection]["round id"]))
            {
                tell_object(User, "Campaign order committed.\n");
            }
            else
            {
                tell_object(User, "That campaign order is no longer "
                    "available.\n");
            }
            ret = -1;
        }
        else if (type == "pvp-campaign-resolve")
        {
            mapping result =
                service->resolveConsentingPlayerDomainCampaign(User,
                    Location, Data[selection]["campaign"],
                    Data[selection]["round id"]);
            if (mappingp(result))
            {
                tell_object(User, sprintf("Campaign resolved: %s "
                    "Attacker casualties: %d; defender casualties: %d; "
                    "mapped edge changed: %s.\n",
                    result["objective"],
                    result["attacker casualties"]
                        [result["attacker unit id"]],
                    result["defender casualties"]
                        [result["defender unit id"]],
                    result["breach"] ? "yes" : "no"));
            }
            else
            {
                tell_object(User, "The campaign is not ready to resolve "
                    "or its persisted result could not be applied.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-order")
        {
            if (service->commitPlayerDomainCampaignOrder(User, holdings,
                Location, Data[selection]["campaign"],
                Data[selection]["order"], Data[selection]["round id"]))
            {
                tell_object(User, sprintf("The %s order was committed. "
                    "Resolve the campaign from the attacking holding.\n",
                    Data[selection]["order"]));
            }
            else
            {
                tell_object(User, "That campaign order is no longer "
                    "available.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-defense-order")
        {
            if (service->commitPlayerDomainCampaignDefenseOrder(User,
                holdings, Location, Data[selection]["campaign"],
                Data[selection]["order"], Data[selection]["round id"]))
            {
                tell_object(User, "The defensive hold order was committed. "
                    "The campaign can now resolve from the attacker "
                    "holding.\n");
            }
            else
            {
                tell_object(User, "That defensive order is no longer "
                    "available.\n");
            }
            ret = -1;
        }
        else if (type == "campaign-domain-resolve")
        {
            mapping result = service->resolvePlayerDomainCampaign(User,
                holdings, Location, Data[selection]["campaign"],
                Data[selection]["round id"]);
            if (mappingp(result))
            {
                mapping attackerLosses = result["attacker casualties"];
                mapping defenderLosses = result["defender casualties"];
                int attackerCasualties = 0;
                int defenderCasualties = 0;
                int campaignComplete =
                    !member(result, "campaign complete") ||
                    result["campaign complete"];
                if (mappingp(attackerLosses))
                {
                    foreach (string attackerUnit in m_indices(
                        attackerLosses))
                    {
                        attackerCasualties +=
                            attackerLosses[attackerUnit];
                    }
                }
                if (mappingp(defenderLosses))
                {
                    foreach (string defenderUnit in m_indices(
                        defenderLosses))
                    {
                        defenderCasualties +=
                            defenderLosses[defenderUnit];
                    }
                }
                tell_object(User, sprintf("Round %d: %s %s "
                    "Attacker casualties: %d; "
                    "defender casualties: %d; breach: %s.\n",
                    to_int(result["round"]), result["objective"],
                    campaignComplete ? "Campaign ended." :
                        "The campaign continues.",
                    attackerCasualties,
                    defenderCasualties, result["breach"] ? "yes" : "no"));
            }
            else
            {
                tell_object(User, "The campaign outcome could not be "
                    "applied safely.\n");
            }
            ret = -1;
        }
        else if (type == "assign-unit-commander")
        {
            if (service->assignDomainUnitCommanderForPlayer(User, Location,
                unitId, Data[selection]["roster id"]))
            {
                tell_object(User, "Commander assigned to the unit.\n");
            }
            else
            {
                tell_object(User, "That commander is no longer available "
                    "for this unit.\n");
            }
            ret = -1;
        }
        else if (type == "release-unit-commander")
        {
            if (service->assignDomainUnitCommanderForPlayer(User, Location,
                unitId, 0))
            {
                tell_object(User, "The unit's commander was released.\n");
            }
            else
            {
                tell_object(User, "The unit's commander could not be "
                    "released.\n");
            }
            ret = -1;
        }
        else if (type == "recall")
        {
            if (User->recallDomainUnit(Location, unitId,
                Data[selection]["deployment"]))
            {
                tell_object(User, sprintf("%s has returned to its station.\n",
                    Data[selection]["name"]));
            }
            else
            {
                tell_object(User, "That unit cannot be recalled right now; "
                    "its return station may be full or unavailable, or the "
                    "holding may be locked. It remains deployed.\n");
            }
            ret = -1;
        }

        if (ret == -1 && type != "unit")
        {
            setUpUserForSelection();
            tell_object(User, displayMessage());
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (User)
    {
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}
