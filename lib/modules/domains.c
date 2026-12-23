//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/core/thing.c";
#include "/lib/modules/secure/domains.h"

private nosave mapping domainRegions = ([]);
private nosave mapping domainRegionRevisions = ([]);

private nomask object findDomainEntryKey(string location,
    string ownerName)
{
    object ret = 0;
    object *items = deep_inventory(this_object());

    foreach (object item in items)
    {
        if (objectp(item) &&
            member(inherit_list(item), "/lib/items/domainEntryKey.c") >= 0 &&
            function_exists("domainEntryKeyHolding", item) &&
            item->domainEntryKeyHolding() == location &&
            (!stringp(ownerName) ||
                item->domainEntryKeyOwner() == ownerName))
        {
            ret = item;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void issueDomainEntryKey(string location)
{
    string ownerName = this_object()->RealName();
    if (location == "argalen keep" && stringp(ownerName) &&
        !objectp(findDomainEntryKey(location, ownerName)))
    {
        object key = clone_object("/lib/items/domainEntryKey.c");
        key->configureDomainEntryKey(ownerName, location);
        move_object(key, this_object());
    }
}

/////////////////////////////////////////////////////////////////////////////
protected object findOnlineDomainOwner(string ownerName)
{
    object ret = 0;
    if (stringp(ownerName))
    {
        foreach (object user in users())
        {
            if (objectp(user) && function_exists("RealName", user) &&
                user->RealName() == ownerName)
            {
                ret = user;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainCampaignLocksHolding(string location)
{
    return member(holdings, location) &&
        (stringp(holdings[location]["active domain campaign"]) ||
            stringp(holdings[location]["defending domain campaign"]) ||
            stringp(holdings[location]["active npc enclave campaign"]));
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainHoldingHasPendingProjects(string location)
{
    return member(holdings, location) &&
        mappingp(holdings[location]["pending projects"]) &&
        sizeof(holdings[location]["pending projects"]) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getPlayerHoldingLocations()
{
    return sort_array(m_indices(holdings), (: $1 > $2 :));
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUpgrades(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) && member(holdings[location], "upgrades"))
    {
        ret = holdings[location]["upgrades"] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string completedDomainStorageFloorplan(string location)
{
    string ret = 0;
    mapping holding = member(holdings, location) ?
        holdings[location] : 0;
    mapping upgrades = mappingp(holding) &&
        mappingp(holding["upgrades"]) ? holding["upgrades"] : ([]);

    foreach (string component, mapping project in upgrades)
    {
        if (mappingp(project) &&
            (component == "storage northwest castle building" ||
                project["name"] == "storage northwest castle building"))
        {
            mapping sections =
                mappingp(project["selected sections"]) ?
                    project["selected sections"] : ([]);
            mapping floorplan =
                mappingp(sections["storage floorplan"]) ?
                    sections["storage floorplan"] : ([]);
            string selection = floorplan["selection"];
            if (intp(project["construction completion"]) &&
                project["construction completion"] <= time() &&
                (!member(project, "condition") ||
                    (intp(project["condition"]) &&
                        project["condition"] > 0 &&
                        project["condition"] <= 100)) &&
                member(({ "warehouse", "lumber yard" }), selection) >= 0)
            {
                ret = selection;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasCompletedDomainStorageForService(string location)
{
    return stringp(completedDomainStorageFloorplan(location));
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getDomainStorageFloorplanForService(string location)
{
    return completedDomainStorageFloorplan(location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasCompletedDomainStorehouseForService(string location)
{
    return getDomainStorageFloorplanForService(location) == "warehouse";
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasDomainStorehouseLedger(string location)
{
    return member(holdings, location) &&
        mappingp(holdings[location]["storehouse"]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasDomainStorehouseLedgerForService(string location)
{
    int ret = program_name(previous_object()) ==
        "/lib/services/domainService.c" &&
        hasDomainStorehouseLedger(location);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainStorehouseForService(string location)
{
    mapping ret = ([]);
    if (program_name(previous_object()) == "/lib/services/domainService.c" &&
        (hasCompletedDomainStorageForService(location) ||
            hasDomainStorehouseLedger(location)) &&
        mappingp(holdings[location]["storehouse"]))
    {
        ret = copyDomainValue(holdings[location]["storehouse"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setDomainStorehouseInventoryForService(string location,
    mapping storehouse)
{
    int ret = 0;
    if (program_name(previous_object()) ==
        "/lib/services/domainService.c" &&
        (hasCompletedDomainStorageForService(location) ||
            hasDomainStorehouseLedger(location)) &&
        mappingp(storehouse))
    {
        if (sizeof(storehouse))
        {
            holdings[location]["storehouse"] =
                copyDomainValue(storehouse);
        }
        else
        {
            m_delete(holdings[location], "storehouse");
        }
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPendingDomainProjects(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) &&
        member(holdings[location], "pending projects") &&
        mappingp(holdings[location]["pending projects"]))
    {
        ret = copyDomainValue(holdings[location]["pending projects"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getDomainTopologyRevision(string location)
{
    int ret = 0;

    if (member(holdings, location) &&
        member(holdings[location], "topology revision"))
    {
        ret = holdings[location]["topology revision"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainCampaignDamagedEdges(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) &&
        mappingp(holdings[location]["campaign damaged edges"]))
    {
        ret = copyDomainValue(
            holdings[location]["campaign damaged edges"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainCampaignBreachedEdges(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) &&
        mappingp(holdings[location]["campaign breached edges"]))
    {
        ret = copyDomainValue(
            holdings[location]["campaign breached edges"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void persistDomainFacilityState()
{
    if (member(({ "/lib/realizations/player.c",
        "/lib/realizations/wizard.c" }), program_name(this_object())) > -1 &&
        function_exists("savePlayerDomains", this_object()) &&
        function_exists("Name", this_object()))
    {
        this_object()->savePlayerDomains(this_object()->Name(),
            sendDomains());
    }
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainFacilityWorkOrder(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) &&
        mappingp(holdings[location]["facility work orders"]) &&
        mappingp(holdings[location]["facility work orders"]
            ["mining company"]))
    {
        ret = copyDomainValue(holdings[location]
            ["facility work orders"]["mining company"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainResourceSiteWorkOrders(string location)
{
    mapping ret = ([]);

    if (member(holdings, location) &&
        mappingp(holdings[location]["resource site work orders"]))
    {
        ret = copyDomainValue(
            holdings[location]["resource site work orders"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainResourceSiteWorkOrder(string location,
    string siteIdentity)
{
    mapping ret = ([]);
    if (member(holdings, location) &&
        mappingp(holdings[location]["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]))
    {
        ret = copyDomainValue(holdings[location]
            ["resource site work orders"][siteIdentity]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping snapshotDomainDataForService()
{
    return sendDomains();
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainHoldingsForService()
{
    return holdings;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainHenchmenForService()
{
    return henchmen;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void persistDomainFacilityStateForService()
{
    persistDomainFacilityState();
}

/////////////////////////////////////////////////////////////////////////////
public nomask int persistDomainStockStateForService()
{
    int ret = 0;
    if (function_exists("savePlayerDomains", this_object()) &&
        function_exists("Name", this_object()))
    {
        mixed saveError = catch(this_object()->savePlayerDomains(
            this_object()->Name(), sendDomains()); nolog);
        ret = !saveError;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainFacilityStock(string location)
{
    mapping ret = ([]);
    mapping workOrder = getDomainFacilityWorkOrder(location);

    if (sizeof(workOrder))
    {
        ret = ([
            "product": workOrder["product"],
            "stock": workOrder["stock"],
            "capacity": workOrder["capacity"],
            "source remaining": workOrder["source remaining"],
            "source total": workOrder["source total"]
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
protected nomask int setDomainFacilityProductionTimeForTesting(
    string location, int timestamp)
{
    int ret = 0;

    if (member(holdings, location) &&
        mappingp(holdings[location]["facility work orders"]) &&
        mappingp(holdings[location]["facility work orders"]
            ["mining company"]))
    {
        holdings[location]["facility work orders"]["mining company"]
            ["last processed"] = timestamp;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int setDomainFacilityStockForTesting(string location,
    int quantity)
{
    int ret = 0;

    if (member(holdings, location) &&
        mappingp(holdings[location]["facility work orders"]) &&
        mappingp(holdings[location]["facility work orders"]
            ["mining company"]))
    {
        mapping workOrder = holdings[location]["facility work orders"]
            ["mining company"];
        if (intp(quantity) && quantity >= 0 &&
            quantity <= workOrder["capacity"])
        {
            workOrder["stock"] = quantity;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string getDomainType(string location)
{
    string ret = 0;
    if (member(holdings, location) && member(holdings[location], "type"))
    {
        ret = holdings[location]["type"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int seedDomainResourceSiteWorkOrderForTesting(
    string location, string siteIdentity, mapping workOrder)
{
    int ret = 0;
    if (member(holdings, location) && stringp(siteIdentity) &&
        sizeof(siteIdentity) && mappingp(workOrder))
    {
        if (!mappingp(holdings[location]["resource site work orders"]))
        {
            holdings[location]["resource site work orders"] = ([]);
        }
        holdings[location]["resource site work orders"][siteIdentity] =
            copyDomainValue(workOrder);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int setDomainResourceSiteProductionTimeForTesting(
    string location, string siteIdentity, int timestamp)
{
    int ret = 0;
    if (member(holdings, location) &&
        mappingp(holdings[location]["resource site work orders"]) &&
        mappingp(holdings[location]["resource site work orders"]
            [siteIdentity]))
    {
        holdings[location]["resource site work orders"][siteIdentity]
            ["last processed"] = timestamp;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int seedDomainUpgradeForTesting(string location,
    string element, string upgrade)
{
    int ret = 0;

    if (member(holdings, location))
    {
        if (!member(holdings[location], "upgrades") ||
            !mappingp(holdings[location]["upgrades"]))
        {
            holdings[location]["upgrades"] = ([]);
        }
        holdings[location]["upgrades"][element] = ([
            "name": upgrade,
            "construction started": time(),
            "construction duration": 0,
            "construction completion": time()
        ]);
        if (!member(holdings[location], "topology revision"))
        {
            holdings[location]["topology revision"] = 0;
        }
        holdings[location]["topology revision"] =
            to_int(holdings[location]["topology revision"]) + 1;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int seedDomainCampaignProviderForTesting(string location,
    string section, string blueprint)
{
    int ret = member(holdings, location) &&
        stringp(section) && stringp(blueprint) && sizeof(blueprint);

    if (ret)
    {
        if (!mappingp(holdings[location]["upgrades"]))
        {
            holdings[location]["upgrades"] = ([]);
        }
        holdings[location]["upgrades"][section] = ([
            "name": blueprint,
            "selected sections": ([ section: ([ "selection": blueprint ]) ])
        ]);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int makeDomainProjectDueForTesting(string location,
    string element)
{
    int ret = member(holdings, location) &&
        member(holdings[location], "pending projects") &&
        member(holdings[location]["pending projects"], element);

    if (ret)
    {
        mapping project =
            holdings[location]["pending projects"][element];
        project["construction completion"] = time() - 1;
        getService("domain")->reconcilePendingDomainProjects(
            this_object());
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping getOrCreateDomainUnitRoster(string location)
{
    mapping ret = 0;

    if (member(holdings, location))
    {
        object service = getService("domain");
        if (!mappingp(holdings[location]["unit roster"]))
        {
            holdings[location]["unit roster"] =
                service->createDomainUnitRoster();
        }
        ret = holdings[location]["unit roster"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitRoster(string location)
{
    mapping ret = ([]);
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster))
    {
        ret = service->getDomainUnitRoster(roster);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitRosterForService(string location)
{
    return getOrCreateDomainUnitRoster(location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainUnitProviderGrantIssues(string location)
{
    mapping ret = ([]);
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster))
    {
        ret = service->getDomainUnitProviderGrantIssues(roster);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getActiveDomainCampaign(string location)
{
    mapping ret = 0;
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster))
    {
        ret = service->getActiveDomainCampaign(roster);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addDomainUnit(string location, string unitId,
    string troopType, mapping provider, int strength)
{
    int ret = 0;
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster) &&
        !domainCampaignLocksHolding(location) &&
        service->isCommittedDomainUnitProvider(holdings, location, provider))
    {
        ret = service->addDomainUnit(roster, unitId, troopType, provider,
            strength);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int stationDomainUnit(string location, string unitId,
    mapping station)
{
    int ret = 0;
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (function_exists("canApplyResearchBonus", this_object()) &&
        call_other(this_object(), "canApplyResearchBonus",
            requiredResearch) &&
        objectp(service) && mappingp(roster) &&
        !domainCampaignLocksHolding(location))
    {
        ret = service->stationDomainUnitForPlayer(this_object(), location,
            unitId, station);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int musterDomainUnit(string location, string unitId,
    string deploymentId)
{
    int ret = 0;
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (function_exists("canApplyResearchBonus", this_object()) &&
        call_other(this_object(), "canApplyResearchBonus",
            requiredResearch) &&
        objectp(service) && mappingp(roster) &&
        !domainCampaignLocksHolding(location))
    {
        ret = service->musterDomainUnit(roster, unitId, deploymentId);
        if (ret)
        {
            catch(this_object()->notifyCustomEvent(
                "onDomainUnitMustered"); nolog);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recallDomainUnit(string location, string unitId,
    string deploymentId)
{
    int ret = 0;
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster) &&
        !domainCampaignLocksHolding(location))
    {
        ret = service->recallDomainUnit(roster, unitId, deploymentId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int resetNpcEnclaveForTesting()
{
    object service = getService("domain");
    return objectp(service) && service->resetNpcEnclaveForTesting();
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int seedDomainUnitForTesting(string location,
    string unitId, string troopType, mapping provider, int strength)
{
    int ret = 0;
    object service = getService("domain");
    mapping roster = getOrCreateDomainUnitRoster(location);

    if (objectp(service) && mappingp(roster) &&
        !domainCampaignLocksHolding(location))
    {
        ret = service->addDomainUnit(roster, unitId, troopType, provider,
            strength);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addPlayerHolding(string location)
{
    int ret = 0;
    object Service = getService("domain");

    if (!member(holdings, location))
    {
        mapping playerHolding = Service->getPlayerHolding(
            this_object(), location);

        if (mappingp(playerHolding))
        {
            holdings[location] = playerHolding;
            holdings[location]["unit roster"] =
                Service->createDomainUnitRoster();
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int clearDomainRegion(string location)
{
    int ret = 1;

    if (member(domainRegions, location) &&
        objectp(domainRegions[location]))
    {
        object region = domainRegions[location];
        if (function_exists("hasDomainPlayerOccupants", region) &&
                !region->hasDomainPlayerOccupants())
        {
            foreach (string segment in region->getDomainSegmentKeys())
            {
                object room = region->getEnvironment(segment);
                if (objectp(room))
                {
                    destruct(room);
                }
            }
            destruct(region);
        }
        else
        {
            ret = 0;
        }
    }

    if (ret)
    {
        m_delete(domainRegions, location);
        m_delete(domainRegionRevisions, location);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removePlayerHolding(string location)
{
    int ret = 0;

    if (member(holdings, location) &&
        !domainCampaignLocksHolding(location))
    {
        ret = clearDomainRegion(location);
        if (ret)
        {
            m_delete(holdings, location);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void refreshStaleDomainRegion(string location,
    int topologyRevision)
{
    if (member(domainRegions, location) &&
        objectp(domainRegions[location]) &&
        (!member(domainRegionRevisions, location) ||
            domainRegionRevisions[location] != topologyRevision))
    {
        object region = domainRegions[location];
        if (function_exists("refreshDomainProjection", region))
        {
            region->refreshDomainProjection(this_object(), location);
            domainRegionRevisions[location] = topologyRevision;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void setDomainReturnExits(object region, string entryPoint)
{
    if (objectp(region) && stringp(entryPoint) && sizeof(entryPoint))
    {
        foreach (string segment in region->getDomainSegmentKeys())
        {
            object room = region->getEnvironment(segment);
            if (objectp(room) &&
                function_exists("setDomainReturnExit", room))
            {
                room->setDomainReturnExit(entryPoint);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask object createDomainRegion(string location, mapping holding,
    int topologyRevision)
{
    object ret = 0;
    string entryPoint = holding["entry point"];
    string entryCoordinate = holding["entry coordinate"];
    if (!stringp(entryPoint) || !stringp(entryCoordinate))
    {
        raise_error(sprintf("Domain '%s' has no valid entry point "
            "or coordinate.\n", location));
    }
    object region = clone_object("/lib/environment/domainRegion.c");
    region->setDomainProjectionOwner(this_object()->RealName());
    region->loadDomain(this_object(), location);
    object entryRoom = region->getEnvironment(entryCoordinate);
    if (!objectp(entryRoom))
    {
        destruct(region);
        raise_error(sprintf("Domain '%s' entry coordinate '%s' "
            "is not mapped.\n", location, entryCoordinate));
    }
    setDomainReturnExits(region, entryPoint);
    domainRegions[location] = region;
    domainRegionRevisions[location] = topologyRevision;
    issueDomainEntryKey(location);
    ret = region;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object getOrCreateDomainRegion(string location,
    mapping holding, int topologyRevision)
{
    object ret = 0;
    refreshStaleDomainRegion(location, topologyRevision);

    if (!member(domainRegions, location) ||
        !objectp(domainRegions[location]))
    {
        ret = createDomainRegion(location, holding, topologyRevision);
    }
    else
    {
        ret = domainRegions[location];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getDomainRegion(string location)
{
    object ret = 0;
    object service = getService("domain");
    mapping holding = service->getPlayerHolding(this_object(), location);
    int topologyRevision = getDomainTopologyRevision(location);

    if (member(holdings, location) && mappingp(holding))
    {
        ret = getOrCreateDomainRegion(location, holding, topologyRevision);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getExistingDomainRegion(string location)
{
    object ret = 0;
    if (member(domainRegions, location) &&
        objectp(domainRegions[location]))
    {
        ret = domainRegions[location];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping domainEntryKeyProjection(string location,
    string segment, string expectedOwner)
{
    mapping ret = 0;
    object selectedRegion = 0;
    int ambiguous = 0;
    object *items = deep_inventory(this_object());

    if (location == "argalen keep" && stringp(segment) &&
        sizeof(segment))
    {
        foreach (object item in items)
        {
            if (objectp(item) &&
                member(inherit_list(item),
                    "/lib/items/domainEntryKey.c") >= 0 &&
                function_exists("domainEntryKeyHolding", item) &&
                item->domainEntryKeyHolding() == location)
            {
                string keyOwner = item->domainEntryKeyOwner();
                object domainOwner = 0;
                object candidateRegion = 0;

                if (stringp(keyOwner) && sizeof(keyOwner) &&
                    (!stringp(expectedOwner) || keyOwner == expectedOwner))
                {
                    if (keyOwner == this_object()->RealName() &&
                        member(holdings, location))
                    {
                        domainOwner = this_object();
                    }
                    else
                    {
                        domainOwner = findOnlineDomainOwner(keyOwner);
                    }
                }

                if (objectp(domainOwner))
                {
                    if (domainOwner == this_object())
                    {
                        candidateRegion = getDomainRegion(location);
                    }
                    else if (function_exists("getExistingDomainRegion",
                        domainOwner))
                    {
                        candidateRegion =
                            domainOwner->getExistingDomainRegion(location);
                    }
                }

                if (objectp(candidateRegion) &&
                    function_exists("isDomainRegion", candidateRegion) &&
                    candidateRegion->isDomainRegion() &&
                    function_exists("domainProjectionOwner",
                        candidateRegion) &&
                    candidateRegion->domainProjectionOwner() == keyOwner &&
                    objectp(candidateRegion->getEnvironment(segment)))
                {
                    if (!objectp(selectedRegion))
                    {
                        selectedRegion = candidateRegion;
                    }
                    else if (selectedRegion != candidateRegion)
                    {
                        ambiguous = 1;
                    }
                }
            }
        }
    }

    if (!ambiguous && objectp(selectedRegion))
    {
        ret = ([
            "destination": segment,
            "region": selectedRegion
        ]);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canUseDomainEntryKey(string location)
{
    int ret = mappingp(domainEntryKeyProjection(location, "5x6", 0));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveSavedDomainLocation(string ownerName,
    string location, string segment)
{
    mapping ret = 0;
    object region = 0;

    if (stringp(ownerName) && sizeof(ownerName) &&
        stringp(location) && sizeof(location) &&
        stringp(segment) && sizeof(segment))
    {
        if (ownerName == this_object()->RealName())
        {
            region = getDomainRegion(location);
        }
        else
        {
            mapping projection = 0;
            if (canUseDomainEntryKey(location))
            {
                projection = domainEntryKeyProjection(location, segment,
                    ownerName);
            }
            if (mappingp(projection))
            {
                region = projection["region"];
            }
        }

        if (objectp(region) && region->isDomainRegion() &&
            region->domainProjectionOwner() == ownerName &&
            region->isDomainSegment(segment) &&
            objectp(region->getEnvironment(segment)))
        {
            ret = ([
                "destination": segment,
                "region": region,
                "room": region->getEnvironment(segment)
            ]);
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainLocationForPersistence()
{
    mapping ret = 0;
    object room = environment(this_object());

    if (objectp(room) && function_exists("getRegion", room) &&
        objectp(room->getRegion()))
    {
        object region = room->getRegion();
        if (function_exists("isDomainRegion", region) &&
            region->isDomainRegion() &&
            function_exists("domainProjectionOwner", region) &&
            function_exists("domainLocation", region) &&
            function_exists("getCoordinates", room))
        {
            string ownerName = region->domainProjectionOwner();
            string location = region->domainLocation();
            string segment = room->getCoordinates();
            object owner = ownerName == this_object()->RealName() ?
                this_object() : findOnlineDomainOwner(ownerName);
            object domainService = getService("domain");

            if (objectp(owner) && stringp(ownerName) &&
                sizeof(ownerName) && function_exists(
                    "getExistingDomainRegion", owner) &&
                function_exists("getPlayerHoldingLocations", owner) &&
                objectp(domainService) && stringp(location) &&
                member(owner->getPlayerHoldingLocations(), location) >= 0 &&
                owner->getExistingDomainRegion(location) == region &&
                region->isDomainSegment(segment))
            {
                mapping holding =
                    domainService->getPlayerHolding(owner, location);
                int canPersist = owner == this_object() ||
                    canUseDomainEntryKey(location);

                if (mappingp(holding) && canPersist)
                {
                    string fallback = StartLocation();
                    if (stringp(holding["authored region"]))
                    {
                        object authoredRegion = 0;
                        mixed loadFailure = catch(authoredRegion =
                            load_object(holding["authored region"]));
                        if (!loadFailure && objectp(authoredRegion))
                        {
                            int x = to_int(regreplace(segment,
                                "x[0-9]+$", "", 1));
                            int y = to_int(regreplace(segment,
                                "^[0-9]+x", "", 1));
                            mapping authoredCell =
                                authoredRegion->coordinateToMapping(x, y);
                            if (mappingp(authoredCell) &&
                                objectp(authoredCell["environment"]))
                            {
                                object authoredRoom =
                                    authoredCell["environment"];
                                string authoredFallback =
                                    authoredRoom->environmentName();
                                if (stringp(authoredFallback) &&
                                    sizeof(authoredFallback))
                                {
                                    fallback = authoredFallback;
                                }
                            }
                        }
                    }
                    ret = ([
                        "owner": ownerName,
                        "holding": location,
                        "segment": segment,
                        "fallback": fallback
                    ]);
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainProjectionEntry(string destination)
{
    mapping ret = 0;
    object service = getService("domain");

    if (stringp(destination) && sizeof(destination))
    {
        foreach (string location in getPlayerHoldingLocations())
        {
            mapping holding = service->getPlayerHolding(this_object(),
                location);
            if (mappingp(holding) &&
                stringp(holding["authored region"]) &&
                stringp(holding["entry coordinate"]))
            {
                object authoredRegion =
                    load_object(holding["authored region"]);
                int x = to_int(regreplace(holding["entry coordinate"],
                    "x[0-9]+$", "", 1));
                int y = to_int(regreplace(holding["entry coordinate"],
                    "^[0-9]+x", "", 1));
                mapping entryCell = authoredRegion->coordinateToMapping(
                    x, y);

                if (mappingp(entryCell) &&
                    objectp(entryCell["environment"]) &&
                    program_name(entryCell["environment"]) == destination)
                {
                    object region = getDomainRegion(location);
                    if (objectp(region) &&
                        objectp(region->getEnvironment(
                            holding["entry coordinate"])))
                    {
                        ret = ([
                            "destination": holding["entry coordinate"],
                            "region": region
                        ]);
                    }
                }
            }
        }
    }

    if (!mappingp(ret) &&
        destination == "/areas/argalen-keep/keep-interior/5x6.c")
    {
        ret = domainEntryKeyProjection("argalen keep", "5x6", 0);
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setDomainRegionRevisionForService(string location,
    int revision)
{
    domainRegionRevisions[location] = revision;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void refreshDomainRegionForService(string location)
{
    if (stringp(location) && member(holdings, location))
    {
        refreshStaleDomainRegion(location,
            getDomainTopologyRevision(location));
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveDomainCampaignSnapshot()
{
    int ret = persistDomainStockStateForService();
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int saveDomainCampaignSnapshotForService()
{
    return saveDomainCampaignSnapshot();
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *getTitles()
{
    string* titles = ({});

    if(sizeof(holdings))
    {
        foreach(string location in m_indices(holdings))
        {
            titles += ({ holdings[location]["title"] });
        }
    }

    if (sizeof(honoraryTitles))
    {
        titles += honoraryTitles;
    }

    return titles;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object addHenchman(string location, mapping data)
{
    object ret = 0;
    object Service = getService("domain");

    if (Service->isValidHenchman(data) && member(holdings, location))
    {
        if (!member(henchmen, location))
        {
            henchmen[location] = ([]);
        }

        data["location"] = location;
        ret = Service->getHenchmanFromData(data, this_object());

        if (objectp(ret))
        {
            string rosterId = newHenchmanRosterId();
            ret->setRosterId(rosterId);
            henchmen[location][rosterId] = ret;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object hireDomainHenchman(string location, string profession,
    string rating)
{
    object ret = 0;
    object service = getService("domain");
    int cost = service->getDomainHenchmanHireCost(profession, rating);
    int hasHiringResearch = this_object()->canApplyResearchBonus(
        "/lib/instances/research/domains/hiring/basicHiring.c",
        "persuasion");

    if (member(holdings, location) && cost > 0 && hasHiringResearch &&
        this_object()->Money() >= cost)
    {
        mapping workerData = service->getRandomHenchman(profession, rating,
            0, 0);
        m_delete(workerData, "cost");
        ret = addHenchman(location, workerData);

        if (objectp(ret) && !this_object()->addMoney(-cost))
        {
            string rosterId = ret->rosterId();
            service->removeHenchmanForPlayer(this_object(), location,
                rosterId);
            destruct(ret);
            ret = 0;
        }

        if (objectp(ret))
        {
            catch(this_object()->notifyCustomEvent(
                "onDomainHenchmanHired"); nolog);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping getHenchmen(string type, string location)
{
    mapping ret = ([]);

    if (stringp(location) && member(henchmen, location))
    {
        ret = henchmen[location];
    }
    else if((!location || (location == "all")) && sizeof(henchmen))
    {
        foreach(string key in m_indices(henchmen))
        {
            ret += henchmen[key];
        }
    }
        
    if (sizeof(ret) && stringp(type) && (type != "all"))
    {
        ret = filter(ret, (: $2->type() == $3 ||
            $2->hasTraitOfRoot($3) :), type);
    }
    return ret + ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs object getHenchman(string name, string location)
{
    object ret = 0;
    int matches = 0;

    if (stringp(name) && sizeof(name) && sizeof(henchmen))
    {
        string *locations = stringp(location) && (location != "all") ?
            ({ location }) : m_indices(henchmen);

        foreach(string site in locations)
        {
            if (member(henchmen, site) && mappingp(henchmen[site]))
            {
                foreach(string key in m_indices(henchmen[site]))
                {
                    object worker = henchmen[site][key];
                    if (objectp(worker) &&
                        ((key == name) || (worker->short() == name)))
                    {
                        matches++;
                        ret = worker;
                    }
                }
            }
        }

        if (matches != 1)
        {
            ret = 0;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHenchmenAtLocation(string location)
{
    mapping ret = ([]);

    if (stringp(location) && member(henchmen, location))
    {
        ret = henchmen[location] + ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setHenchmanActivity(string henchmanKey, string activity)
{
    object worker = getHenchman(henchmanKey);
    int ret = objectp(worker);
    if (ret)
    {
        worker->setActivity(activity);
    }
    return ret;
}
