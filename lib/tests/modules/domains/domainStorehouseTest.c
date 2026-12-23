//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object TaskSelector;
object StorehouseSelector;
object VehicleSelector;
object TalkCommand;
object ProductionRegion;
private object Database;

private string oak =
    "/lib/instances/items/materials/wood/oak.c";
private string iron =
    "/lib/instances/items/materials/metal/iron.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "findTaskOption", "findStorehouseOption", "addMaterial",
        "completeWarehouseConstruction", "operationId", "addMaterialTo",
        "leasePortWarehouse", "seedStorehouseStock", "addHoldingWagon",
        "makeCargoVehicle", "runtimeSnapshot", "findVehicleOption",
        "addStorehouseClerkWorker", "prepareStorehouseClerkPersistence",
        "constructWarehouseForConnectedEconomy" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("domainstorehousetest");
    Player.addPlayerHolding("argalach castle");

    TaskSelector = clone_object("/lib/modules/domains/taskSelector.c");
    TaskSelector->setLocation("argalach castle");
    move_object(TaskSelector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(TaskSelector))
    {
        destruct(TaskSelector);
    }
    if (objectp(VehicleSelector))
    {
        destruct(VehicleSelector);
    }
    if (objectp(TalkCommand))
    {
        destruct(TalkCommand);
    }
    if (objectp(ProductionRegion))
    {
        destruct(ProductionRegion);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
    if (objectp(Player))
    {
        foreach (object item in all_inventory(Player))
        {
            if (program_name(item) ==
                "/lib/modules/domains/domainStorehouseSelector.c")
            {
                destruct(item);
            }
        }
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private object addStorehouseClerkWorker(string name)
{
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    return Player->addHenchman("argalach castle", ([
        "name": name,
        "gender": "female",
        "type": "architect",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
}

/////////////////////////////////////////////////////////////////////////////
private void prepareStorehouseClerkPersistence()
{
    setRestoreCaller(this_object());
    object authentication = clone_object(
        "/lib/modules/secure/dataServices/authenticationDataService.c");
    authentication->saveUser("domainstorehousetest",
        "domainstorehousetest", "127.0.0.1");
    destruct(authentication);

    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    mapping playerData = Database->Gorthaur();
    playerData["name"] = "domainstorehousetest";
    playerData["userName"] = "domainstorehousetest";
    dataAccess->savePlayerData(playerData);
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
private string findTaskOption(mapping menu, string type)
{
    string ret = 0;
    foreach (string key, mapping option in menu)
    {
        if (option["type"] == type)
        {
            ret = key;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string findStorehouseOption(string optionText)
{
    string ret = "0";
    string message = objectp(StorehouseSelector) ?
        StorehouseSelector->displayMessage() : "";
    string *lines = stringp(message) && sizeof(message) ?
        explode(message, "\n") : ({});

    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), optionText)))
        {
            ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string findVehicleOption(string optionText)
{
    string ret = "0";
    string message = Player->caughtMessage();
    if (stringp(message) && sizeof(message))
    {
        foreach (string line in explode(message, "\n"))
        {
            line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
            if (sizeof(regexp(({ line }), optionText)))
            {
                ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string operationId(int sequence)
{
    return sprintf("domain-storehouse-%d-%d", time(), sequence);
}

/////////////////////////////////////////////////////////////////////////////
private object addMaterialTo(object owner, string blueprint, int quantity)
{
    object ret = clone_object(blueprint);
    if (objectp(ret))
    {
        ret->set("quantity", quantity);
        move_object(ret, owner);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private object addMaterial(string blueprint, int quantity)
{
    return addMaterialTo(Player, blueprint, quantity);
}

/////////////////////////////////////////////////////////////////////////////
private int leasePortWarehouse(string portName)
{
    Player->initializeTrader();
    Player->addCash(2000);
    return getService("warehouse")->leaseWarehouse(Player, portName);
}

/////////////////////////////////////////////////////////////////////////////
private object makeCargoVehicle(string type, string location)
{
    Player->initializeTrader();
    object ret = Player->addVehicle(type, location);
    if (objectp(ret))
    {
        ret->initializeVehicle(
            getService("vehicle")->queryVehicleBlueprint(type));
        ret->set("components", ([
            "cargo1": "small cargo hold",
            "cargo2": "small cargo hold"
        ]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private object addHoldingWagon()
{
    return makeCargoVehicle("wagon", "argalach castle");
}

/////////////////////////////////////////////////////////////////////////////
private mapping runtimeSnapshot()
{
    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();

    return ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void completeWarehouseConstruction()
{
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    if (!mappingp(holding["upgrades"]))
    {
        holding["upgrades"] = ([]);
    }
    holding["upgrades"]["storage northwest castle building"] = ([
        "name": "Storehouse",
        "construction completion": time(),
        "selected sections": ([
            "storage floorplan": ([ "selection": "warehouse" ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void constructWarehouseForConnectedEconomy()
{
    string location = "argalach castle";
    string element = "northwest building";
    string upgrade = "storage northwest castle building";
    mapping materials = ([
        "stone": "granite",
        "wood": "pine",
        "metal": "iron",
        "textile": "linen"
    ]);
    mapping selectedSections = ([
        "building type": ([
            "selection": "single-story wood",
            "materials": materials + ([])
        ]),
        "storage floorplan": ([
            "selection": "warehouse",
            "materials": materials + ([])
        ])
    ]);
    mapping assignedWorkers = ([]);
    string *workerTypes = ({
        "stonemason", "carpenter", "blacksmith", "architect"
    });
    int *workerCounts = ({ 1, 3, 1, 1 });
    object domainService = getService("domain");
    mapping draft;

    addMaterial(
        "/lib/instances/items/materials/stone/granite.c", 500);
    addMaterial(
        "/lib/instances/items/materials/wood/pine.c", 500);
    addMaterial(
        "/lib/instances/items/materials/metal/iron.c", 100);
    addMaterial(
        "/lib/instances/items/materials/textile/linen.c", 100);

    Player->initiateResearch(
        "/lib/instances/research/domains/construction/basicBuilding.c");
    for (int i = 0; i < sizeof(workerTypes); i++)
    {
        mapping workers = ([]);
        for (int workerNumber = 0; workerNumber < workerCounts[i];
            workerNumber++)
        {
            object worker = Player->addHenchman(location,
                domainService->getRandomHenchman(workerTypes[i],
                    "apprentice", 1, 100));
            workers[sprintf("%s %d", workerTypes[i], workerNumber)] = ([
                "object": worker,
                "benefits": ([
                    "description": "",
                    "duration": 10
                ]),
                "level": "low end worker"
            ]);
        }
        assignedWorkers[workerTypes[i]] = workers;
    }

    draft = ([
        "type": element,
        "name": upgrade,
        "selected sections": selectedSections,
        "assigned workers": assignedWorkers
    ]);
    ExpectTrue(Player->canApplyResearchBonus(
        "/lib/instances/research/domains/construction/basicBuilding.c"),
        "Basic Building research must be available");
    ExpectEq("castle", Player->getDomainType(location),
        "The target holding must be an authored castle");
    ExpectTrue(domainService->getTroopProviderGrantReport(
        "single-story wood")["complete"],
        "The selected building type must have a complete provider report");
    ExpectTrue(domainService->getTroopProviderGrantReport(
        "warehouse")["complete"],
        "The selected floorplan must have a complete provider report");
    ExpectTrue(domainService->canBuild(Player, location, "castle", element,
        upgrade, draft), "The selected storehouse draft must be buildable");
    ExpectTrue(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), location, element, upgrade,
        draft), "Commit the warehouse through domain construction");
    ExpectTrue(Player->makeDomainProjectDueForTest(location, element),
        "Complete the storehouse construction project");
    ExpectTrue(domainService->hasDomainStorehouse(Player, location),
        "The completed construction should activate the storehouse");
}

/////////////////////////////////////////////////////////////////////////////
private int seedStorehouseStock(string blueprint, int quantity, int sequence)
{
    int ret = 0;
    completeWarehouseConstruction();
    addMaterial(blueprint, quantity);
    ret = getService("domain")->transferPersonalInventoryToDomainStorehouse(
        Player, blueprint, quantity, "argalach castle",
        operationId(sequence));
    if (ret)
    {
        ret = getService("domain")->acknowledgeDomainStorehouseTransfer(
            Player, "argalach castle", operationId(sequence));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseSelectorIsUnavailableBeforeWarehouseCompletion()
{
    object service = getService("domain");
    mapping menu = service->getTaskMenu(Player, "argalach castle");

    ExpectFalse(findTaskOption(menu, "domain storehouse"));
    ExpectEq(([]), service->getDomainStorehouse(Player,
        "argalach castle"));
    ExpectFalse(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 1, "argalach castle", operationId(1)));
    ExpectFalse(member(Player->getDomainHoldingsForService()
        ["argalach castle"], "storehouse"));
}

/////////////////////////////////////////////////////////////////////////////
void CompletedWarehouseExposesDomainOwnedStorehouseSelector()
{
    completeWarehouseConstruction();
    addMaterial(oak, 2);
    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string option = findTaskOption(menu, "domain storehouse");

    ExpectTrue(option);
    TaskSelector->initiateSelector(Player);
    command(option, Player);

    int found = 0;
    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/domainStorehouseSelector.c")
        {
            found = 1;
            StorehouseSelector = item;
        }
    }
    ExpectTrue(found);
    ExpectEq(2500, getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["capacity"]);

    string depositOption =
        findStorehouseOption("Deposit Personal Materials");
    ExpectTrue(depositOption != "0");
    StorehouseSelector->applySelection(depositOption);
    string oakOption = findStorehouseOption("Oak");
    ExpectTrue(oakOption != "0");
    StorehouseSelector->applySelection(oakOption);
    string twoUnits = findStorehouseOption("2 units");
    ExpectTrue(twoUnits != "0");
    StorehouseSelector->applySelection(twoUnits);
    mapping state = getService("domain")->getDomainStorehouse(Player,
        "argalach castle");
    ExpectEq(2, state["inventory"][oak]);
    ExpectFalse(member(getService("warehouse")->
        getPersonalWarehouseInventory(Player), oak));
}

/////////////////////////////////////////////////////////////////////////////
void AssignedStorehouseClerkAppearsAtItsAnchorAndOpensTheLedger()
{
    completeWarehouseConstruction();
    prepareStorehouseClerkPersistence();
    object service = getService("domain");
    object clerk = addStorehouseClerkWorker("Mira");
    string assignment = findTaskOption(service->getTaskMenu(Player,
        "argalach castle"), "assign storehouse clerk");

    ExpectTrue(objectp(clerk), "The clerk fixture should be created");
    ExpectTrue(stringp(assignment),
        "A completed storehouse should offer clerk assignment");
    if (stringp(assignment))
    {
        TaskSelector->initiateSelector(Player);
        command(assignment, Player);
    }

    mapping duty = objectp(clerk) ? clerk->dutyAssignment() : 0;
    ExpectTrue(mappingp(duty),
        "The selected worker should receive a duty assignment");
    if (mappingp(duty))
    {
        ExpectEq("domain storehouse clerk", duty["duty"],
            "The worker should be assigned as the storehouse clerk");
        ExpectEq("argalach castle", duty["reference"],
            "The clerk duty should be scoped to this holding");
    }
    ExpectEq(clerk, service->getDomainStorehouseClerkForPlayer(Player,
        "argalach castle"), "The assigned local worker should be the clerk");
    ExpectFalse(service->assignDomainStorehouseClerkForPlayer(Player,
        "argalach castle", "not-a-local-worker"));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    restored->restoreDomainsForTest(snapshot);
    object restoredClerk =
        service->getDomainStorehouseClerkForPlayer(restored,
            "argalach castle");
    ExpectTrue(objectp(restoredClerk),
        "The clerk assignment should survive a domain snapshot restore");
    ExpectEq(clerk->rosterId(), objectp(restoredClerk) ?
        restoredClerk->rosterId() : 0);
    destruct(restored);

    mapping *projections = service->getDomainStationProjectionsForPlayer(
        Player, "argalach castle", "1x0");
    ExpectEq(1, sizeof(projections),
        "The clerk should be projected at its mapped segment");
    if (sizeof(projections))
    {
        ExpectEq("domain storehouse clerk", projections[0]["interaction"],
            "The room marker should expose clerk interaction");
        ExpectEq(clerk->rosterId(), projections[0]["roster id"],
            "The room marker should reference the assigned worker");
    }
    ExpectEq(0, sizeof(service->getDomainStationProjectionsForPlayer(Player,
        "argalach castle", "1x1")));

    object region = Player->getDomainRegion("argalach castle");
    object room = region->getEnvironment("1x0");
    move_object(Player, room);
    room->refreshDomainStationProjections(Player);

    object clerkMarker = 0;
    foreach (object item in all_inventory(room))
    {
        if (item->query("domain station projection interaction") ==
            "domain storehouse clerk")
        {
            clerkMarker = item;
        }
    }
    ExpectTrue(objectp(clerkMarker),
        "The authored 1x0 room should contain the clerk marker");
    if (objectp(clerkMarker))
    {
        TalkCommand =
            clone_object("/lib/commands/player/talk.c");
        TalkCommand->SetupCommand();
        ExpectTrue(TalkCommand->execute("talk to clerk", Player),
            "Talking to the clerk should open storehouse management");
        int selectorFound = 0;
        foreach (object item in all_inventory(Player))
        {
            if (program_name(item) ==
                "/lib/modules/domains/domainStorehouseSelector.c")
            {
                selectorFound = 1;
                StorehouseSelector = item;
            }
        }
        ExpectTrue(selectorFound,
            "Clerk conversation should open the ledger-backed selector");
    }

    string release = findTaskOption(service->getTaskMenu(Player,
        "argalach castle"), "release storehouse clerk");
    ExpectTrue(stringp(release),
        "Task management should offer clerk duty release");
    if (stringp(release))
    {
        if (objectp(StorehouseSelector))
        {
            StorehouseSelector->cleanUp();
        }
        TaskSelector->initiateSelector(Player);
        command(release, Player);
    }
    ExpectFalse(service->getDomainStorehouseClerkForPlayer(Player,
        "argalach castle"));
    ExpectEq(0, sizeof(service->getDomainStationProjectionsForPlayer(Player,
        "argalach castle", "1x0")));
}

/////////////////////////////////////////////////////////////////////////////
void ZeroConditionWarehouseDisablesCapacityButAllowsRecovery()
{
    completeWarehouseConstruction();
    object service = getService("domain");
    addMaterial(oak, 2);
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 2, "argalach castle", operationId(1)));

    mapping project = Player->getDomainHoldingsForService()
        ["argalach castle"]["upgrades"]
        ["storage northwest castle building"];
    project["condition"] = 0;

    ExpectFalse(Player->hasCompletedDomainStorehouseForService(
        "argalach castle"));
    ExpectEq(0, service->getDomainStorehouse(Player,
        "argalach castle")["capacity"]);
    ExpectFalse(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 1, "argalach castle", operationId(2)));
    ExpectTrue(service->transferDomainStorehouseToPersonalInventory(Player,
        oak, 1, "argalach castle", operationId(3)));
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseSelectorReportsCommittedTransferWhenAcknowledgmentFails()
{
    completeWarehouseConstruction();
    addMaterial(oak, 2);
    string option = findTaskOption(getService("domain")->getTaskMenu(Player,
        "argalach castle"), "domain storehouse");
    TaskSelector->initiateSelector(Player);
    command(option, Player);

    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/domainStorehouseSelector.c")
        {
            StorehouseSelector = item;
        }
    }
    ExpectTrue(objectp(StorehouseSelector));

    StorehouseSelector->applySelection(
        findStorehouseOption("Deposit Personal Materials"));
    StorehouseSelector->applySelection(findStorehouseOption("Oak"));
    string twoUnits = findStorehouseOption("2 units");
    ExpectTrue(twoUnits != "0");
    Player->failPersonalWarehouseTransferPersistenceOnCallForTest(2);
    StorehouseSelector->applySelection(twoUnits);

    mapping state = getService("domain")->getDomainStorehouse(Player,
        "argalach castle");
    ExpectEq(2, state["inventory"][oak]);
    ExpectTrue(member(state, "pending selector action"));
    ExpectTrue(getService("domain")->
        domainStorehouseTransferNeedsReconnect(Player));
    ExpectSubStringMatch("transfer completed, but its recovery marker could "
        "not be cleared", implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseUsesCombinedMaterialCapacity()
{
    completeWarehouseConstruction();
    addMaterial(oak, 1200);
    addMaterial(iron, 1300);
    addMaterial(oak, 1);
    object service = getService("domain");

    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 1200, "argalach castle", operationId(1)));
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        iron, 1300, "argalach castle", operationId(2)));
    ExpectFalse(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 1, "argalach castle", operationId(3)),
        "Capacity sums mixed material quantities across the holding ledger");

    mapping state = service->getDomainStorehouse(Player, "argalach castle");
    ExpectEq(2500, state["inventory"][oak] + state["inventory"][iron]);
    ExpectEq(1200, state["inventory"][oak]);
    ExpectEq(1300, state["inventory"][iron]);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseRejectsIneligiblePersonalMaterials()
{
    completeWarehouseConstruction();
    object material = addMaterial(oak, 1);
    material->set("no trade", 1);

    ExpectFalse(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 1,
            "argalach castle", operationId(1)));
    ExpectEq(1, material->query("quantity"));
    ExpectEq(([]), getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"]);
}

/////////////////////////////////////////////////////////////////////////////
void FailedStorehouseSaveRollsBackLedgerAndPersonalStacks()
{
    completeWarehouseConstruction();
    object material = addMaterial(oak, 4);
    Player->failPersonalWarehouseTransferPersistenceForTest(1);

    ExpectFalse(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 2,
            "argalach castle", operationId(1)));
    ExpectEq(4, material->query("quantity"));
    ExpectEq(([]), getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"]);
    ExpectTrue(getService("domain")->
        domainStorehouseTransferNeedsReconnect(Player));
    Player->resetPlayerSaveOutcomeForTest();
    ExpectTrue(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 2,
            "argalach castle", operationId(1)));
    ExpectEq(2, getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
    ExpectEq(2, material->query("quantity"));
}

/////////////////////////////////////////////////////////////////////////////
void FailedStorehouseWithdrawalCanBeRetriedAfterReconnect()
{
    completeWarehouseConstruction();
    addMaterial(oak, 1);
    object service = getService("domain");
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 1, "argalach castle", operationId(51)));
    string request = operationId(52);
    Player->failPersonalWarehouseTransferPersistenceForTest(1);

    ExpectFalse(service->transferDomainStorehouseToPersonalInventory(Player,
        oak, 1, "argalach castle", request));
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
    ExpectTrue(service->domainStorehouseTransferNeedsReconnect(Player));

    Player->resetPlayerSaveOutcomeForTest();
    ExpectTrue(service->transferDomainStorehouseToPersonalInventory(Player,
        oak, 1, "argalach castle", request));
    ExpectFalse(member(service->getDomainStorehouse(Player,
        "argalach castle")["inventory"], oak));
    ExpectEq(1, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[oak]);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseWithdrawalRejectsOverloadedPersonalInventory()
{
    completeWarehouseConstruction();
    addMaterial(oak, 1);
    ExpectTrue(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 1,
            "argalach castle", operationId(1)));
    object heavyItem = addMaterial(oak, 1);
    heavyItem->set("weight", 100000);

    ExpectFalse(getService("domain")->
        transferDomainStorehouseToPersonalInventory(Player, oak, 1,
            "argalach castle", operationId(2)));
    ExpectEq(1, getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseIsIndependentOfLeasedPortWarehouseStock()
{
    completeWarehouseConstruction();
    Player->initializeTrader();
    Player->addCash(200);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"),
        "The independent port warehouse should be leaseable");
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, oak, 3,
        "Eledhel"), "The leased port warehouse should accept stock");
    addMaterial(oak, 2);

    ExpectTrue(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 2,
            "argalach castle", operationId(1)),
        "Domain storehouse deposits should not depend on port leases");
    mapping port = Player->getWarehouse("Eledhel");
    mapping domain = getService("domain")->getDomainStorehouse(Player,
        "argalach castle");
    ExpectEq(3, port["inventory"][oak]);
    ExpectEq(2, domain["inventory"][oak]);

    ExpectTrue(getService("domain")->
        transferDomainStorehouseToPersonalInventory(Player, oak, 1,
            "argalach castle", operationId(2)),
        "Domain storehouse withdrawals should not depend on port leases");
    port = Player->getWarehouse("Eledhel");
    domain = getService("domain")->getDomainStorehouse(Player,
        "argalach castle");
    ExpectEq(3, port["inventory"][oak]);
    ExpectEq(1, domain["inventory"][oak]);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseTransfersRequireTheHoldingOwner()
{
    completeWarehouseConstruction();
    object otherPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    otherPlayer.Name("anotherplayer");
    object material = addMaterial(oak, 1);

    ExpectFalse(getService("domain")->hasDomainStorehouse(otherPlayer,
        "argalach castle"));
    ExpectFalse(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(otherPlayer, oak, 1,
            "argalach castle", operationId(1)));
    ExpectEq(1, material->query("quantity"));
    destruct(otherPlayer);
}

/////////////////////////////////////////////////////////////////////////////
void StorehousePortLinkRejectsUnauthorizedUnanchoredAndUnleasedTargets()
{
    ExpectTrue(seedStorehouseStock(iron, 1, 55));
    Player->initializeTrader();
    Player->addCash(2000);
    object warehouseService = getService("warehouse");
    object service = getService("domain");

    ExpectFalse(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "An authored warehouse cannot be linked before its lease is active");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 1, "argalach castle", operationId(56), "Eledhel"),
        "An unleased warehouse cannot receive a transfer");
    ExpectFalse(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Unknown Port"),
        "A warehouse outside the authored port registry is unauthorized");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 1, "argalach castle", operationId(57), "Unknown Port"));

    ExpectTrue(warehouseService->leaseWarehouse(Player, "Adurin"));
    ExpectFalse(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Adurin"),
        "A leased but unanchored port is not a valid destination");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 1, "argalach castle", operationId(58), "Adurin"));

    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));
    mapping warehouse = Player->getWarehouseState("Eledhel");
    warehouse["rent paid"] = time() - 1;
    ExpectTrue(Player->setWarehouseState("Eledhel", warehouse));
    ExpectFalse(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "An expired lease cannot be linked");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 1, "argalach castle", operationId(59), "Eledhel"),
        "An expired lease cannot receive a transfer");
}

/////////////////////////////////////////////////////////////////////////////
void StorehousePortTransferPreservesCommodityIdentityAndReceiptTerms()
{
    ExpectTrue(seedStorehouseStock(iron, 5, 60));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    object service = getService("domain");
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));

    string request = operationId(61);
    ExpectTrue(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 3, "argalach castle", request, "Eledhel"));
    ExpectTrue(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 3, "argalach castle", request, "Eledhel"),
        "Replaying an identical receipt must not transfer stock twice");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 4, "argalach castle", request, "Eledhel"),
        "A receipt cannot be replayed with a different quantity");
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 3, "argalach castle", request, "Adurin"),
        "A receipt cannot be replayed against a different port");

    mapping state = service->getDomainStorehouse(Player,
        "argalach castle");
    mapping warehouse = Player->getWarehouse("Eledhel");
    mapping receipt = state["transfer receipts"][request];
    ExpectEq(2, state["inventory"][iron]);
    ExpectEq(3, warehouse["inventory"][iron]);
    ExpectEq(iron, receipt["item"]);
    ExpectEq("Eledhel", receipt["port"]);
    ExpectEq("port transfer", receipt["direction"]);
    ExpectEq("Eledhel",
        state["pending selector action"]["port"]);
}

/////////////////////////////////////////////////////////////////////////////
void StorehousePortTransferEnforcesWarehouseCapacity()
{
    ExpectTrue(seedStorehouseStock(iron, 2, 70));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, iron,
        10000, "Eledhel"));
    object service = getService("domain");
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));

    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 1, "argalach castle", operationId(71), "Eledhel"));
    ExpectEq(2, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(10000,
        Player->getWarehouse("Eledhel")["inventory"][iron]);
}

/////////////////////////////////////////////////////////////////////////////
void StorehousePortTransferSaveFailureRestoresBothLedgers()
{
    ExpectTrue(seedStorehouseStock(iron, 5, 80));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, iron, 2,
        "Eledhel"));
    object service = getService("domain");
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));

    string request = operationId(81);
    mapping storehouse;
    mapping receipts;
    Player->failPersonalWarehouseTransferPersistenceForTest(1);
    ExpectFalse(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 3, "argalach castle", request, "Eledhel"));
    ExpectEq(5, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(2,
        Player->getWarehouse("Eledhel")["inventory"][iron]);
    storehouse = service->getDomainStorehouse(Player, "argalach castle");
    receipts = mappingp(storehouse["transfer receipts"]) ?
        storehouse["transfer receipts"] : ([]);
    ExpectFalse(member(receipts, request));
    ExpectTrue(service->domainStorehouseTransferNeedsReconnect(Player));

    Player->resetPlayerSaveOutcomeForTest();
    ExpectTrue(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 3, "argalach castle", request, "Eledhel"));
    ExpectEq(2, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(5,
        Player->getWarehouse("Eledhel")["inventory"][iron]);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseSelectorExposesPortLinkAndLedgerTransferActions()
{
    ExpectTrue(seedStorehouseStock(iron, 2, 90));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    string option = findTaskOption(getService("domain")->getTaskMenu(Player,
        "argalach castle"), "domain storehouse");
    TaskSelector->initiateSelector(Player);
    command(option, Player);

    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/domainStorehouseSelector.c")
        {
            StorehouseSelector = item;
        }
    }
    ExpectTrue(objectp(StorehouseSelector));
    StorehouseSelector->applySelection(
        findStorehouseOption("Configure Port Warehouse Link"));
    StorehouseSelector->applySelection(findStorehouseOption("Eledhel"));
    ExpectEq("Eledhel", getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["port link"]);

    StorehouseSelector->applySelection(
        findStorehouseOption("Transfer Materials to Port Warehouse"));
    StorehouseSelector->applySelection(findStorehouseOption("Iron"));
    StorehouseSelector->applySelection(findStorehouseOption("2 units"));
    ExpectFalse(member(getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"], iron));
    ExpectEq(2, Player->getWarehouse("Eledhel")["inventory"][iron]);
    ExpectSubStringMatch("No cargo was hauled",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void StorehousePortTransferRecoveryReplaysReceiptWithoutMovingStockAgain()
{
    ExpectTrue(seedStorehouseStock(iron, 2, 100));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    object service = getService("domain");
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));
    string request = operationId(101);
    ExpectTrue(service->transferDomainStorehouseToPortForPlayer(Player,
        iron, 2, "argalach castle", request, "Eledhel"));

    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(Player->snapshotDomainsForTest());
    restored->restoreTraderForTest(Player->snapshotTraderForTest());
    StorehouseSelector = clone_object(
        "/lib/modules/domains/domainStorehouseSelector.c");
    StorehouseSelector->setLocation("argalach castle");
    move_object(StorehouseSelector, restored);
    StorehouseSelector->initiateSelector(restored);

    string recoveryOption =
        findStorehouseOption("Recover Previous Transfer");
    ExpectTrue(recoveryOption != "0");
    StorehouseSelector->applySelection(recoveryOption);
    ExpectFalse(member(service->getDomainStorehouse(restored,
        "argalach castle")["inventory"], iron));
    ExpectEq(2, restored->getWarehouse("Eledhel")["inventory"][iron]);
    ExpectFalse(member(service->getDomainStorehouse(restored,
        "argalach castle"), "pending selector action"));

    destruct(StorehouseSelector);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseVehicleTransferUsesStableReceiptAcrossRestore()
{
    ExpectTrue(seedStorehouseStock(iron, 3, 110));
    object vehicle = addHoldingWagon();
    string vehicleId = Player->getTraderVehicleId(vehicle);
    string request = operationId(111);
    object service = getService("domain");

    ExpectTrue(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 2, "argalach castle", request, vehicleId));
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(2, vehicle->getCargoQuantity(iron));

    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(Player->snapshotDomainsForTest());
    restored->restoreTraderForTest(Player->snapshotTraderForTest());
    object restoredVehicle = restored->getTraderVehicleById(vehicleId);
    ExpectTrue(objectp(restoredVehicle));
    ExpectTrue(service->transferDomainStorehouseToVehicleForPlayer(restored,
        iron, 2, "argalach castle", request, vehicleId));
    ExpectEq(2, restoredVehicle->getCargoQuantity(iron));
    ExpectEq(1, service->getDomainStorehouse(restored,
        "argalach castle")["inventory"][iron]);
    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(restored,
        iron, 1, "argalach castle", request, vehicleId),
        "A replay receipt must reject a changed quantity");
    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(restored,
        iron, 2, "argalach castle", request, vehicleId + "-different"),
        "A replay receipt must bind to the original fleet ID");

    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseVehicleLoadingRequiresLocalRouteAndCapacity()
{
    ExpectTrue(seedStorehouseStock(iron, 3, 115));
    object wagon = addHoldingWagon();
    object distantWagon = makeCargoVehicle("wagon", "distant location");
    object barge = makeCargoVehicle("barge", "argalach castle");
    object caravel = makeCargoVehicle("caravel", "argalach castle");
    int startingCargo = wagon->getCapacity() - 1;
    wagon->addCargo(iron, startingCargo);
    object service = getService("domain");

    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 2, "argalach castle", operationId(116),
        Player->getTraderVehicleId(wagon)),
        "A transfer must not exceed the vehicle's remaining capacity");
    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 1, "argalach castle", operationId(117),
        Player->getTraderVehicleId(distantWagon)),
        "A vehicle at another location cannot receive holding stock");
    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 1, "argalach castle", operationId(118),
        Player->getTraderVehicleId(barge)),
        "River craft cannot use Argalen's maritime routes");
    ExpectTrue(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 1, "argalach castle", operationId(119),
        Player->getTraderVehicleId(caravel)),
        "A holding storehouse can load a vessel supported by its port");
    ExpectEq(2, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(startingCargo, wagon->getCargoQuantity(iron));
    ExpectEq(0, distantWagon->getCargoQuantity(iron));
    ExpectEq(0, barge->getCargoQuantity(iron));
    ExpectEq(1, caravel->getCargoQuantity(iron));
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenStorehouseCargoCanSailToMinlach()
{
    Player->initializeTrader();
    Player->setCurrentLocation("argalach castle");
    Player->addCash(5000);
    ExpectTrue(seedStorehouseStock(oak, 1, 120));

    object caravel = makeCargoVehicle("caravel", "argalach castle");
    object domainService = getService("domain");
    string transferId = operationId(121);
    ExpectTrue(domainService->transferDomainStorehouseToVehicleForPlayer(
        Player, oak, 1, "argalach castle", transferId,
        Player->getTraderVehicleId(caravel)));
    ExpectEq(0, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
    ExpectEq(1, caravel->getCargoQuantity(oak));

    object argalenPort = getService("trading")->getPort("argalach castle");
    mapping routeInfo = argalenPort->getTradeRoutes()["Minlach"] + ([]);
    routeInfo["danger"] = 0;
    int departureMinute = getService("environment")->worldMinute();
    string journeyId = operationId(122);
    object travelService = getService("travel");
    ExpectTrue(travelService->beginJourney(Player, journeyId,
        "argalach castle", "Minlach", routeInfo, 0, caravel, ([])));
    mapping journey = Player->getTravelJourneyState();
    ExpectEq(departureMinute + (3 * 1440), journey["arrival minute"],
        "The authored Argalen-Minlach route keeps its three-day duration");

    Player->setCurrentLocation("Minlach");
    caravel->setLocation("Minlach");
    ExpectFalse(travelService->completeJourney(Player, journeyId, 1),
        "Cargo cannot arrive before the authored route duration elapses");
    journey = Player->getTravelJourneyState();
    ExpectEq("departed", journey["status"],
        "An early arrival attempt must leave the journey in transit");
    ExpectEq(1, caravel->getCargoQuantity(oak),
        "An early arrival attempt must preserve the loaded cargo");
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenStorehouseCargoCanBeDispatchedToEledhel()
{
    Player->initializeTrader();
    Player->setCurrentLocation("argalach castle");
    ExpectTrue(seedStorehouseStock(oak, 1, 123));
    ExpectTrue(leasePortWarehouse("Eledhel"));

    object caravel = makeCargoVehicle("caravel", "argalach castle");
    object domainService = getService("domain");
    string vehicleId = Player->getTraderVehicleId(caravel);
    string transferId = operationId(124);
    ExpectTrue(domainService->transferDomainStorehouseToVehicleForPlayer(
        Player, oak, 1, "argalach castle", transferId, vehicleId));
    ExpectEq(0, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
    ExpectEq(1, caravel->getCargoQuantity(oak));

    object dispatchService = getService("holdingFleetDispatch");
    ExpectTrue(dispatchService->setEncounterForTesting(99, "", ([])));
    VehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    VehicleSelector->setLocation("argalach castle");
    move_object(VehicleSelector, Player);
    VehicleSelector->initiateSelector(Player);
    string dispatchOption = findVehicleOption("Dispatch .* to Eledhel");
    ExpectTrue(dispatchOption != "0",
        "The local fleet menu exposes the registered dispatch route.");
    if (dispatchOption != "0")
    {
        command(dispatchOption, Player);
    }
    mapping dispatches =
        dispatchService->getOwnerHoldingFleetDispatches(Player);
    string requestId;
    mapping started;
    foreach (string id, mapping dispatch in dispatches)
    {
        if (dispatch["destination"] == "Eledhel")
        {
            requestId = id;
            started = dispatch;
        }
    }
    ExpectTrue(stringp(requestId) && sizeof(requestId));
    ExpectEq("in transit", started["status"]);
    ExpectEq("argalach castle", Player->getCurrentLocation());

    int arrivalMinute = started["arrival minute"];
    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(runtimeSnapshot(), arrivalMinute);
    ExpectTrue(due["success"]);
    ExpectEq(1, due["processed"]);
    ExpectEq("arrived", due["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId]["status"]);
    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    caravel = Player->getTraderVehicleById(vehicleId);
    ExpectEq("Eledhel", caravel->getLocation());
    ExpectEq("argalach castle", caravel->query("home location"));

    VehicleSelector->initiateSelector(Player);
    string claimOption = findVehicleOption("Claim delivery at Eledhel");
    ExpectTrue(claimOption != "0",
        "The arrived dispatch exposes its warehouse claim in the fleet menu.");
    if (claimOption != "0")
    {
        command(claimOption, Player);
    }
    mapping warehouse = Player->getWarehouseState("Eledhel");
    caravel = Player->getTraderVehicleById(vehicleId);

    ExpectEq(1, warehouse["inventory"][oak]);
    ExpectEq(0, caravel->getCargoQuantity(oak));
    ExpectEq("argalach castle", Player->getCurrentLocation());
    ExpectEq("delivered",
        dispatchService->getHoldingFleetDispatchStatus(Player,
            requestId)["dispatch"]["status"]);

    Player->setCurrentLocation("Eledhel");
    caravel = Player->getTraderVehicleById(vehicleId);
    ExpectTrue(getService("warehouse")->transferWarehouseToVehicle(Player,
        oak, 1, "Eledhel", caravel),
        "Claimed Argalen cargo should be loadable for a local sale");
    object salePort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    salePort->setPortName("Eledhel");
    salePort->configureLocalMarketItemWithBudget(oak, 0.85, 8, 10, 0,
        1000000);
    object tradingService = getService("trading");
    mapping quote = tradingService->quoteLocalMarketOrder(salePort, oak, 1,
        "sell");
    ExpectTrue(quote["valid"],
        "The isolated Eledhel sale ledger should quote delivered stock");
    int startingCash = tradingService->getTradingCash(Player);
    mapping allocation = ([ "caravel": ([
        "object": caravel,
        "quantity": 1
    ]) ]);
    ExpectTrue(tradingService->processSell(Player, salePort, oak, allocation,
        salePort->getItemPrice(oak)),
        "The delivered stock should settle against Eledhel's market");
    ExpectEq(0, caravel->getCargoQuantity(oak));
    ExpectEq(9, salePort->getLocalMarketStock(oak));
    ExpectTrue(tradingService->getTradingCash(Player) > startingCash);

    destruct(salePort);
}

/////////////////////////////////////////////////////////////////////////////
void QuarryOutputSurvivesReconnectAndSellsAfterAuthoredDispatch()
{
    object domainService = getService("domain");
    object warehouseService = getService("warehouse");
    object tradingService = getService("trading");
    object dispatchService = getService("holdingFleetDispatch");
    string location = "argalach castle";
    string ownerName = sprintf("connected-economy-%d",
        random(1000000000));
    if (objectp(TaskSelector))
    {
        destruct(TaskSelector);
        TaskSelector = 0;
    }
    destruct(Player);
    Player = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    Player.Name(ownerName);
    Player->resetClaimsForTesting();
    Player->addPlayerHolding(location);
    Player->skipDomainSnapshotSaveForTest(1);
    Player->initializeTrader();
    Player->addCash(2000);
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/holdings/basicHoldings.c");
    Player->addCommands();
    ProductionRegion = clone_object("/areas/minlach/surrounding/region.c");
    object room = ProductionRegion->getEnvironment("3x5");
    mapping site = room->getCapturableHarvestSite("granite");
    string siteIdentity = site["site identity"];
    string product = site["product"];
    move_object(Player, room);
    command("harvest tag granite for argalach castle", Player);
    ExpectEq(sprintf("You tag the granite site for %s. Staff it from the "
        "holding's task menu; anyone can still harvest it by hand.\n",
        location), Player->caughtMessage(),
        "The authored quarry should be claimable through the player command");

    object mason = Player->addHenchman(location, ([
        "name": "Connected Economy Mason",
        "gender": "female",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman(location, ([
        "name": "Connected Economy Foreman",
        "gender": "female",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object pickaxe = clone_object(
        "/lib/instances/items/weapons/hammers/pick-axe.c");
    move_object(pickaxe, Player);
    string masonId = mason->rosterId();
    string foremanId = foreman->rosterId();
    ExpectTrue(domainService->assignHenchmanToResourceSiteForPlayer(Player,
        location, siteIdentity, masonId), "Assign the quarry stonemason");
    ExpectTrue(domainService->assignHenchmanToResourceSiteForPlayer(Player,
        location, siteIdentity, foremanId), "Assign the quarry foreman");
    ExpectTrue(domainService->provisionHenchmanForResourceSiteForPlayer(
        Player, location, siteIdentity, masonId),
        "Provision the quarry stonemason");
    Player->setDomainResourceSiteProductionTimeForTest(location, siteIdentity,
        time() - 20 * 3600);

    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();
    mapping productionSnapshot = ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
    mapping production = getService("dueWork")->
        processDueWorkSnapshotForTesting(productionSnapshot,
            getService("environment")->worldMinute());
    ExpectTrue(production["success"]);
    mapping producedOrder =
        production["data"]["holdings"][location]
            ["resource site work orders"][siteIdentity];
    ExpectEq(site["capacity"], producedOrder["stock"]);
    ExpectEq(site["reserve"] - site["capacity"],
        producedOrder["source remaining"]);
    Player->seedDomainResourceSiteWorkOrderForTest(location, siteIdentity,
        producedOrder);

    constructWarehouseForConnectedEconomy();
    ExpectTrue(domainService->transferDomainFacilityStockToStorehouseForPlayer(
        Player, location, product, 3, "connected-quarry-storehouse",
        siteIdentity), "Transfer produced quarry stock to the storehouse");
    ExpectTrue(leasePortWarehouse("Eledhel"),
        "Lease the Eledhel destination warehouse");
    ExpectTrue(domainService->configureDomainStorehousePortForPlayer(Player,
        location, "Eledhel"), "Link the domain storehouse to Eledhel");
    ExpectTrue(domainService->transferDomainStorehouseToPortForPlayer(Player,
        product, 1, location, operationId(126)),
        "Transfer produced stock into the linked Eledhel warehouse");
    ExpectEq(2, domainService->getDomainStorehouse(Player,
        location)["inventory"][product],
        "Two units remain before vehicle loading");

    Player->setCurrentLocation(location);
    object caravel = makeCargoVehicle("caravel", location);
    string vehicleId = Player->getTraderVehicleId(caravel);
    ExpectTrue(domainService->transferDomainStorehouseToVehicleForPlayer(
        Player, product, 1, location, operationId(127), vehicleId),
        "Load produced quarry stock onto the caravel");
    ExpectEq(1, caravel->getCargoQuantity(product),
        "The caravel carries one unit to Eledhel");

    ExpectTrue(dispatchService->setEncounterForTesting(99, "", ([])));
    VehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    VehicleSelector->setLocation(location);
    move_object(VehicleSelector, Player);
    VehicleSelector->initiateSelector(Player);
    string dispatchOption = findVehicleOption("Dispatch .* to Eledhel");
    ExpectTrue(dispatchOption != "0",
        "The authored Argalach route should be available to the caravel");
    if (dispatchOption != "0")
    {
        command(dispatchOption, Player);
    }

    mapping dispatches =
        dispatchService->getOwnerHoldingFleetDispatches(Player);
    string requestId;
    mapping started;
    foreach (string id, mapping dispatch in dispatches)
    {
        if (dispatch["destination"] == "Eledhel")
        {
            requestId = id;
            started = dispatch;
        }
    }
    ExpectTrue(stringp(requestId) && sizeof(requestId));
    ExpectTrue(mappingp(started),
        "Dispatch should persist a route record");
    if (mappingp(started))
    {
        ExpectEq("in transit", started["status"]);
    }
    int arrivalMinute = mappingp(started) ? started["arrival minute"] : 0;

    mapping domainSnapshot = Player->snapshotDomainsForTest();
    mapping traderSnapshot = Player->snapshotTraderForTest();
    object disconnectedPlayer = Player;
    destruct(VehicleSelector);
    VehicleSelector = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name(ownerName);
    Player->addPlayerHolding(location);
    Player->restoreDomainsForTest(domainSnapshot);
    Player->restoreTraderForTest(traderSnapshot);
    destruct(disconnectedPlayer);

    object restoredMason = Player->getHenchmanById(masonId);
    object restoredForeman = Player->getHenchmanById(foremanId);
    ExpectTrue(objectp(restoredMason));
    ExpectTrue(objectp(restoredForeman));
    ExpectEq("harvest site",
        restoredMason->dutyAssignment()["duty"]);
    ExpectEq("harvest site",
        restoredForeman->dutyAssignment()["duty"]);

    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(runtimeSnapshot(), arrivalMinute);
    ExpectTrue(due["success"]);
    ExpectTrue(due["processed"] >= 1,
        "Arrival and eligible production work should be processed");
    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));

    caravel = Player->getTraderVehicleById(vehicleId);
    ExpectEq("Eledhel", caravel->getLocation());
    VehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    VehicleSelector->setLocation(location);
    move_object(VehicleSelector, Player);
    VehicleSelector->initiateSelector(Player);
    string claimOption = findVehicleOption("Claim delivery at Eledhel");
    ExpectTrue(claimOption != "0");
    if (claimOption != "0")
    {
        command(claimOption, Player);
    }
    ExpectEq(2, Player->getWarehouse("Eledhel")["inventory"][product]);
    ExpectEq(0, caravel->getCargoQuantity(product));
    mapping dispatchStatus =
        dispatchService->getHoldingFleetDispatchStatus(Player, requestId);
    ExpectTrue(mappingp(dispatchStatus["dispatch"]),
        "The delivered dispatch should remain queryable");
    if (mappingp(dispatchStatus["dispatch"]))
    {
        ExpectEq("delivered", dispatchStatus["dispatch"]["status"]);
    }

    Player->setCurrentLocation("Eledhel");
    caravel = Player->getTraderVehicleById(vehicleId);
    ExpectTrue(warehouseService->transferWarehouseToVehicle(Player, product,
        1, "Eledhel", caravel), "Load the produced commodity for sale");
    object salePort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    salePort->setPortName("Eledhel");
    salePort->configureLocalMarketItemWithBudget(product, 0.85, 8, 10, 0,
        1000000);
    mapping quote =
        tradingService->quoteLocalMarketOrder(salePort, product, 1, "sell");
    ExpectTrue(quote["valid"]);
    int startingCash = tradingService->getTradingCash(Player);
    mapping allocation = ([ "caravel": ([
        "object": caravel,
        "quantity": 1
    ]) ]);
    ExpectTrue(tradingService->processSell(Player, salePort, product,
        allocation, salePort->getItemPrice(product)),
        "Settle the produced commodity sale at Eledhel");
    ExpectEq(0, caravel->getCargoQuantity(product));
    ExpectEq(9, salePort->getLocalMarketStock(product));
    ExpectEq(1, Player->getWarehouse("Eledhel")["inventory"][product],
        "One unit remains in the warehouse after the sale");
    ExpectTrue(tradingService->getTradingCash(Player) > startingCash);
    destruct(salePort);
}

/////////////////////////////////////////////////////////////////////////////
void FailedStorehouseVehicleSaveRestoresStockAndCargo()
{
    ExpectTrue(seedStorehouseStock(iron, 3, 112));
    object vehicle = addHoldingWagon();
    string vehicleId = Player->getTraderVehicleId(vehicle);
    Player->failPersonalWarehouseTransferPersistenceForTest(1);

    ExpectFalse(getService("domain")->
        transferDomainStorehouseToVehicleForPlayer(Player, iron, 2,
            "argalach castle", operationId(113), vehicleId));
    ExpectEq(3, getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(0, vehicle->getCargoQuantity(iron));
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseSelectorLoadsMaterialsIntoHoldingVehicle()
{
    ExpectTrue(seedStorehouseStock(iron, 3, 114));
    object vehicle = addHoldingWagon();
    StorehouseSelector = clone_object(
        "/lib/modules/domains/domainStorehouseSelector.c");
    StorehouseSelector->setLocation("argalach castle");
    move_object(StorehouseSelector, Player);
    StorehouseSelector->initiateSelector(Player);

    StorehouseSelector->applySelection(
        findStorehouseOption("Load Materials into Vehicle"));
    StorehouseSelector->applySelection(findStorehouseOption("Wagon"));
    StorehouseSelector->applySelection(findStorehouseOption("Iron"));
    StorehouseSelector->applySelection(findStorehouseOption("3 units"));

    ExpectFalse(member(getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"], iron));
    ExpectEq(3, vehicle->getCargoQuantity(iron));
    ExpectSubStringMatch("Loaded 3 units",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void LumberYardAcceptsWoodAndRetainsOtherMaterialsForRecovery()
{
    completeWarehouseConstruction();
    addMaterial(oak, 1);
    addMaterial(iron, 1);
    object service = getService("domain");
    ExpectTrue(service->
        transferPersonalInventoryToDomainStorehouse(Player, oak, 1,
            "argalach castle", operationId(1)));
    ExpectTrue(service->acknowledgeDomainStorehouseTransfer(Player,
        "argalach castle", operationId(1)));
    ExpectTrue(service->
        transferPersonalInventoryToDomainStorehouse(Player, iron, 1,
            "argalach castle", operationId(2)));
    ExpectTrue(service->acknowledgeDomainStorehouseTransfer(Player,
        "argalach castle", operationId(2)));

    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    holding["upgrades"]["storage northwest castle building"]
        ["selected sections"]["storage floorplan"]["selection"] =
        "lumber yard";
    mapping storehouse =
        service->getDomainStorehouse(Player, "argalach castle");
    ExpectTrue(storehouse["active"]);
    ExpectEq("lumber yard", storehouse["floorplan"]);
    ExpectEq(2500, storehouse["capacity"]);
    ExpectFalse(service->hasDomainStorehouse(Player, "argalach castle"),
        "A lumber yard does not supply construction materials");
    ExpectFalse(service->hasRetainedDomainStorehouse(Player,
        "argalach castle"));
    ExpectTrue(leasePortWarehouse("Eledhel"));
    ExpectFalse(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "A lumber yard cannot link a port warehouse");
    ExpectEq(1, storehouse["inventory"][oak]);
    ExpectEq(1, storehouse["inventory"][iron]);
    ExpectTrue(service->isDomainStorehouseMaterialAllowed(Player,
        "argalach castle", oak));
    ExpectFalse(service->isDomainStorehouseMaterialAllowed(Player,
        "argalach castle", iron));

    addMaterial(oak, 1);
    addMaterial(iron, 1);
    ExpectFalse(service->transferPersonalInventoryToDomainStorehouse(Player,
        iron, 1, "argalach castle", operationId(3)),
        "A lumber yard rejects non-wood deposits");
    ExpectEq(1, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[iron]);

    mapping taskMenu = service->getTaskMenu(Player, "argalach castle");
    string yardOption = findTaskOption(taskMenu, "domain storehouse");
    ExpectTrue(yardOption != "0");
    ExpectEq("Manage Lumber Yard", taskMenu[yardOption]["name"]);

    TaskSelector->initiateSelector(Player);
    command(yardOption, Player);
    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/domainStorehouseSelector.c")
        {
            StorehouseSelector = item;
        }
    }
    ExpectTrue(objectp(StorehouseSelector));
    ExpectEq("0", findStorehouseOption("Configure Port Warehouse Link"));
    ExpectEq("0", findStorehouseOption(
        "Transfer Materials to Port Warehouse"));
    StorehouseSelector->applySelection(
        findStorehouseOption("Deposit Personal Materials"));
    string oakOption = findStorehouseOption("Oak");
    ExpectTrue(oakOption != "0");
    ExpectEq("0", findStorehouseOption("Iron"),
        "The selector hides non-wood deposit choices");
    StorehouseSelector->applySelection(oakOption);
    StorehouseSelector->applySelection(findStorehouseOption("1 unit"));
    ExpectEq(2, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
    ExpectEq(0, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[oak]);

    object wagon = addHoldingWagon();
    string vehicleId = Player->getTraderVehicleId(wagon);
    ExpectTrue(service->transferDomainStorehouseToVehicleForPlayer(Player,
        oak, 1, "argalach castle", operationId(6), vehicleId),
        "A lumber yard can load wood into a holding vehicle");
    ExpectTrue(service->acknowledgeDomainStorehouseTransfer(Player,
        "argalach castle", operationId(6)));
    ExpectEq(1, wagon->getCargoQuantity(oak));
    ExpectFalse(service->transferDomainStorehouseToVehicleForPlayer(Player,
        iron, 1, "argalach castle", operationId(5), vehicleId),
        "A lumber yard does not load retained non-wood stock");
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][iron]);
    ExpectEq(0, wagon->getCargoQuantity(iron));

    ExpectTrue(service->transferDomainStorehouseToPersonalInventory(Player,
        iron, 1, "argalach castle", operationId(4)),
        "Previously stored non-wood can still be recovered");
    ExpectTrue(service->acknowledgeDomainStorehouseTransfer(Player,
        "argalach castle", operationId(4)));
    ExpectFalse(member(service->getDomainStorehouse(Player,
        "argalach castle")["inventory"], iron));
    ExpectEq(2, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[iron]);

    holding["upgrades"]["storage northwest castle building"]
        ["selected sections"]["storage floorplan"]["selection"] =
        "warehouse";
    ExpectTrue(service->hasDomainStorehouse(Player, "argalach castle"));
    ExpectTrue(service->isDomainStorehouseMaterialAllowed(Player,
        "argalach castle", iron));
    ExpectTrue(service->getDomainStorehouse(Player,
        "argalach castle")["active"]);
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oak]);
}

/////////////////////////////////////////////////////////////////////////////
void LumberYardStorehouseLedgerSurvivesDomainSnapshotRestore()
{
    completeWarehouseConstruction();
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    holding["upgrades"]["storage northwest castle building"]
        ["selected sections"]["storage floorplan"]["selection"] =
        "lumber yard";
    addMaterial(oak, 3);
    object service = getService("domain");
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 2, "argalach castle", operationId(1)));
    ExpectTrue(service->acknowledgeDomainStorehouseTransfer(Player,
        "argalach castle", operationId(1)));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->Name("restoredstorehouse");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(snapshot);

    mapping state = getService("domain")->getDomainStorehouse(restored,
        "argalach castle");
    ExpectEq(2, state["inventory"][oak]);
    ExpectEq(2500, state["capacity"]);
    ExpectEq("lumber yard", state["floorplan"]);
    ExpectTrue(state["active"]);
    ExpectFalse(service->hasDomainStorehouse(restored, "argalach castle"));
    ExpectTrue(service->isDomainStorehouseMaterialAllowed(restored,
        "argalach castle", oak));
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseDepositReplayAfterRestoreIsIdempotentAndPayloadBound()
{
    completeWarehouseConstruction();
    addMaterial(oak, 3);
    object service = getService("domain");
    string request = operationId(41);

    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 2, "argalach castle", request));
    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->Name("restoreddeposit");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(snapshot);
    addMaterialTo(restored, oak, 1);

    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(restored,
        oak, 2, "argalach castle", request));
    ExpectFalse(service->transferPersonalInventoryToDomainStorehouse(
        restored, oak, 1, "argalach castle", request),
        "An operation ID cannot be replayed with a different payload");
    ExpectEq(2, service->getDomainStorehouse(restored,
        "argalach castle")["inventory"][oak]);
    ExpectEq(1, getService("warehouse")->
        getPersonalWarehouseInventory(restored)[oak]);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseWithdrawalReplayAfterRestoreIsIdempotent()
{
    completeWarehouseConstruction();
    addMaterial(oak, 3);
    object service = getService("domain");
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 3, "argalach castle", operationId(42)));
    string request = operationId(43);
    ExpectTrue(service->transferDomainStorehouseToPersonalInventory(Player,
        oak, 2, "argalach castle", request));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->Name("restoredwithdrawal");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(snapshot);
    addMaterialTo(restored, oak, 2);

    ExpectTrue(service->transferDomainStorehouseToPersonalInventory(restored,
        oak, 2, "argalach castle", request));
    ExpectFalse(service->transferDomainStorehouseToPersonalInventory(
        restored, oak, 1, "argalach castle", request));
    ExpectEq(1, service->getDomainStorehouse(restored,
        "argalach castle")["inventory"][oak]);
    ExpectEq(2, getService("warehouse")->
        getPersonalWarehouseInventory(restored)[oak]);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseSelectorRecoversPendingActionAfterRestore()
{
    completeWarehouseConstruction();
    addMaterial(oak, 2);
    object service = getService("domain");
    string request = operationId(44);
    ExpectTrue(service->transferPersonalInventoryToDomainStorehouse(Player,
        oak, 2, "argalach castle", request));

    mapping snapshot = Player->snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->Name("restoredselector");
    restored->addPlayerHolding("argalach castle");
    restored->restoreDomainsForTest(snapshot);
    StorehouseSelector = clone_object(
        "/lib/modules/domains/domainStorehouseSelector.c");
    StorehouseSelector->setLocation("argalach castle");
    move_object(StorehouseSelector, restored);
    StorehouseSelector->initiateSelector(restored);

    string recoveryOption = findStorehouseOption("Recover Previous Transfer");
    ExpectTrue(recoveryOption != "0");
    StorehouseSelector->applySelection(recoveryOption);
    ExpectEq(2, service->getDomainStorehouse(restored,
        "argalach castle")["inventory"][oak]);
    ExpectFalse(member(service->getDomainStorehouse(restored,
        "argalach castle"), "pending selector action"));

    destruct(StorehouseSelector);
    destruct(restored);
}
