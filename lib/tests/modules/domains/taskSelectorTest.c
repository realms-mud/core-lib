//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "menuStatusDescriptions" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    Player.addPlayerHolding("argalach castle");

    Selector = clone_object("/lib/modules/domains/taskSelector.c");
    Selector->setLocation("argalach castle");
    move_object(Selector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private object createWorker(string name, string activity)
{
    return Player.addHenchman("argalach castle", ([
        "name": name,
        "gender": "female",
        "type": "architect",
        "persona": "swordsman",
        "level": 5,
        "activity": activity
    ]));
}

/////////////////////////////////////////////////////////////////////////////
private object createFacilityWorker(string name, string type, string activity)
{
    return Player.addHenchman("argalach castle", ([
        "name": name,
        "gender": "female",
        "type": type,
        "persona": "swordsman",
        "level": 5,
        "activity": activity
    ]));
}

/////////////////////////////////////////////////////////////////////////////
private void seedFixedEmplacementProvider(string location)
{
    Player->seedDomainCampaignProviderForTest(location,
        "northwest castle tower", "Trebuchet Platform");
    mapping project = Player->getDomainHoldingsForService()[location]
        ["upgrades"]["northwest castle tower"];
    project["name"] = "trebuchet northwest castle tower";
    project["construction completion"] = time();
    project["selected sections"] = ([
        "trebuchet platform": ([
            "selection": "Trebuchet Platform",
            "materials": ([
                "stone": "granite",
                "wood": "pine",
                "metal": "iron",
                "textile": "silk"
            ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void addFixedEmplacementRepairMaterials()
{
    string *paths = ({
        "/lib/instances/items/materials/stone/granite.c",
        "/lib/instances/items/materials/wood/pine.c",
        "/lib/instances/items/materials/metal/iron.c",
        "/lib/instances/items/materials/textile/silk.c"
    });
    int *quantities = ({ 200, 80, 30, 3 });

    for (int index = 0; index < sizeof(paths); index++)
    {
        object material = clone_object(paths[index]);
        material->set("quantity", quantities[index]);
        move_object(material, Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int fixedEmplacementRepairMaterialQuantity(string materialName)
{
    int ret = 0;
    foreach (object item in deep_inventory(Player))
    {
        if (objectp(item) &&
            member(inherit_list(item), "/lib/items/material.c") > -1 &&
            item->query("blueprint") == materialName)
        {
            ret += item->query("quantity");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void seedCampaignEdgeState(string location, string edgeId,
    string segment, string direction, string destination, string repairType)
{
    mapping holdings = Player->getDomainHoldingsForService();
    mapping edge = ([
        "segment": segment,
        "direction": direction,
        "destination": destination,
        "edge action": repairType == "breached gate" ? "breach" : "damage"
    ]);
    object region = Player->getDomainRegion(location);

    region->setDomainEdge(segment, direction, repairType == "breached gate");
    string collection = repairType == "breached gate" ?
        "campaign breached edges" : "campaign damaged edges";
    if (!mappingp(holdings[location][collection]))
    {
        holdings[location][collection] = ([]);
    }
    holdings[location][collection][edgeId] = edge;
}

/////////////////////////////////////////////////////////////////////////////
private string findTaskOption(mapping menu, string type, string rosterId)
{
    string ret = 0;

    foreach (string key, mapping option in menu)
    {
        if (option["type"] == type &&
            (!stringp(rosterId) || option["roster id"] == rosterId))
        {
            ret = key;
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string menuStatusDescriptions(mapping menu)
{
    string ret = "";
    foreach (string key, mapping option in menu)
    {
        if (option["type"] == "status" &&
            stringp(option["description"]))
        {
            ret += option["description"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyWorkOrderRequiresOwnedHoldingAndEligibleStaff()
{
    Player.seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company");
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);

    object miner = createFacilityWorker("Mira", "miner", "idle");
    object foreman = createFacilityWorker("Tomas", "foreman", "idle");
    object architect = createFacilityWorker("Ari", "architect", "idle");
    object busyMiner = createFacilityWorker("Busy Mira", "miner", "building");
    object service = getService("domain");

    Player->removeResearchBySource("domains");
    ExpectFalse(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "argalach castle", miner->rosterId()),
        "Basic Tasks is checked at the facility assignment boundary");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");

    ExpectFalse(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "hillgarath trading post", miner->rosterId()),
        "A worker cannot be assigned through another holding");
    ExpectFalse(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "argalach castle", architect->rosterId()),
        "Only miners and foremen may work the mine order");
    ExpectFalse(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "argalach castle", busyMiner->rosterId()),
        "Busy miners are not eligible");

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    ExpectEq(([]), service->getTaskMenu(Player,
        "hillgarath trading post"),
        "The task UI must not expose another holding");
    ExpectTrue(findTaskOption(menu, "assign facility work",
        miner->rosterId()));
    ExpectTrue(findTaskOption(menu, "assign facility work",
        foreman->rosterId()));
    ExpectFalse(findTaskOption(menu, "assign facility work",
        architect->rosterId()));
    ExpectFalse(findTaskOption(menu, "assign facility work",
        busyMiner->rosterId()));

    Selector->initiateSelector(Player);
    command(findTaskOption(menu, "assign facility work",
        miner->rosterId()), Player);
    menu = service->getTaskMenu(Player, "argalach castle");
    command(findTaskOption(menu, "assign facility work",
        foreman->rosterId()), Player);

    mapping workOrder = Player->getDomainFacilityWorkOrder(
        "argalach castle");
    ExpectEq(miner->rosterId(), workOrder["assigned workers"]["miner"]);
    ExpectEq(foreman->rosterId(),
        workOrder["assigned workers"]["foreman"]);
    ExpectEq("facility work order", miner->activity());
    ExpectEq("facility work order", foreman->activity());
    ExpectFalse(getService("domain")->releaseHenchmanDutyForPlayer(Player,
        miner->rosterId(),
        "facility work order",
        "domain facility:argalach castle:mining company"),
        "Facility assignments use the work-order release path");

    menu = service->getTaskMenu(Player, "argalach castle");
    string releaseOption = findTaskOption(menu, "release duty",
        miner->rosterId());
    command(releaseOption, Player);
    workOrder = Player->getDomainFacilityWorkOrder("argalach castle");
    ExpectFalse(workOrder["assigned workers"]["miner"]);
    ExpectEq("idle", miner->activity());
}

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyProductionPauseResumeIsOwnerAuthorizedAndPersisted()
{
    Player.seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company");
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);
    object miner = createFacilityWorker("Pause Test Miner", "miner", "idle");
    object foreman = createFacilityWorker("Pause Test Foreman", "foreman",
        "idle");
    object service = getService("domain");

    ExpectTrue(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "argalach castle", miner->rosterId()));
    ExpectTrue(service->assignHenchmanToFacilityWorkOrderForPlayer(Player,
        "argalach castle", foreman->rosterId()));
    ExpectFalse(service->setMiningCompanyProductionPausedForPlayer(Player,
        "hillgarath trading post", 1),
        "Only the owner can change a work order at their holding");

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string pause = findTaskOption(menu,
        "pause mining company production", 0);
    ExpectTrue(stringp(pause),
        "The task selector exposes pause for the mining-company order");

    mapping workOrder = Player->getDomainFacilityWorkOrder(
        "argalach castle");
    int previousLastProcessed = workOrder["last processed"];
    Selector->initiateSelector(Player);
    Player->resetCatchList();
    Player->failDomainSnapshotSaveForTest(1);
    command(pause, Player);
    ExpectSubStringMatch("Could not pause mining-company production",
        implode(Player->caughtMessages(), "\n"));
    workOrder = Player->getDomainFacilityWorkOrder("argalach castle");
    ExpectFalse(workOrder["paused"],
        "A failed save rolls back the pause state");
    ExpectEq(previousLastProcessed, workOrder["last processed"],
        "A failed save restores the production clock");

    Player->failDomainSnapshotSaveForTest(0);
    Player->skipDomainSnapshotSaveForTest(1);
    menu = service->getTaskMenu(Player, "argalach castle");
    pause = findTaskOption(menu, "pause mining company production", 0);
    Selector->initiateSelector(Player);
    command(pause, Player);
    workOrder = Player->getDomainFacilityWorkOrder("argalach castle");
    ExpectEq(1, workOrder["paused"]);
    ExpectTrue(workOrder["last processed"] >= previousLastProcessed);
    ExpectSubStringMatch("Paused by owner; production clock stopped.",
        menuStatusDescriptions(service->getTaskMenu(Player,
            "argalach castle")));
    ExpectEq(1, Player->snapshotDomainDataForService()["holdings"]
        ["argalach castle"]["facility work orders"]["mining company"]
        ["paused"],
        "The pause is part of the persisted work-order snapshot");

    menu = service->getTaskMenu(Player, "argalach castle");
    ExpectFalse(findTaskOption(menu,
        "pause mining company production", 0));
    string resume = findTaskOption(menu,
        "resume mining company production", 0);
    ExpectTrue(stringp(resume));
    int pausedLastProcessed = workOrder["last processed"];
    Selector->initiateSelector(Player);
    command(resume, Player);
    workOrder = Player->getDomainFacilityWorkOrder("argalach castle");
    ExpectEq(0, workOrder["paused"]);
    ExpectTrue(workOrder["last processed"] >= pausedLastProcessed);
    ExpectFalse(findTaskOption(service->getTaskMenu(Player,
        "argalach castle"), "resume mining company production", 0));
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteDutiesAreRoleCheckedReachableAndReleasable()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|4x2|ash-coppice|ash-wood";
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, ([
            "version": 1,
            "site identity": siteIdentity,
            "site key": "ash-coppice",
            "resource id": "ash-wood",
            "resource name": "ash",
            "product": "/lib/instances/items/materials/wood/ash.c",
            "worker role": "forester",
            "source total": 96,
            "source remaining": 96,
            "quantity per hour": 3,
            "stock": 0,
            "capacity": 24,
            "last processed": time(),
            "tool requirement configured": 1,
            "required equipment": ({
                ([ "blueprint": "axe" ]),
                ([ "blueprint": "helmet" ])
            }),
            "assigned workers": ([ "forester": 0, "foreman": 0 ])
        ]));

    object forester = createFacilityWorker("Ash Worker", "forester", "idle");
    object foreman = createFacilityWorker("Site Foreman", "foreman", "idle");
    object miner = createFacilityWorker("Mine Worker", "miner", "idle");
    object busyForester =
        createFacilityWorker("Busy Forester", "forester", "building");
    object axe = clone_object("/lib/instances/items/weapons/axes/axe.c");
    object helmet = clone_object(
        "/lib/instances/items/armor/accessories/helmet.c");
    move_object(axe, Player);
    move_object(helmet, Player);
    object service = getService("domain");

    Player->removeResearchBySource("domains");
    ExpectFalse(service->assignHenchmanToResourceSiteForPlayer(Player,
        "argalach castle", siteIdentity, forester->rosterId()),
        "Basic Tasks is checked at the resource-site assignment boundary");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");

    ExpectFalse(service->assignHenchmanToResourceSiteForPlayer(Player,
        "argalach castle", siteIdentity, miner->rosterId()),
        "A worker must match the site role or be a foreman");
    ExpectFalse(service->assignHenchmanToResourceSiteForPlayer(Player,
        "argalach castle", siteIdentity, busyForester->rosterId()),
        "Busy workers cannot be assigned");
    ExpectFalse(service->assignHenchmanToResourceSiteForPlayer(Player,
        "hillgarath trading post", siteIdentity, forester->rosterId()),
        "Workers cannot be assigned through an unowned holding");

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    ExpectTrue(findTaskOption(menu, "assign resource site",
        forester->rosterId()));
    ExpectTrue(findTaskOption(menu, "assign resource site",
        foreman->rosterId()));
    ExpectFalse(findTaskOption(menu, "assign resource site",
        miner->rosterId()));
    ExpectTrue(findTaskOption(menu, "resource site stock", 0),
        "The holding task menu exposes site stock and logistics");
    ExpectSubStringMatch("Waiting: assign a forester.",
        menuStatusDescriptions(menu));

    Selector->initiateSelector(Player);
    string foresterOption = findTaskOption(menu, "assign resource site",
        forester->rosterId());
    command(foresterOption, Player);
    menu = service->getTaskMenu(Player, "argalach castle");
    string provisionOption = findTaskOption(menu,
        "provision resource site tool", forester->rosterId());
    ExpectTrue(stringp(provisionOption),
        "An assigned worker can be provisioned from owner inventory");
    command(provisionOption, Player);
    ExpectTrue(forester->isEquipped(axe));
    ExpectTrue(forester->isEquipped(helmet));
    ExpectFalse(member(all_inventory(Player), axe) >= 0);
    ExpectFalse(member(all_inventory(Player), helmet) >= 0);

    menu = service->getTaskMenu(Player, "argalach castle");
    string foremanOption = findTaskOption(menu, "assign resource site",
        foreman->rosterId());
    command(foremanOption, Player);

    mapping order = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(forester->rosterId(),
        order["assigned workers"]["forester"]);
    ExpectEq(foreman->rosterId(),
        order["assigned workers"]["foreman"]);
    ExpectEq("harvest site", forester->activity());

    menu = service->getTaskMenu(Player, "argalach castle");
    ExpectSubStringMatch("Waiting: next production cycle",
        menuStatusDescriptions(menu));
    string releaseOption = findTaskOption(menu, "release resource site",
        forester->rosterId());
    command(releaseOption, Player);
    order = Player->getDomainResourceSiteWorkOrder("argalach castle",
        siteIdentity);
    ExpectFalse(order["assigned workers"]["forester"]);
    ExpectEq("idle", forester->activity());
    ExpectTrue(member(all_inventory(Player), axe) >= 0,
        "Releasing the duty returns the provisioned axe");
    ExpectTrue(member(all_inventory(Player), helmet) >= 0,
        "Releasing the duty returns every provisioned item");

    menu = service->getTaskMenu(Player, "argalach castle");
    ExpectSubStringMatch("Waiting: assign a forester.",
        menuStatusDescriptions(menu));
    string stockOption = findTaskOption(menu, "resource site stock", 0);
    Player->resetCatchList();
    command(stockOption, Player);
    ExpectSubStringMatch("Resource site stock at argalach castle",
        implode(Player->caughtMessages(), "\n"));
    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/facilityStockSelector.c")
        {
            destruct(item);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteProductionPauseResumeIsOwnerAuthorizedAndPersisted()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|4x2|ash-coppice|ash-wood";
    object calendar = getService("environment");
    int startTime = time() - 600;
    object forester = createFacilityWorker("Pause Test Forester", "forester",
        "idle");
    object foreman = createFacilityWorker("Pause Test Foreman", "foreman",
        "idle");
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, ([
            "version": 1,
            "site identity": siteIdentity,
            "site key": "ash-coppice",
            "resource id": "ash-wood",
            "resource name": "ash",
            "product": "/lib/instances/items/materials/wood/ash.c",
            "worker role": "forester",
            "source total": 96,
            "source remaining": 96,
            "output per cycle": 1,
            "cycle seconds": 3600,
            "seasons": ({ "winter" }),
            "last processed": startTime,
            "last processed world minute": calendar->worldMinute(),
            "seasonal cycle progress": 375,
            "stock": 0,
            "capacity": 24,
            "tool requirement configured": 1,
            "assigned workers": ([ "forester": 0, "foreman": 0 ])
        ]));

    object service = getService("domain");
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(Player,
        "argalach castle", siteIdentity, forester->rosterId()));
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(Player,
        "argalach castle", siteIdentity, foreman->rosterId()));
    mapping liveOrder = Player->getDomainHoldingsForService()
        ["argalach castle"]["resource site work orders"][siteIdentity];
    liveOrder["seasonal cycle progress"] = 375;
    liveOrder["last processed world minute"] = calendar->worldMinute();
    ExpectFalse(service->setResourceSiteProductionPausedForPlayer(Player,
        "hillgarath trading post", siteIdentity, 1),
        "Only the owner can change a work order at their holding");

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string pause = findTaskOption(menu, "pause resource site production", 0);
    ExpectTrue(stringp(pause),
        "The holding task selector exposes pause for an active site order");

    Selector->initiateSelector(Player);
    Player->resetCatchList();
    Player->failDomainSnapshotSaveForTest(1);
    command(pause, Player);
    ExpectSubStringMatch("Could not pause resource-site production",
        implode(Player->caughtMessages(), "\n"));
    mapping order = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectFalse(order["paused"],
        "A failed save rolls back the pause state");
    ExpectEq(375, order["seasonal cycle progress"],
        "A failed save retains earned seasonal progress");

    Player->failDomainSnapshotSaveForTest(0);
    Player->skipDomainSnapshotSaveForTest(1);
    ExpectTrue(service->setResourceSiteProductionPausedForPlayer(Player,
        "argalach castle", siteIdentity, 1),
        "The owner can pause and persist a resource-site work order");
    order = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(1, order["paused"]);
    ExpectEq(375, order["seasonal cycle progress"]);
    ExpectTrue(order["last processed"] >= startTime);
    ExpectSubStringMatch("Paused by owner; production clock stopped.",
        menuStatusDescriptions(service->getTaskMenu(Player,
            "argalach castle")));

    mapping savedData = Player->snapshotDomainDataForService();
    ExpectEq(1, savedData["holdings"]["argalach castle"]
        ["resource site work orders"][siteIdentity]["paused"],
        "The pause is part of the persisted work-order snapshot");

    menu = service->getTaskMenu(Player, "argalach castle");
    ExpectFalse(findTaskOption(menu, "pause resource site production", 0));
    string resume = findTaskOption(menu,
        "resume resource site production", 0);
    ExpectTrue(stringp(resume),
        "The task selector exposes resume only for a paused order");
    int pausedClock = order["last processed"];
    Selector->initiateSelector(Player);
    command(resume, Player);
    order = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(0, order["paused"]);
    ExpectEq(375, order["seasonal cycle progress"],
        "Resume retains eligible seasonal progress");
    ExpectTrue(order["last processed"] >= pausedClock,
        "Resume starts a fresh production clock");
    ExpectEq(calendar->worldMinute(), order["last processed world minute"]);
    menu = service->getTaskMenu(Player, "argalach castle");
    pause = findTaskOption(menu, "pause resource site production", 0);
    ExpectTrue(stringp(pause));
    Selector->initiateSelector(Player);
    command(pause, Player);
    order = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(1, order["paused"],
        "The task selector commits the pause operation");
}

/////////////////////////////////////////////////////////////////////////////
void FixedEmplacementCrewIsLocallyAssignedPersistedAndReleased()
{
    seedFixedEmplacementProvider("argalach castle");

    object engineer = createFacilityWorker("Tower Engineer", "engineer",
        "idle");
    object architect = createFacilityWorker("Tower Architect", "architect",
        "idle");
    object busyEngineer = createFacilityWorker("Busy Engineer", "engineer",
        "building");
    object service = getService("domain");
    mapping providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    ExpectEq(1, sizeof(providers),
        "Only an anchored, completed fixed emplacement is assignable");
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "0x2"),
        "An uncrewed fixed emplacement contributes no defense");

    Player->removeResearchBySource("domains");
    ExpectFalse(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalach castle", "northwest castle tower", "Trebuchet Platform",
        engineer->rosterId()),
        "Basic Tasks is checked at the emplacement assignment boundary");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");

    ExpectFalse(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalach castle", "northwest castle tower", "Trebuchet Platform",
        architect->rosterId()),
        "Crew assignments require the blueprint's engineer role");
    ExpectFalse(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalach castle", "northwest castle tower", "Trebuchet Platform",
        busyEngineer->rosterId()),
        "Busy engineers are not eligible");
    ExpectFalse(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "hillgarath trading post", "northwest castle tower",
        "Trebuchet Platform", engineer->rosterId()),
        "Assignments are restricted to the worker's local holding");

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string assignment = findTaskOption(menu,
        "assign fixed emplacement crew", engineer->rosterId());
    ExpectTrue(stringp(assignment));
    ExpectFalse(findTaskOption(menu, "assign fixed emplacement crew",
        architect->rosterId()));
    ExpectFalse(findTaskOption(menu, "assign fixed emplacement crew",
        busyEngineer->rosterId()));

    Selector->initiateSelector(Player);
    command(assignment, Player);
    ExpectEq("fixed emplacement crew", engineer->activity());
    providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    string providerKey = m_indices(providers)[0];
    ExpectEq(({ engineer->rosterId() }),
        providers[providerKey]["assigned workers"]["engineer"]);
    ExpectEq(2, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "0x2"));
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "1x2"),
        "The emplacement only defends its authored segment");

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    object restoredEngineer = restored->getHenchmanById(
        engineer->rosterId());
    ExpectEq("fixed emplacement crew", restoredEngineer->activity(),
        "Snapshots preserve the worker's fixed emplacement duty");
    mapping restoredProviders =
        service->getCommittedFixedEmplacementProvidersForPlayer(restored,
            "argalach castle");
    string restoredKey = m_indices(restoredProviders)[0];
    ExpectEq(({ engineer->rosterId() }),
        restoredProviders[restoredKey]["assigned workers"]["engineer"]);

    menu = service->getTaskMenu(Player, "argalach castle");
    string release = findTaskOption(menu,
        "release fixed emplacement crew", engineer->rosterId());
    ExpectTrue(stringp(release));
    command(release, Player);
    ExpectEq("idle", engineer->activity());
    providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    ExpectFalse(pointerp(providers[providerKey]["assigned workers"]
        ["engineer"]) &&
        sizeof(providers[providerKey]["assigned workers"]["engineer"]));
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalach castle", "0x2"));
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void FixedEmplacementRepairUsesMaterialsAndRollsBackOnSaveFailure()
{
    seedFixedEmplacementProvider("argalach castle");
    mapping selected = Player->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]["northwest castle tower"]
        ["selected sections"]["trebuchet platform"];
    selected["condition"] = 50;

    object service = getService("domain");
    mapping providers = service->getCommittedFixedEmplacementProvidersForPlayer(
        Player, "argalach castle");
    string providerKey = m_indices(providers)[0];
    mapping required = service->getFixedEmplacementRepairMaterialsForPlayer(
        Player, "argalach castle", providerKey);
    ExpectEq(185, required["granite"]);
    ExpectEq(75, required["pine"]);
    ExpectEq(25, required["iron"]);
    ExpectEq(3, required["silk"]);

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string repair = findTaskOption(menu, "repair fixed emplacement", 0);
    ExpectTrue(stringp(repair),
        "Damaged anchored emplacements expose a repair action");
    ExpectSubStringMatch("185 granite, 25 iron, 75 pine, 3 silk",
        menu[repair]["description"]);

    Selector->initiateSelector(Player);
    command(repair, Player);
    ExpectEq(50, selected["condition"],
        "Insufficient materials leave condition unchanged");

    addFixedEmplacementRepairMaterials();
    Player->failDomainProjectPersistenceForTest(1);
    menu = service->getTaskMenu(Player, "argalach castle");
    repair = findTaskOption(menu, "repair fixed emplacement", 0);
    command(repair, Player);
    ExpectEq(50, selected["condition"],
        "A failed save rolls back the condition change");
    ExpectEq(200, fixedEmplacementRepairMaterialQuantity("granite"));
    ExpectEq(80, fixedEmplacementRepairMaterialQuantity("pine"));
    ExpectEq(30, fixedEmplacementRepairMaterialQuantity("iron"));
    ExpectEq(3, fixedEmplacementRepairMaterialQuantity("silk"));
    ExpectSubStringMatch("save outcome is uncertain",
        implode(Player.caughtMessages(), "\n"));

    Player->resetPlayerSaveOutcomeForTest();
    menu = service->getTaskMenu(Player, "argalach castle");
    repair = findTaskOption(menu, "repair fixed emplacement", 0);
    command(repair, Player);
    ExpectEq(100, selected["condition"]);
    ExpectEq(15, fixedEmplacementRepairMaterialQuantity("granite"));
    ExpectEq(5, fixedEmplacementRepairMaterialQuantity("pine"));
    ExpectEq(5, fixedEmplacementRepairMaterialQuantity("iron"));
    ExpectEq(0, fixedEmplacementRepairMaterialQuantity("silk"));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    mapping restoredProviders =
        service->getCommittedFixedEmplacementProvidersForPlayer(restored,
            "argalach castle");
    string restoredKey = m_indices(restoredProviders)[0];
    ExpectEq(100, restoredProviders[restoredKey]["condition"],
        "Restored holdings retain the repaired condition");
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStructureRepairUsesAuthoredAnchorsAndComponentMaterials()
{
    seedFixedEmplacementProvider("argalach castle");
    mapping holding = Player->getDomainHoldingsForService()
        ["argalach castle"];
    mapping project = holding["upgrades"]["northwest castle tower"];
    project["condition"] = 100;

    object service = getService("domain");
    ExpectEq(0, service->damageDomainStructuresAtSegment(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "1x2", 25),
        "A tower is not damaged at an unrelated wall segment");
    ExpectEq(1, service->damageDomainStructuresAtSegment(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "0x2", 25));
    ExpectEq(75, project["condition"]);
    ExpectEq(1, service->damageDomainStructuresAtSegment(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "0x2", 25));
    ExpectEq(50, project["condition"]);

    mapping structures = service->getCommittedDomainStructuresForPlayer(
        Player, "argalach castle");
    ExpectEq(({ "0x2" }), structures["northwest castle tower"]["segments"]);
    mapping required =
        service->getDomainStructureRepairMaterialsForPlayer(Player,
            "argalach castle", "northwest castle tower");
    ExpectEq(185, required["granite"]);
    ExpectEq(75, required["pine"]);
    ExpectEq(25, required["iron"]);
    ExpectEq(3, required["silk"]);

    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string repair = findTaskOption(menu, "repair domain structure", 0);
    ExpectTrue(stringp(repair),
        "Damaged authored structures expose a repair action");
    ExpectSubStringMatch("185 granite, 25 iron, 75 pine, 3 silk",
        menu[repair]["description"]);

    holding["active domain campaign"] = "campaign-underway";
    ExpectFalse(findTaskOption(service->getTaskMenu(Player,
        "argalach castle"), "repair domain structure", 0),
        "Structures cannot be repaired during an active campaign");
    m_delete(holding, "active domain campaign");

    Selector->initiateSelector(Player);
    command(repair, Player);
    ExpectEq(50, project["condition"],
        "Insufficient materials leave condition unchanged");

    addFixedEmplacementRepairMaterials();
    Player->failDomainProjectPersistenceForTest(1);
    menu = service->getTaskMenu(Player, "argalach castle");
    repair = findTaskOption(menu, "repair domain structure", 0);
    command(repair, Player);
    ExpectEq(50, project["condition"],
        "A failed save rolls back structural condition");
    ExpectEq(200, fixedEmplacementRepairMaterialQuantity("granite"));
    ExpectEq(80, fixedEmplacementRepairMaterialQuantity("pine"));
    ExpectEq(30, fixedEmplacementRepairMaterialQuantity("iron"));
    ExpectEq(3, fixedEmplacementRepairMaterialQuantity("silk"));

    Player->resetPlayerSaveOutcomeForTest();
    menu = service->getTaskMenu(Player, "argalach castle");
    repair = findTaskOption(menu, "repair domain structure", 0);
    command(repair, Player);
    ExpectEq(100, project["condition"]);
    ExpectEq(15, fixedEmplacementRepairMaterialQuantity("granite"));
    ExpectEq(5, fixedEmplacementRepairMaterialQuantity("pine"));
    ExpectEq(5, fixedEmplacementRepairMaterialQuantity("iron"));
    ExpectEq(0, fixedEmplacementRepairMaterialQuantity("silk"));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    mapping restoredStructures =
        service->getCommittedDomainStructuresForPlayer(restored,
            "argalach castle");
    ExpectEq(100, restoredStructures["northwest castle tower"]["condition"],
        "Restored holdings retain structural condition");
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void StructuralIntegrityFailsClosedWithoutAuthoredComponentAnchors()
{
    Player->addPlayerHolding("argalen keep");
    Player->seedDomainCampaignProviderForTest("argalen keep",
        "northwest castle tower", "Trebuchet Platform");
    mapping project = Player->getDomainHoldingsForService()
        ["argalen keep"]["upgrades"]["northwest castle tower"];
    project["name"] = "trebuchet northwest castle tower";
    project["construction completion"] = time();
    project["selected sections"] = ([
        "trebuchet platform": ([ "selection": "Trebuchet Platform" ])
    ]);

    ExpectEq(([]), getService("domain")
        ->getCommittedDomainStructuresForPlayer(Player, "argalen keep"),
        "Authored maps require explicit structural component anchors");
}

/////////////////////////////////////////////////////////////////////////////
void DomainPassageRepairRestoresDamageAndClosesBreachedGate()
{
    string location = "argalach castle";
    string damagedId = "0x2:east";
    string breachedId = "2x0:north";
    object service = getService("domain");
    seedCampaignEdgeState(location, damagedId, "0x2", "east", "1x2",
        "damaged passage");

    mapping holding = Player->getDomainHoldingsForService()[location];
    holding["active domain campaign"] = "campaign-underway";
    ExpectFalse(findTaskOption(service->getTaskMenu(Player, location),
        "repair domain edge", 0),
        "Passages cannot be repaired during an active campaign");
    m_delete(holding, "active domain campaign");

    mapping menu = service->getTaskMenu(Player, location);
    string repair = findTaskOption(menu, "repair domain edge", 0);
    ExpectTrue(stringp(repair),
        "Campaign-damaged edges should expose a task-menu repair");
    ExpectSubStringMatch("0x2 east", menu[repair]["name"]);
    object region = Player->getDomainRegion(location);
    mapping originalExits = region->getEnvironment("0x2")
        ->getExitDirections()["default"] + ([]);
    int originalRevision = Player->getDomainTopologyRevision(location);

    Player->failDomainProjectPersistenceForTest(1);
    Selector->initiateSelector(Player);
    command(repair, Player);
    ExpectFalse(member(region->getEnvironment("0x2")
        ->getExitDirections()["default"], "east"),
        "A failed save rolls the live edge back to its damaged state");
    ExpectTrue(member(Player->getDomainCampaignDamagedEdges(location),
        damagedId));
    ExpectEq(originalRevision, Player->getDomainTopologyRevision(location));

    Player->resetPlayerSaveOutcomeForTest();
    menu = service->getTaskMenu(Player, location);
    repair = findTaskOption(menu, "repair domain edge", 0);
    command(repair, Player);
    ExpectTrue(member(region->getEnvironment("0x2")
        ->getExitDirections()["default"], "east"));
    ExpectFalse(member(Player->getDomainCampaignDamagedEdges(location),
        damagedId), "A successful passage repair clears its damage record");
    ExpectEq(originalRevision + 1,
        Player->getDomainTopologyRevision(location));
    ExpectEq(originalExits["south"],
        region->getEnvironment("0x2")
            ->getExitDirections()["default"]["south"]);

    seedCampaignEdgeState(location, breachedId, "2x0", "north", "2x1",
        "breached gate");
    menu = service->getTaskMenu(Player, location);
    repair = findTaskOption(menu, "repair domain edge", 0);
    ExpectTrue(stringp(repair));
    ExpectSubStringMatch("Restore breached gate", menu[repair]["name"]);
    Selector->initiateSelector(Player);
    Player->resetCatchList();
    command(repair, Player);
    ExpectSubStringMatch("domain passage has been repaired",
        implode(Player.caughtMessages(), "\n"));
    ExpectFalse(member(region->getEnvironment("2x0")
        ->getExitDirections()["default"], "north"),
        "Repairing a breach closes the authored gate");
    ExpectFalse(member(Player->getDomainCampaignBreachedEdges(location),
        breachedId), "Gate repair clears the breach record");
    ExpectTrue(member(region->getEnvironment("0x2")
        ->getExitDirections()["default"], "east"),
        "Repairing a gate does not disturb an unrelated passage");

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    object restoredRegion = restored->getDomainRegion(location);
    ExpectTrue(member(restoredRegion->getEnvironment("0x2")
        ->getExitDirections()["default"], "east"),
        "The repaired passage remains open after restore");
    ExpectFalse(member(restoredRegion->getEnvironment("2x0")
        ->getExitDirections()["default"], "north"),
        "The repaired gate remains closed after restore");
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void FixedEmplacementCrewFailsClosedWithoutAnAuthoredSegmentAnchor()
{
    Player->addPlayerHolding("argalen keep");
    seedFixedEmplacementProvider("argalen keep");

    object engineer = Player->addHenchman("argalen keep", ([
        "name": "Unanchored Engineer",
        "gender": "female",
        "type": "engineer",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object service = getService("domain");

    ExpectEq(([]),
        service->getCommittedFixedEmplacementProvidersForPlayer(Player,
            "argalen keep"),
        "Authored regions need their own explicit provider anchors");
    ExpectFalse(service->assignHenchmanToFixedEmplacementForPlayer(Player,
        "argalen keep", "northwest castle tower", "Trebuchet Platform",
        engineer->rosterId()));
    ExpectEq(0, service->getFixedEmplacementDefenseForPlayer(Player,
        "argalen keep", "3x6"),
        "Unanchored fixed emplacements do not add defense");
}
/////////////////////////////////////////////////////////////////////////////
void ResourceSiteStatusExplainsFullOutputStock()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|4x2|ash-coppice|ash-wood";
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, ([
            "version": 1,
            "site identity": siteIdentity,
            "site key": "ash-coppice",
            "resource id": "ash-wood",
            "resource name": "ash",
            "product": "/lib/instances/items/materials/wood/ash.c",
            "worker role": "forester",
            "source total": 96,
            "source remaining": 96,
            "quantity per hour": 3,
            "stock": 24,
            "capacity": 24,
            "last processed": time(),
            "tool requirement configured": 1,
            "assigned workers": ([ "forester": 0, "foreman": 0 ])
        ]));

    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    ExpectSubStringMatch("Waiting: output stock is full",
        menuStatusDescriptions(menu));
}

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyProductionIsBoundedFiniteAndReplaySafe()
{
    Player.seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company");
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);
    object miner = createFacilityWorker("Mira", "miner", "idle");
    object foreman = createFacilityWorker("Tomas", "foreman", "idle");
    object domainService = getService("domain");

    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "argalach castle", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "argalach castle", foreman->rosterId()));

    int now = time();
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "argalach castle", now - 20 * 3600));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    mapping stock = restored->getDomainFacilityStock("argalach castle");
    ExpectEq(16, stock["stock"]);
    ExpectEq(4, stock["source remaining"]);
    ExpectTrue(stock["stock"] < stock["capacity"],
        "Offline processing is capped at eight cycles per pass");

    ExpectEq(4, getService("dueWork")->
        reconcileDomainProductionForPlayer(restored, 0));
    stock = restored->getDomainFacilityStock("argalach castle");
    ExpectEq(24, stock["stock"]);
    ExpectEq(24, stock["capacity"]);
    ExpectEq(0, stock["source remaining"]);
    ExpectEq(0, getService("dueWork")->
        reconcileDomainProductionForPlayer(restored, 0),
        "Replaying an exhausted work order produces no additional stock");

    mapping committedSnapshot = restored->snapshotDomainsForTest();
    object replayed = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    replayed->restoreDomainsForTest(committedSnapshot);
    mapping restoredStock =
        replayed->getDomainFacilityStock("argalach castle");
    ExpectEq(stock, restoredStock,
        "Stock, reserve, and capacity must survive snapshot restore");
    ExpectEq(0, getService("dueWork")->
        reconcileDomainProductionForPlayer(replayed, 0),
        "Restoring and replaying the committed snapshot is idempotent");
    ExpectEq(stock, replayed->getDomainFacilityStock("argalach castle"));
    destruct(replayed);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void GeneralDutyCanBeAssignedReleasedAndRestored()
{
    object worker = createWorker("Mira", "idle");
    string rosterId = worker->rosterId();
    object service = getService("domain");
    mapping menu = service->getTaskMenu(Player, "argalach castle");
    string assignmentOption = findTaskOption(menu, "assign duty", rosterId);

    ExpectTrue(stringp(assignmentOption),
        "Idle staff should have an assignment option");
    Selector->initiateSelector(Player);
    command("1", Player);
    ExpectSubStringMatch("Staff at argalach castle.*Mira",
        implode(Player.caughtMessages(), "\n"));
    command(assignmentOption, Player);

    mapping assignment = worker->dutyAssignment();
    ExpectEq("general duties", assignment["duty"]);
    ExpectEq("argalach castle", assignment["reference"]);
    ExpectEq("general duties", worker->activity());

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    object restoredWorker = restored->getHenchmanById(rosterId);
    ExpectEq(assignment, restoredWorker->dutyAssignment(),
        "Domain snapshots must preserve follower duty assignments");
    destruct(restored);

    menu = service->getTaskMenu(Player, "argalach castle");
    string releaseOption = findTaskOption(menu, "release duty", rosterId);
    ExpectTrue(stringp(releaseOption),
        "An assigned staff member should have a release option");
    command(releaseOption, Player);

    ExpectFalse(worker->dutyAssignment());
    ExpectEq("idle", worker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void OwnedHoldingExposesItsLocallyBasedFleet()
{
    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string fleetOption = findTaskOption(menu, "holding fleet", 0);

    ExpectTrue(stringp(fleetOption),
        "The holding task menu should expose its local fleet");

    Selector->initiateSelector(Player);
    command(fleetOption, Player);

    string message = implode(Player.caughtMessages(), "\n");
    ExpectSubStringMatch("Vehicle Management", message);
    ExpectSubStringMatch("Purchase New Vehicle", message);
    ExpectFalse(findTaskOption(getService("domain")->getTaskMenu(Player,
        "hillgarath trading post"), "holding fleet", 0),
        "A different holding must not be managed through this menu");
}

/////////////////////////////////////////////////////////////////////////////
void StaleAssignmentSelectionExplainsDutyConflict()
{
    object worker = createWorker("Mira", "idle");
    string rosterId = worker->rosterId();
    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string assignmentOption = findTaskOption(menu, "assign duty", rosterId);

    Selector->initiateSelector(Player);
    ExpectTrue(getService("domain")->assignHenchmanToDutyForPlayer(Player,
        rosterId, "existing duty", "argalach castle:existing"));
    command(assignmentOption, Player);

    ExpectSubStringMatch("Could not assign that staff member.*busy, already "
        "assigned, or reserved for a pending project",
        implode(Player.caughtMessages(), "\n"));
    ExpectEq("existing duty", worker->dutyAssignment()["duty"]);
    ExpectEq("argalach castle:existing",
        worker->dutyAssignment()["reference"]);
}

/////////////////////////////////////////////////////////////////////////////
void StaleReleaseSelectionCannotClearProjectDuty()
{
    object worker = createWorker("Project Mira", "idle");
    string rosterId = worker->rosterId();
    object service = getService("domain");
    ExpectTrue(service->assignHenchmanToDutyForPlayer(Player, rosterId,
        "general duties", "argalach castle"));
    string releaseOption = findTaskOption(
        service->getTaskMenu(Player, "argalach castle"),
        "release duty", rosterId);

    Selector->initiateSelector(Player);
    ExpectTrue(service->releaseHenchmanDutyForPlayer(Player, rosterId,
        "general duties", "argalach castle"));
    ExpectTrue(service->assignHenchmanToDutyForPlayer(Player, rosterId,
        "pending project", "argalach castle:keep:1"));
    command(releaseOption, Player);

    ExpectSubStringMatch("Could not release that duty.*managed by a pending "
        "project", implode(Player.caughtMessages(), "\n"));
    ExpectEq("pending project", worker->dutyAssignment()["duty"]);
}

/////////////////////////////////////////////////////////////////////////////
void BusyAndProjectBoundStaffCannotBeAssignedOrReleased()
{
    object busyWorker = createWorker("Busy Mira", "building");
    object projectWorker = createWorker("Project Mira", "idle");
    string busyId = busyWorker->rosterId();
    string projectId = projectWorker->rosterId();

    object service = getService("domain");
    ExpectFalse(service->assignHenchmanToDutyForPlayer(Player, busyId,
        "domain duty", "argalach castle"),
        "Busy staff cannot be assigned a second duty");
    ExpectTrue(service->assignHenchmanToDutyForPlayer(Player, projectId,
        "pending project", "argalach castle:keep:1"));

    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    ExpectFalse(findTaskOption(menu, "assign duty", busyId));
    ExpectFalse(findTaskOption(menu, "assign duty", projectId));
    ExpectFalse(findTaskOption(menu, "release duty", projectId));
    ExpectSubStringMatch("Busy Mira.*busy; unavailable for new duties",
        menu["1"]["description"]);
    ExpectSubStringMatch("Project Mira.*project-bound; managed by project",
        menu["1"]["description"]);
}
