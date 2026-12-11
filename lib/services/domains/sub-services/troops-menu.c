//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping getTroopsMenu(object user, string location)
{
    mapping ret = ([]);
    if (objectp(user) && stringp(location) &&
        member(user->getPlayerHoldingLocations(), location) >= 0)
    {
        object campaignService = getService("domain");
        mapping roster = user->getDomainUnitRoster(location);
        mapping campaign = user->getActiveDomainCampaign(location);
        mapping domainCampaign = campaignService->getPlayerDomainCampaign(
            user, user->getDomainHoldingsForService(), location);
        string campaignId = mappingp(campaign) ? campaign["id"] : 0;
        int campaignActive = mappingp(campaign) &&
            campaign["status"] == "orders";
        int domainCampaignActive = mappingp(domainCampaign) &&
            (domainCampaign["status"] == "active" ||
                (domainCampaign["status"] == "completed" &&
                    !domainCampaign["effects applied"]));
        int domainCampaignAttacking = domainCampaignActive &&
            domainCampaign["campaign role"] == "attacker";
        int domainCampaignDefending = domainCampaignActive &&
            domainCampaign["campaign role"] == "defender";
        int counter = 1;

        if (domainCampaignAttacking)
        {
            ret[to_string(counter++)] = ([
                "name": domainCampaign["status"] == "active" ?
                    "Resolve same-player campaign" :
                    "Retry campaign outcome recovery",
                "type": "campaign-domain-resolve",
                "campaign": domainCampaign["id"],
                "description": sprintf("Attacker: %s; defender: %s.\n"
                    "Target edge: %s %s to %s.\n",
                    domainCampaign["attacker holding"],
                    domainCampaign["defender holding"],
                    domainCampaign["target edge"]["segment"],
                    domainCampaign["target edge"]["direction"],
                    domainCampaign["target edge"]["destination"]),
                "canShow": 1
            ]);
        }
        else if (domainCampaignDefending)
        {
            ret[to_string(counter++)] = ([
                "name": "Inspect incoming same-player campaign",
                "type": "campaign",
                "campaign": domainCampaign["id"],
                "description": sprintf("This holding is defending against "
                    "%s. Resolve the campaign from the attacker holding.\n",
                    domainCampaign["attacker holding"]),
                "canShow": 1
            ]);
        }

        if (campaignActive)
        {
            string campaignTarget =
                campaign["target"] == "raider-frontier" ?
                    "the Raider Frontier Enclave" : "the raider blockade";
            ret[to_string(counter++)] = ([
                "name": "Inspect current campaign",
                "type": "campaign",
                "campaign": campaignId,
                "description": sprintf(
                    "Round %d: %s. Orders committed: %d of %d.\n",
                    campaign["round"], campaign["objective"],
                    sizeof(campaign["orders"]),
                    sizeof(campaign["participating units"])),
                "target": campaignTarget,
                "canShow": 1
            ]);
        }
        else
        {
            if (mappingp(campaign) && campaign["status"] == "resolved")
            {
                ret[to_string(counter++)] = ([
                    "name": "Review last NPC campaign result",
                    "type": "campaign",
                    "campaign": campaignId,
                    "description": mappingp(campaign["result"]) ?
                        campaign["result"]["objective"] :
                        "The last campaign has no recorded result.",
                    "canShow": 1
                ]);
            }
        }

        if (mappingp(roster))
        {
            mapping providerIssues =
                user->getDomainUnitProviderGrantIssues(location);
            foreach (string constructionId, mapping issue
                in providerIssues)
            {
                mapping provider = issue["provider"];
                ret[to_string(counter++)] = ([
                    "name": sprintf("Unresolved troops: %s",
                        provider["blueprint"]),
                    "type": "provider-warning",
                    "description": sprintf("No troops were granted from %s "
                        "(%s). Unresolved catalog types: %s.\n",
                        provider["blueprint"], provider["section"],
                        implode(issue["unresolved types"], ", ")),
                    "canShow": 1
                ]);
            }

            string *unitIds = sort_array(m_indices(roster),
                (: $1 < $2 :));
            foreach (string unitId in unitIds)
            {
                mapping unit = roster[unitId];
                if (mappingp(unit) && stringp(unit["troop type"]))
                {
                    mapping blueprint =
                        member(TroopBlueprints, unit["troop type"]) &&
                        mappingp(TroopBlueprints[unit["troop type"]]) ?
                        TroopBlueprints[unit["troop type"]] : 0;
                    string troopName = mappingp(blueprint) ?
                        blueprint["name"] : unit["troop type"];
                    mapping provider = unit["home provider"];
                    mapping station = unit["station"];
                    string providerName = mappingp(provider) ?
                        sprintf("%s (%s)", provider["blueprint"],
                            provider["section"]) : "unknown";
                    string stationName = mappingp(station) ?
                        station["section"] : "unassigned";

                    ret[to_string(counter++)] = ([
                        "name": sprintf("%s (%d) - %s", troopName,
                            to_int(unit["strength"]), unit["status"]),
                        "type": "unit",
                        "unit id": unitId,
                        "description": sprintf(
                            "%s has strength %d and status %s.\n"
                            "Home provider: %s.\n"
                            "Current station: %s.\n",
                            troopName, to_int(unit["strength"]),
                            unit["status"], providerName, stationName),
                        "canShow": 1
                    ]);

                    if (campaignActive &&
                        member(campaign["participating units"], unitId) >=
                            0 &&
                        unit["status"] == "mustered")
                    {
                        if (member(campaign["orders"], unitId))
                        {
                            ret[to_string(counter++)] = ([
                                "name": sprintf("%s order committed: %s",
                                    troopName, campaign["orders"][unitId]),
                                "type": "campaign",
                                "campaign": campaignId,
                                "description": sprintf(
                                    "%s has committed a %s order for round "
                                    "%d.\n", troopName,
                                    campaign["orders"][unitId],
                                    campaign["round"]),
                                "canShow": 1
                            ]);
                        }
                        else
                        {
                            ret[to_string(counter++)] = ([
                                "name": sprintf("Commit attack order for %s",
                                    troopName),
                                "type": "campaign-order",
                                "campaign": campaignId,
                                "unit id": unitId,
                                "order": "attack",
                                "description": sprintf(
                                    "%s will attack the campaign target.\n",
                                    troopName),
                                "canShow": 1
                            ]);
                            ret[to_string(counter++)] = ([
                                "name": sprintf("Commit guard order for %s",
                                    troopName),
                                "type": "campaign-order",
                                "campaign": campaignId,
                                "unit id": unitId,
                                "order": "guard",
                                "description": sprintf(
                                    "%s will guard the campaign force.\n",
                                    troopName),
                                "canShow": 1
                            ]);
                            ret[to_string(counter++)] = ([
                                "name": sprintf("Commit retreat order for %s",
                                troopName),
                                "type": "campaign-order",
                                "campaign": campaignId,
                                "unit id": unitId,
                                "order": "retreat",
                                "description": sprintf("%s will withdraw from "
                                    "the campaign.\n", troopName),
                                "canShow": 1
                            ]);
                        }
                    }
                    else if (!campaignActive && !domainCampaignActive &&
                        unit["status"] == "stationed" &&
                        (!member(unit, "provider active") ||
                            unit["provider active"]))
                    {
                        ret[to_string(counter++)] = ([
                            "name": sprintf("Muster %s for an expedition",
                                troopName),
                            "type": "muster",
                            "unit id": unitId,
                            "description": sprintf(
                                "Deploy %s from %s.", troopName,
                                stationName),
                            "canShow": 1
                        ]);
                        mapping enclaveTarget =
                            campaignService->
                                getPlayerNpcEnclaveCampaignTarget(
                                    user->getDomainHoldingsForService(),
                                    location, unitId,
                                    user->getDomainUnitRosterForService(
                                        location));
                        if (mappingp(enclaveTarget))
                        {
                            ret[to_string(counter++)] = ([
                                "name": sprintf("Campaign against %s",
                                    enclaveTarget["display name"]),
                                "type": "campaign-enclave-start",
                                "unit id": unitId,
                                "target": enclaveTarget["target"],
                                "target name":
                                    enclaveTarget["display name"],
                                "description": sprintf(
                                    "%s: %d defenders remain. The authored "
                                    "map is %s.\n",
                                    enclaveTarget["display name"],
                                    enclaveTarget["defenders"],
                                    enclaveTarget["map description"]),
                                "canShow": 1
                            ]);
                        }
                        mapping campaignTargets =
                            campaignService->
                                getPlayerDomainCampaignTargets(user,
                                    user->getDomainHoldingsForService(),
                                    location, unitId);
                        foreach (string defenderLocation in m_indices(
                            campaignTargets))
                        {
                            mapping target =
                                campaignTargets[defenderLocation];
                            mapping edge = target["target edge"];
                            ret[to_string(counter++)] = ([
                                "name": sprintf("Assault %s at %s %s",
                                    defenderLocation, edge["segment"],
                                    edge["direction"]),
                                "type": "campaign-domain-start",
                                "unit id": unitId,
                                "defender holding": defenderLocation,
                                "target edge": edge,
                                "description": sprintf("Send %s against "
                                    "%s at mapped segment %s, %s edge.\n",
                                    troopName, defenderLocation,
                                    edge["segment"], edge["direction"]),
                                "canShow": 1
                            ]);
                        }
                    }
                    else if (!campaignActive && !domainCampaignActive &&
                        unit["status"] == "mustered" &&
                        stringp(unit["deployment"]))
                    {
                        ret[to_string(counter++)] = ([
                            "name": sprintf("Recall %s from expedition",
                                troopName),
                            "type": "recall",
                            "unit id": unitId,
                            "deployment": unit["deployment"],
                            "description": sprintf(
                                "Return %s to its home station.",
                                troopName),
                            "canShow": 1
                        ]);
                    }
                }
            }

            if (campaignActive &&
                sizeof(campaign["orders"]) ==
                    sizeof(campaign["participating units"]))
            {
                ret[to_string(counter++)] = ([
                    "name": "Resolve campaign round",
                    "type": "campaign-resolve",
                    "campaign": campaignId,
                    "round id": campaign["round id"],
                    "description": "Resolve the committed orders for this "
                        "campaign round against its current target.\n",
                    "canShow": 1
                ]);
            }
        }
    }
    return ret;
}
