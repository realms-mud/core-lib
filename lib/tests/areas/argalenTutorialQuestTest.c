//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
private mapping playerHoldingsForCampaign(object player)
{
    mapping ret = player->getDomainHoldingsForService();
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int startNpcEnclaveCampaign(object player, string location,
    string unitId, string campaignId)
{
    int ret = getService("domain")->startPlayerNpcEnclaveCampaign(player,
        playerHoldingsForCampaign(player), location, unitId, campaignId,
        player->getDomainUnitRosterForService(location));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int commitNpcEnclaveCampaignOrder(object player, string location,
    string campaignId, string unitId, string order)
{
    int ret = getService("domain")->commitPlayerNpcEnclaveCampaignOrder(
        player, playerHoldingsForCampaign(player), location, campaignId,
        unitId, order, player->getDomainUnitRosterForService(location));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping resolveNpcEnclaveCampaign(object player, string location,
    string campaignId)
{
    mapping ret = getService("domain")->resolvePlayerNpcEnclaveCampaign(
        player, playerHoldingsForCampaign(player), location, campaignId,
        player->getDomainUnitRosterForService(location));
    return ret;
}

private string QuestPath =
    "/areas/argalen-keep/quests/keep-domain-tutorial.c";
private string CraftingQuestPath =
    "/areas/argalen-keep/quests/crafting-tutorial.c";
private object Player;
private object Reconnected;
private object Database;
private object Lord;
private object Room;
private object OtherRoom;
private object HarvestRoom;
private object ResourceSiteRegion;
private object ResourceSiteRoom;
private object MarketPort;
private object ShipmentPort;
private object BuildSelector;
private object BankTransactionSelector;
private object WarehouseTransferSelector;
private object FacilityStockSelector;
private object VehicleCrewSelector;
private object ContractsSelector;
private object VehicleManagementSelector;
private object TravelEventSelector;
private object TravelConfirmSelector;
private object *DraftWorkers = ({});
private object *DraftMaterials = ({});

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    ignoreList += ({ "completeKeepDraft", "beginTutorial" });
    ignoreList += ({ "findOptionByText", "completeResourceSiteTutorial",
        "completeMarketTradeTutorial", "completeBankTransactionTutorial",
        "completePlayerLedShipmentTutorial",
        "playerHoldingsForCampaign", "startNpcEnclaveCampaign",
        "commitNpcEnclaveCampaignOrder", "resolveNpcEnclaveCampaign" });
    Database = clone_object(
        "/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    dataAccess->savePlayerData(Database->Gorthaur());
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void TearDown()
{
    if (objectp(Database))
    {
        destruct(Database);
    }
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    getService("domain")->resetNpcEnclaveForTesting();
    Player = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    Player->Name(sprintf("KeepTutorial%d", time()));
    Player->resetClaimsForTesting();
    Player->Race("human");
    Player->addCommands();
    Player->addPlayerHolding("eledhel trading post");
    Player->colorConfiguration("none");
    Room = clone_object(
        "/lib/tests/support/environment/fakeEnvironment.c");
    OtherRoom = clone_object(
        "/lib/tests/support/environment/fakeEnvironment.c");
    Lord = clone_object(
        "/areas/argalen-keep/characters/lord-argalen/lord-argalen.c");
    move_object(Lord, Room);
    move_object(Player, Room);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Reconnected))
    {
        destruct(Reconnected);
    }
    if (objectp(MarketPort))
    {
        destruct(MarketPort);
    }
    if (objectp(ShipmentPort))
    {
        destruct(ShipmentPort);
    }
    if (objectp(BuildSelector))
    {
        destruct(BuildSelector);
    }
    if (objectp(TravelEventSelector))
    {
        destruct(TravelEventSelector);
    }
    if (objectp(TravelConfirmSelector))
    {
        destruct(TravelConfirmSelector);
    }
    if (objectp(WarehouseTransferSelector))
    {
        destruct(WarehouseTransferSelector);
    }
    if (objectp(FacilityStockSelector))
    {
        destruct(FacilityStockSelector);
    }
    if (objectp(VehicleCrewSelector))
    {
        destruct(VehicleCrewSelector);
    }
    if (objectp(ContractsSelector))
    {
        destruct(ContractsSelector);
    }
    if (objectp(VehicleManagementSelector))
    {
        destruct(VehicleManagementSelector);
    }
    if (objectp(BankTransactionSelector))
    {
        destruct(BankTransactionSelector);
    }
    foreach (object worker in DraftWorkers)
    {
        if (objectp(worker))
        {
            destruct(worker);
        }
    }
    foreach (object material in DraftMaterials)
    {
        if (objectp(material))
        {
            destruct(material);
        }
    }
    if (objectp(Player))
    {
        Player->resetNpcEnclaveForTest();
        destruct(Player);
    }
    if (objectp(Lord))
    {
        destruct(Lord);
    }
    if (objectp(Room))
    {
        destruct(Room);
    }
    if (objectp(OtherRoom))
    {
        destruct(OtherRoom);
    }
    if (objectp(HarvestRoom))
    {
        destruct(HarvestRoom);
    }
    if (objectp(ResourceSiteRegion))
    {
        destruct(ResourceSiteRegion);
    }
    DraftWorkers = ({});
    DraftMaterials = ({});
}

/////////////////////////////////////////////////////////////////////////////
private mapping completeKeepDraft()
{
    mapping selectedMaterials = ([
        "stone": "granite",
        "wood": "pine",
        "metal": "iron"
    ]);
    mapping selectedSections = ([
        "central stone tower": ([
            "selection": "Octagonal Stone Tower",
            "materials": selectedMaterials + ([])
        ]),
        "main stone keep": ([
            "selection": "Tall Square Stone Keep",
            "materials": selectedMaterials + ([ "textile": "linen" ])
        ]),
        "stone battlement": ([
            "selection": "Simple Stone Battlement",
            "materials": selectedMaterials + ([])
        ])
    ]);
    mapping assignedWorkers = ([]);
    string *workerTypes = ({
        "stonemason", "carpenter", "foreman", "blacksmith", "architect"
    });
    int *workerCounts = ({ 10, 3, 1, 1, 1 });
    object service = getService("domain");

    for (int i = 0; i < sizeof(workerTypes); i++)
    {
        mapping workers = ([]);
        for (int workerNumber = 0; workerNumber < workerCounts[i];
            workerNumber++)
        {
            mapping workerData = service->getRandomHenchman(
                workerTypes[i], "apprentice", 1, 100);
            object worker = Player->addHenchman("argalach castle",
                workerData);
            DraftWorkers += ({ worker });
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

    string *materialPaths = ({
        "/lib/instances/items/materials/stone/granite.c",
        "/lib/instances/items/materials/wood/pine.c",
        "/lib/instances/items/materials/metal/iron.c",
        "/lib/instances/items/materials/textile/linen.c"
    });
    int *materialQuantities = ({ 1000, 200, 50, 20 });
    for (int i = 0; i < sizeof(materialPaths); i++)
    {
        object material = clone_object(materialPaths[i]);
        material->set("quantity", materialQuantities[i]);
        move_object(material, Player);
        DraftMaterials += ({ material });
    }

    return ([
        "type": "keep",
        "name": "stone keep",
        "selected sections": selectedSections,
        "assigned workers": assignedWorkers
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private int beginTutorial()
{
    return load_object(
        "/areas/argalen-keep/quests/resident-events.c")->receiveEvent(
            Lord, "beginKeepTutorial", Player);
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string result = "0";
    string message = Player->caughtMessage();
    string *lines = stringp(message) && sizeof(message) ?
        explode(message, "\n") : ({});
    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), searchText)))
        {
            result = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private void completeBankTransactionTutorial(string type, string optionText,
    string expectedState)
{
    BankTransactionSelector = clone_object(
        "/lib/modules/domains/trading/selectors/"
            "bankTransactionSelector.c");
    BankTransactionSelector->setTransactionType(type);
    move_object(BankTransactionSelector, Player);
    Player->resetCatchList();
    BankTransactionSelector->initiateSelector(Player);
    string option = findOptionByText(optionText);
    ExpectTrue(option != "0", sprintf("The %s option is available", type));
    if (option != "0")
    {
        command(option, Player);
    }
    ExpectEq(expectedState, Player->questState(QuestPath),
        sprintf("A successful %s advances the banking lesson", type));
    destruct(BankTransactionSelector);
    BankTransactionSelector = 0;
}

/////////////////////////////////////////////////////////////////////////////
private void completeMarketTradeTutorial(object market, object vehicle,
    string item)
{
    mapping quote = getService("trading")->quoteLocalMarketOrder(
        market, item, 2, "buy");
    mapping allocation = ([ vehicle->query("name"):([
        "object": vehicle,
        "quantity": 2
    ]) ]);

    ExpectTrue(getService("trading")->processLocalMarketOrder(
        Player, market, quote["id"], allocation), Player->caughtMessage());
    ExpectEq("trade sale", Player->questState(QuestPath),
        "A completed purchase opens the local sale lesson");
    mapping sellQuote = getService("trading")->quoteLocalMarketOrder(
        market, item, 1, "sell");
    mapping sellAllocation = ([ vehicle->query("name"):([
        "object": vehicle,
        "quantity": 1
    ]) ]);
    ExpectTrue(mappingp(sellQuote), "The market quotes an actual sale");
    ExpectTrue(getService("trading")->processLocalMarketOrder(
        Player, market, sellQuote["id"], sellAllocation),
        Player->caughtMessage());
    ExpectEq(1, vehicle->getCargoQuantity(item),
        "The sale removes only the sold commodity from the vehicle");
    ExpectEq("bank", Player->questState(QuestPath),
        "A completed sale opens the banking lesson");
}

/////////////////////////////////////////////////////////////////////////////
private void completePlayerLedShipmentTutorial(object vehicle, string item,
    string origin)
{
    ShipmentPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    string shipmentDestination = sprintf("Tutorial Shipment Port %d",
        random(1000000000));
    ShipmentPort->setPortName(shipmentDestination);
    ShipmentPort->configureLocalMarketItemWithBudget(item, 1.0, 8, 10, 0,
        1000000);
    getService("trading")->registerPort(ShipmentPort);
    TravelConfirmSelector = clone_object(
        "/lib/modules/domains/trading/selectors/"
            "travelConfirmSelector.c");
    TravelConfirmSelector->setDestination(shipmentDestination);
    TravelConfirmSelector->setRouteInfo(([
        "type": "maritime",
        "days": 0,
        "danger": 0,
        "destination anchor": ""
    ]));
    TravelConfirmSelector->setTravelCost(0);
    move_object(TravelConfirmSelector, Player);
    Player->setCurrentLocation(origin);
    vehicle->setLocation(origin);
    Player->resetCatchList();
    TravelConfirmSelector->initiateSelector(Player);
    string shipmentOption = findOptionByText("Ship 1 units of");
    ExpectTrue(shipmentOption != "0",
        "The travel selector offers the loaded commodity for sale shipment");
    if (shipmentOption != "0")
    {
        command(shipmentOption, Player);
        ExpectEq("trade shipment", Player->questState(QuestPath),
            "Selecting a shipment does not count as a completed delivery");
        string confirmShipment = findOptionByText("Confirm Shipment to");
        ExpectTrue(confirmShipment != "0",
            "The player must confirm the quoted sale shipment");
        if (confirmShipment != "0")
        {
            command(confirmShipment, Player);
        }
    }
    mapping shipmentJourney = Player->getTravelJourneyState();
    ExpectEq("arrived", shipmentJourney["status"],
        "The shipment journey is durably marked arrived");
    ExpectEq("complete", shipmentJourney["hauling order"]["status"],
        "The destination market settles the approved cargo");
    ExpectEq("mining production", Player->questState(QuestPath),
        "Only the completed, saved market shipment advances the lesson");
    ExpectEq(0, vehicle->getCargoQuantity(item),
        "The approved sale removes the commodity from vehicle cargo");

    vehicle->setLocation(origin);
    Player->setCurrentLocation(origin);
    destruct(TravelConfirmSelector);
    TravelConfirmSelector = 0;
}

/////////////////////////////////////////////////////////////////////////////
private void completeResourceSiteTutorial(object miner, object foreman)
{
    object domainService = getService("domain");
    ExpectTrue(domainService->releaseHenchmanFromFacilityWorkOrderForPlayer(
        Player, "argalach castle", miner->rosterId()));
    ExpectTrue(domainService->releaseHenchmanFromFacilityWorkOrderForPlayer(
        Player, "argalach castle", foreman->rosterId()));
    ResourceSiteRegion = clone_object(
        "/areas/argalen-keep/surrounding/region.c");
    ResourceSiteRoom = ResourceSiteRegion->getEnvironment("16x4");
    mapping resourceSite =
        ResourceSiteRoom->getCapturableHarvestSite("gold ore");
    ExpectTrue(mappingp(resourceSite),
        "The Keep's authored gold vein supports resource-site capture");
    move_object(Player, ResourceSiteRoom);
    command("harvest tag gold ore for argalach castle", Player);
    ExpectEq("resource site production", Player->questState(QuestPath),
        "A successful claim advances to the staffing lesson");

    object resourceTaskSelector =
        clone_object("/lib/modules/domains/taskSelector.c");
    resourceTaskSelector->setLocation("argalach castle");
    move_object(resourceTaskSelector, Player);
    resourceTaskSelector->initiateSelector(Player);
    mapping resourceTaskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string resourceMinerAssignment = 0;
    string resourceForemanAssignment = 0;
    foreach (string key, mapping option in resourceTaskMenu)
    {
        if (option["type"] == "assign resource site" &&
            option["site identity"] == resourceSite["site identity"] &&
            option["roster id"] == miner->rosterId())
        {
            resourceMinerAssignment = key;
        }
        else if (option["type"] == "assign resource site" &&
            option["site identity"] == resourceSite["site identity"] &&
            option["roster id"] == foreman->rosterId())
        {
            resourceForemanAssignment = key;
        }
    }
    ExpectTrue(stringp(resourceMinerAssignment));
    ExpectTrue(stringp(resourceForemanAssignment));
    command(resourceMinerAssignment, Player);
    ExpectEq("resource site production", Player->questState(QuestPath),
        "One worker does not start resource production");
    resourceTaskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    resourceForemanAssignment = 0;
    foreach (string key, mapping option in resourceTaskMenu)
    {
        if (option["type"] == "assign resource site" &&
            option["site identity"] == resourceSite["site identity"] &&
            option["roster id"] == foreman->rosterId())
        {
            resourceForemanAssignment = key;
        }
    }
    ExpectTrue(stringp(resourceForemanAssignment));
    command(resourceForemanAssignment, Player);
    ExpectEq("resource site logistics", Player->questState(QuestPath),
        "The assigned miner and foreman start the finite site order");
    destruct(resourceTaskSelector);

    ExpectTrue(Player->setDomainResourceSiteProductionTimeForTest(
        "argalach castle", resourceSite["site identity"],
        time() - 20 * 3600));
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);
    mapping capturedStock = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", resourceSite["site identity"]);
    ExpectTrue(capturedStock["stock"] > 0);
    string capturedProduct = capturedStock["product"];
    int capturedWarehouseStock =
        Player->getWarehouse("Eledhel")["inventory"][capturedProduct];
    FacilityStockSelector = clone_object(
        "/lib/modules/domains/facilityStockSelector.c");
    FacilityStockSelector->setLocation("argalach castle");
    FacilityStockSelector->setResourceSiteIdentity(
        resourceSite["site identity"]);
    move_object(FacilityStockSelector, Player);
    FacilityStockSelector->initiateSelector(Player);
    string configureSiteOption =
        findOptionByText("Configure Port Warehouse Link");
    ExpectTrue(configureSiteOption != "0");
    FacilityStockSelector->applySelection(configureSiteOption);
    string sitePortOption = findOptionByText("Eledhel");
    ExpectTrue(sitePortOption != "0");
    FacilityStockSelector->applySelection(sitePortOption);
    FacilityStockSelector->applySelection("3");
    string capturedUnitOption = findOptionByText("1 unit");
    ExpectTrue(capturedUnitOption != "0");
    FacilityStockSelector->applySelection(capturedUnitOption);
    ExpectEq("crew assignment", Player->questState(QuestPath),
        "Transferred resource-site stock opens vehicle crew training");
    ExpectEq(capturedWarehouseStock + 1,
        Player->getWarehouse("Eledhel")["inventory"][capturedProduct]);
    destruct(FacilityStockSelector);
    FacilityStockSelector = 0;
    move_object(Player, Room);
}

/////////////////////////////////////////////////////////////////////////////
void KeepTutorialIsOptionalAndResumesWithoutGrantingResources()
{
    object residents = load_object(
        "/areas/argalen-keep/quests/resident-events.c");
    object alana = clone_object(
        "/areas/argalen-keep/characters/alana/alana.c");
    int cash = Player->getCash();
    int research = Player->researchPoints();
    string *holdings = Player->getPlayerHoldingLocations() + ({});

    move_object(alana, Room);
    ExpectTrue(residents->receiveEvent(alana, "beginKeepTutorial", Player),
        "The resident event is handled without accepting another resident");
    ExpectFalse(Player->questState(QuestPath),
        "Another Keep resident cannot start this lesson");
    move_object(Player, OtherRoom);
    ExpectFalse(residents->receiveEvent(Lord, "beginKeepTutorial", Player),
        "The lesson cannot be started from another room");
    move_object(Player, Room);

    ExpectTrue(residents->receiveEvent(Lord, "beginKeepTutorial", Player),
        "The owner can opt in through Lord Argalen");
    ExpectFalse(Player->questState(QuestPath),
        "The lesson is not started without the Keep");
    ExpectFalse(Player->beginQuest(QuestPath),
        "The player module also enforces Keep ownership");
    Player->addPlayerHolding("argalen keep");
    ExpectTrue(beginTutorial());
    ExpectEq("domain management", Player->questState(QuestPath));

    ExpectTrue(residents->receiveEvent(Lord, "resumeKeepTutorial", Player));
    ExpectEq("domain management", Player->questState(QuestPath));
    ExpectTrue(residents->receiveEvent(Lord, "beginKeepTutorial", Player));
    ExpectEq(holdings, Player->getPlayerHoldingLocations() -
        ({ "argalen keep" }));
    ExpectEq(cash, Player->getCash());
    ExpectEq(research, Player->researchPoints());

    destruct(alana);
}

/////////////////////////////////////////////////////////////////////////////
void KeepOwnerCanOpenDomainManagementFromLordConversation()
{
    Player->addPlayerHolding("argalen keep");
    ExpectTrue(command("talk to Lord Argalen", Player));

    string option = findOptionByText(
        "I would like to manage Argalen Keep.");
    ExpectTrue(option != "0",
        "Lord Argalen offers the ordinary domain management entry");
    if (option != "0")
    {
        ExpectTrue(command(option, Player));
    }

    ExpectSubStringMatch("Domain Management.*Main Menu",
        implode(Player->caughtMessages(), " "));
    ExpectTrue(member(Player->getPlayerHoldingLocations(),
        "argalen keep") >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void NonOwnerCannotOpenDomainManagementFromLordConversation()
{
    ExpectTrue(command("talk to Lord Argalen", Player));

    string option = findOptionByText(
        "I would like to manage Argalen Keep.");
    ExpectTrue(option != "0",
        "The authored entry is available to exercise its owner check");
    if (option != "0")
    {
        ExpectTrue(command(option, Player));
    }

    string messages = implode(Player->caughtMessages(), " ");
    ExpectSubStringMatch("Only the owner of Argalen Keep", messages);
    ExpectEq(0, sizeof(regexp(({ messages }),
        "Domain Management.*Main Menu")));
    ExpectFalse(member(Player->getPlayerHoldingLocations(),
        "argalen keep") >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void StandaloneCraftingTutorialRequiresResearchHarvestAndCrafting()
{
    object conversation = load_object(
        "/areas/argalen-keep/characters/lord-argalen/"
            "startingConversation.c");
    ExpectTrue(conversation->speakMessage(
        "first conversation", Player, Lord));
    ExpectTrue(conversation->speakMessage(
        "crafting lessons", Player, Lord),
        "The crafting topic begins the standalone lesson");
    ExpectEq("research", Player->questState(CraftingQuestPath));

    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"),
        "The player learns common wood through normal research");
    ExpectEq("materials", Player->questState(CraftingQuestPath));

    object axe = clone_object("/lib/instances/items/weapons/axes/axe.c");
    move_object(axe, Player);
    command("wield axe", Player);
    Player->addSkillPoints(30);
    Player->advanceSkill("forestry", 5);
    HarvestRoom = clone_object(
        "/lib/tests/support/environment/harvestRoom.c");
    move_object(Player, HarvestRoom);

    command("harvest oak", Player);
    ExpectEq("materials", Player->questState(CraftingQuestPath),
        "One harvested unit is not enough for the material lesson");
    command("harvest oak", Player);
    ExpectEq("materials", Player->questState(CraftingQuestPath));
    command("harvest oak", Player);
    ExpectEq("crafting", Player->questState(CraftingQuestPath),
        "The lesson advances only after carrying three harvested oak");

    object notOakCraft = clone_object(
        "/lib/instances/items/instruments/woodwind/flute.c");
    notOakCraft->set("crafting materials", ([
        "body": ([ "wood": "koa" ])
    ]));
    Player->itemBeingCrafted(notOakCraft);
    Player->completeCrafting();
    ExpectEq("crafting", Player->questState(CraftingQuestPath),
        "A completed recipe using another wood does not count");

    object oakCraft = clone_object(
        "/lib/instances/items/instruments/woodwind/flute.c");
    oakCraft->set("crafting materials", ([
        "body": ([ "wood": "oak" ])
    ]));
    Player->itemBeingCrafted(oakCraft);
    Player->completeCrafting();
    ExpectEq("completed", Player->questState(CraftingQuestPath),
        "The completed crafting action must record oak as a recipe material");
}

/////////////////////////////////////////////////////////////////////////////
void RealActionsProgressAndResumeTheKeepTutorial()
{
    Player->addPlayerHolding("argalen keep");
    Player->addPlayerHolding("argalach castle");
    ExpectTrue(beginTutorial());
    ExpectTrue(Player->questIsActive(QuestPath),
        "The tutorial remains active before its first action");
    ExpectEq("domain management", Player->questState(QuestPath),
        "The tutorial starts at domain management");

    mapping draft = completeKeepDraft();
    BuildSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    BuildSelector->setLocation("argalach castle");
    BuildSelector->setConstructionData(draft);
    move_object(BuildSelector, Player);
    BuildSelector->initiateSelector(Player);
    command("5", Player);
    ExpectTrue(mappingp(Player->getPendingDomainProjects(
        "argalach castle")["keep"]));
    ExpectEq("domain management", Player->questState(QuestPath),
        "A pending construction is not completion");
    ExpectTrue(Player->makeDomainProjectDueForTest("argalach castle", "keep"));
    ExpectEq("stone keep",
        Player->getDomainUpgrades("argalach castle")["keep"]["name"],
        "The pending project is promoted before lesson progression");
    ExpectEq(([]), Player->getPendingDomainProjects("argalach castle"));
    ExpectEq("staff", Player->questState(QuestPath),
        "A completed Keep project advances to domain staffing");

    mapping rosterBeforeReplay = Player->getDomainUnitRoster(
        "argalach castle");
    int unitsBeforeReplay = sizeof(rosterBeforeReplay);
    ExpectEq(7, unitsBeforeReplay,
        "The keep, tower and battlement grant their typed rosters");
    ExpectEq(([]), Player->getDomainUnitProviderGrantIssues(
        "argalach castle"),
        "Every tutorial troop provider must have a typed definition");
    ExpectFalse(Player->makeDomainProjectDueForTest("argalach castle", "keep"));
    ExpectEq(unitsBeforeReplay, sizeof(Player->getDomainUnitRoster(
        "argalach castle")), "A completed project cannot grant units twice");

    mapping savedQuests = Player->snapshotQuestsForTest();
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    mapping savedPlayerData = dataAccess->getPlayerData("gorthaur");
    savedPlayerData["quests"] = savedQuests["quests"];
    dataAccess->savePlayerData(savedPlayerData);
    Reconnected = clone_object("/lib/realizations/player.c");
    Reconnected->restore("gorthaur");
    ExpectEq("staff", Reconnected->questState(QuestPath),
        "The restored quest keeps its staffing lesson");
    destruct(dataAccess);

    mapping compactDomainData = Player->snapshotDomainsForTest();
    compactDomainData["henchmen"] = ([]);
    Player->restoreDomainsForTest(compactDomainData);

    Player->addMoney(250);
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/domains/hiring/basicHiring.c"),
        "The normal research flow grants Basic Hiring");
    ExpectEq("staff", Player->questState(QuestPath),
        "Learning the prerequisite alone does not complete the lesson");
    ExpectTrue(objectp(Player->hireDomainHenchman("argalach castle",
        "engineer", "apprentice")),
        "The player recruits a real worker through the paid hiring flow");
    ExpectEq("staff duties", Player->questState(QuestPath),
        "Successful recruitment opens the staff assignment lesson");

    mapping taskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string assignment = 0;
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "assign duty")
        {
            assignment = key;
        }
    }
    object taskSelector = clone_object(
        "/lib/modules/domains/taskSelector.c");
    taskSelector->setLocation("argalach castle");
    move_object(taskSelector, Player);
    taskSelector->initiateSelector(Player);
    ExpectTrue(stringp(assignment),
        "The newly hired worker has a normal task-menu assignment");
    command(assignment, Player);
    ExpectEq("staff release", Player->questState(QuestPath),
        "Assigning staff opens the release lesson");

    taskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string release = 0;
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "release duty")
        {
            release = key;
        }
    }
    ExpectTrue(stringp(release),
        "The assigned worker can be released through task management");
    command(release, Player);
    ExpectEq("staff reassignment", Player->questState(QuestPath),
        "Releasing staff opens the reassignment lesson");

    taskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    assignment = 0;
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "assign duty")
        {
            assignment = key;
        }
    }
    ExpectTrue(stringp(assignment),
        "The released worker becomes available for a new duty");
    command(assignment, Player);
    ExpectEq("research", Player->questState(QuestPath),
        "Reassigning the worker advances the lesson");
    destruct(taskSelector);

    ExpectFalse(Player->initiateResearch(
        "/lib/tests/support/research/missingTutorialResearch.c"));
    ExpectEq("research", Player->questState(QuestPath),
        "Invalid research leaves the lesson unchanged");

    Player->addSkillPoints(60);
    Player->advanceSkill("carpentry", 2);
    Player->addResearchPoints(20);
    ExpectTrue(Player->initiateResearch(
        "/lib/tests/support/research/testTimedResearchItem.c"));
    ExpectEq("research", Player->questState(QuestPath),
        "Starting timed research does not finish the lesson");
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"),
        "Learn common wood crafting");
    ExpectEq("research", Player->questState(QuestPath),
        "Completing unrelated research cannot finish the lesson");
    Player->advanceSkill("tactics", 2);
    Player->advanceSkill("barter", 2);
    Player->advanceSkill("carpentry", 3);
    Player->advanceSkill("nautical skills", 3);
    Player->advanceSkill("sewing", 3);
    string commercialTree =
        "/lib/instances/research/trading/commercialOperations.c";
    string *availableTrees = Player->availableResearchTrees();
    int hasCommercialTree = 0;
    if (pointerp(availableTrees))
    {
        foreach (string tree in availableTrees)
        {
            if (tree == commercialTree)
            {
                hasCommercialTree = 1;
            }
        }
    }
    ExpectTrue(hasCommercialTree,
        "Barter skill unlocks Commercial Operations");
    ExpectTrue(Player->addResearchTree(commercialTree),
        "Open the Commercial Operations tree");
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/trading/basicCommerce.c"),
        "Opening the tree learns its root");

    string *tutorialResearch = ({
        "/lib/instances/research/domains/construction/basicBuilding.c",
        "/lib/instances/research/domains/holdings/basicHoldings.c",
        "/lib/instances/research/domains/tasks/basicTasks.c",
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        "/lib/instances/research/domains/troops/combat/infantry/root.c",
        "/lib/instances/research/vehicles/craftVehicles.c",
        "/lib/instances/research/vehicles/boats/basic-boatbuilding.c",
        "/lib/instances/research/vehicles/boats/river-vessels.c",
        "/lib/instances/research/vehicles/ships/coastal-sailing-vessels.c",
        "/lib/instances/research/vehicles/vehicleCombatBasics.c",
        "/lib/instances/research/trading/market-analysis.c",
        "/lib/instances/research/trading/cargo-management.c",
        "/lib/instances/research/trading/route-planning.c"
    });
    for (int researchIndex = 0;
        researchIndex < sizeof(tutorialResearch); researchIndex++)
    {
        ExpectTrue(Player->initiateResearch(tutorialResearch[researchIndex]),
            sprintf("Learn tutorial research %s",
                tutorialResearch[researchIndex]));
        if (researchIndex < (sizeof(tutorialResearch) - 1))
        {
            ExpectEq("research", Player->questState(QuestPath),
                "The lesson waits until every required entry is learned");
        }
    }
    ExpectEq("vehicle", Player->questState(QuestPath),
        "Completing the required research advances to vehicle purchase");

    object vehicleService = getService("vehicle");
    object vehicleManagement = getService("vehicleManagement");
    mapping vehicleBlueprint =
        vehicleService->queryVehicleBlueprint("picard");
    string marketName = "eledhel trading post";
    Player->initializeTrader();
    ExpectEq("maritime", vehicleBlueprint["route type"],
        "The tutorial vessel must match its maritime route");
    Player->addCash(-Player->getCash());
    ExpectEq(0, Player->getCash(),
        "The unfunded-purchase check starts with no cash");
    ExpectFalse(vehicleManagement->purchaseVehicle(Player, "picard",
        marketName), "An unfunded vessel purchase is rejected");
    ExpectEq("vehicle", Player->questState(QuestPath),
        "An unfunded vessel purchase leaves the lesson unchanged");

    Player->addCash(vehicleBlueprint["cost"]);
    ExpectTrue(vehicleManagement->purchaseVehicle(Player, "picard",
        marketName));
    ExpectEq("trade", Player->questState(QuestPath),
        "A paid maritime vessel purchase advances to local trade");

    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName(marketName);
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    Player->addCash(100000);
    object vehicle = Player->getVehiclesAtLocation(marketName)[0];
    completeMarketTradeTutorial(MarketPort, vehicle, item);

    completeBankTransactionTutorial("deposit", "100 gold",
        "bank withdrawal");
    ExpectTrue(Player->getBank() > 0,
        "The bank selector applies and saves a real deposit");
    completeBankTransactionTutorial("withdraw", "100 gold", "bank loan");
    completeBankTransactionTutorial("borrow", "100 gold", "bank repayment");
    ExpectTrue(Player->getDebt() > 0,
        "The bank selector records the borrowed amount as debt");
    completeBankTransactionTutorial("repay", "100 gold",
        "warehouse storage");

    object warehouseSelector = clone_object(
        "/lib/modules/domains/trading/selectors/warehouseSelector.c");
    warehouseSelector->setPort(MarketPort);
    move_object(warehouseSelector, Player);
    warehouseSelector->initiateSelector(Player);
    command(findOptionByText("Lease Warehouse"), Player);
    ExpectTrue(getService("warehouse")->getWarehouseLeaseStatus(Player,
        marketName)["active"],
        "The tutorial explicitly leases storage before its first transfer");
    destruct(warehouseSelector);

    WarehouseTransferSelector = clone_object(
        "/lib/modules/domains/trading/selectors/"
            "warehouseTransferSelector.c");
    WarehouseTransferSelector->setPort(MarketPort);
    move_object(WarehouseTransferSelector, Player);
    WarehouseTransferSelector->initiateSelector(Player);
    command(findOptionByText("Unload Vehicle Cargo into the Warehouse"),
        Player);
    command(findOptionByText("Picard \\(1\\)"), Player);
    command(findOptionByText("oak.c"), Player);
    command(findOptionByText("1 unit"), Player);
    ExpectEq(1, Player->getWarehouse(marketName)["inventory"][item],
        "A successful unload stores the real purchased commodity");
    ExpectEq("warehouse withdrawal", Player->questState(QuestPath),
        "Storing cargo opens the withdrawal lesson");
    destruct(WarehouseTransferSelector);

    WarehouseTransferSelector = clone_object(
        "/lib/modules/domains/trading/selectors/"
            "warehouseTransferSelector.c");
    WarehouseTransferSelector->setPort(MarketPort);
    move_object(WarehouseTransferSelector, Player);
    WarehouseTransferSelector->initiateSelector(Player);
    command(findOptionByText("Load Warehouse Cargo into a Vehicle"), Player);
    command(findOptionByText("Picard \\(1\\)"), Player);
    command(findOptionByText("oak.c"), Player);
    command(findOptionByText("1 unit"), Player);
    ExpectEq(0, Player->getWarehouse(marketName)["inventory"][item],
        "Loading removes the commodity from warehouse stock");
    ExpectEq(1, vehicle->getCargoQuantity(item),
        "Loading returns the commodity to the vehicle");
    ExpectEq("trade shipment", Player->questState(QuestPath),
        "Withdrawing cargo opens the player-led shipment lesson");
    destruct(WarehouseTransferSelector);

    completePlayerLedShipmentTutorial(vehicle, item, marketName);
    vehicle->addCargo(item, 1);

    ExpectTrue(Player->seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company"));
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);
    Player->addMoney(1000);
    object miner = Player->hireDomainHenchman("argalach castle", "miner",
        "apprentice");
    object foreman = Player->hireDomainHenchman("argalach castle", "foreman",
        "apprentice");
    ExpectTrue(objectp(miner), "The player hires an ordinary apprentice miner");
    ExpectTrue(objectp(foreman),
        "The player hires an ordinary apprentice foreman");

    object miningTaskSelector = clone_object(
        "/lib/modules/domains/taskSelector.c");
    miningTaskSelector->setLocation("argalach castle");
    move_object(miningTaskSelector, Player);
    miningTaskSelector->initiateSelector(Player);
    mapping miningTaskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string minerAssignment = 0;
    string foremanAssignment = 0;
    foreach (string key, mapping option in miningTaskMenu)
    {
        if (option["type"] == "assign facility work" &&
            option["roster id"] == miner->rosterId())
        {
            minerAssignment = key;
        }
        else if (option["type"] == "assign facility work" &&
            option["roster id"] == foreman->rosterId())
        {
            foremanAssignment = key;
        }
    }
    ExpectTrue(stringp(minerAssignment));
    ExpectTrue(stringp(foremanAssignment));
    command(minerAssignment, Player);
    ExpectEq("mining production", Player->questState(QuestPath),
        "One worker alone does not start the complete production order");
    miningTaskMenu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    foremanAssignment = 0;
    foreach (string key, mapping option in miningTaskMenu)
    {
        if (option["type"] == "assign facility work" &&
            option["roster id"] == foreman->rosterId())
        {
            foremanAssignment = key;
        }
    }
    ExpectTrue(stringp(foremanAssignment));
    command(foremanAssignment, Player);
    ExpectEq("mining logistics", Player->questState(QuestPath),
        "Assigning both required roles starts the production lesson");

    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "argalach castle", time() - 20 * 3600));
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);

    miningTaskSelector->initiateSelector(Player);
    mapping mineStock = Player->getDomainFacilityStock("argalach castle");
    ExpectTrue(mineStock["stock"] > 0,
        "The assigned miner and foreman produce finite stock");
    string mineProduct = mineStock["product"];
    int warehouseStockBefore =
        Player->getWarehouse("Eledhel")["inventory"][mineProduct];
    destruct(miningTaskSelector);
    Player->addCash(200);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"),
        "Tutorial setup explicitly leases the authored port warehouse");
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, item, 1,
        "Eledhel"),
        "The tutorial setup has an existing warehouse at the authored port");
    FacilityStockSelector = clone_object(
        "/lib/modules/domains/facilityStockSelector.c");
    FacilityStockSelector->setLocation("argalach castle");
    move_object(FacilityStockSelector, Player);
    ExpectTrue(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"),
        "The tutorial has an existing warehouse at the selected port");
    int hasAnchoredPort = 0;
    foreach (object availablePort in getService("trading")->getAvailablePorts())
    {
        hasAnchoredPort ||= availablePort->getPortName() == "Eledhel" &&
            sizeof(availablePort->getPortAnchor());
    }
    ExpectTrue(hasAnchoredPort,
        "Eledhel is a registered port with an authored anchor");
    Player->resetCatchList();
    FacilityStockSelector->initiateSelector(Player);
    string configureOption =
        findOptionByText("Configure Port Warehouse Link");
    ExpectTrue(configureOption != "0",
        "The stock selector displays the port-link action");
    FacilityStockSelector->applySelection(configureOption);
    string eledhelOption = findOptionByText("Eledhel");
    ExpectTrue(eledhelOption != "0",
        "The existing Eledhel warehouse is offered as a port link");
    FacilityStockSelector->applySelection(eledhelOption);
    Player->resetCatchList();
    FacilityStockSelector->applySelection("3");
    string unitOption = findOptionByText("1 unit");
    ExpectTrue(unitOption != "0",
        "The selector offers one-unit transfers within available stock");
    FacilityStockSelector->applySelection(unitOption);
    ExpectEq("resource site capture", Player->questState(QuestPath),
        "A successful stock transfer advances the mining logistics lesson");
    ExpectEq(warehouseStockBefore + 1,
        Player->getWarehouse("Eledhel")["inventory"][mineProduct],
        "The mine transfers its actual output into the existing warehouse");
    ExpectEq(mineStock["stock"] - 1,
        Player->getDomainFacilityStock("argalach castle")["stock"],
        "Transferred stock is removed from the mining ledger");
    destruct(FacilityStockSelector);
    FacilityStockSelector = 0;

    completeResourceSiteTutorial(miner, foreman);

    VehicleCrewSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleCrewSelector.c");
    VehicleCrewSelector->setLocation(marketName);
    VehicleCrewSelector->setVehicle(vehicle);
    move_object(VehicleCrewSelector, Player);
    VehicleCrewSelector->initiateSelector(Player);
    command(findOptionByText("Manage Henchman Position"), Player);
    command(findOptionByText("Hire Sailor"), Player);
    mapping marketWorkers = Player->getHenchmenAtLocation(marketName);
    object hiredSailor = 0;
    foreach (string workerId, object worker in marketWorkers)
    {
        if (objectp(worker) && worker->type() == "sailor")
        {
            hiredSailor = worker;
        }
    }
    ExpectTrue(objectp(hiredSailor),
        "The crew selector hires an eligible sailor at the port");
    if (objectp(hiredSailor))
    {
        command(findOptionByText("Assign " + hiredSailor->short()), Player);
        ExpectEq(hiredSailor->rosterId(),
            vehicle->getCrew()["henchman"],
            "The vessel records the hired worker in its crew slot");
    }
    ExpectEq("contracts", Player->questState(QuestPath),
        "Assigning a real crew member opens the contract lesson");
    destruct(VehicleCrewSelector);

    string contractId = "argalen-tutorial-delivery";
    MarketPort->addContract(contractId, ([
        "description": "Argalen Timber Delivery",
        "destination": marketName,
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 75,
        "item type": "wood",
        "quantity": 1
    ]));
    getService("trading")->registerPort(MarketPort);
    Player->setCurrentLocation(marketName);
    vehicle->setLocation(marketName);
    ContractsSelector = clone_object(
        "/lib/modules/domains/trading/selectors/contractsSelector.c");
    move_object(ContractsSelector, Player);
    Player->resetCatchList();
    ContractsSelector->initiateSelector(Player);
    command(findOptionByText("Accept: Argalen Timber Delivery"), Player);
    ExpectTrue(mappingp(Player->getActiveContracts()[contractId]),
        "The player accepts the real local contract");
    ExpectTrue(Player->assignVehicleToTradeRun(contractId, vehicle),
        "The player assigns the purchased vehicle");
    Player->resetCatchList();
    ContractsSelector->initiateSelector(Player);
    command(findOptionByText("Deliver Argalen Timber Delivery"), Player);
    ExpectFalse(mappingp(Player->getActiveContracts()[contractId]),
        "The assigned cargo fulfills and closes the contract");
    ExpectEq("troops", Player->questState(QuestPath),
        "A saved final delivery advances to troop deployment");

    ExpectFalse(Player->musterDomainUnit("argalach castle",
        "missing-unit", "tutorial-expedition"),
        "A nonexistent troop cannot advance the lesson");
    ExpectEq("troops", Player->questState(QuestPath));

    string unitId = 0;
    mapping roster = Player->getDomainUnitRoster("argalach castle");
    foreach (string candidateId, mapping unit in roster)
    {
        if (unit["troop type"] == "knight" &&
            unit["status"] == "stationed")
        {
            unitId = candidateId;
        }
    }
    ExpectTrue(stringp(unitId),
        "Completed Keep construction provides a real stationed unit");
    if (stringp(unitId))
    {
        ExpectEq("stationed",
            Player->getDomainUnitRoster("argalach castle")[unitId]["status"]);

        string campaignId = sprintf("tutorial-enclave:%d", time());
        ExpectTrue(startNpcEnclaveCampaign(Player, "argalach castle",
            unitId, campaignId), "The stationed unit starts the campaign");
        mapping campaign = Player->getActiveDomainCampaign(
            "argalach castle");
        ExpectEq("campaign", Player->questState(QuestPath),
            "Starting the campaign deploys the unit and advances the lesson");
        ExpectEq("mustered",
            Player->getDomainUnitRoster("argalach castle")[unitId]["status"]);
        int campaignRounds = 0;
        mapping campaignResult = 0;
        while (campaign["status"] == "orders" && campaignRounds < 10)
        {
            foreach (string participant in campaign["participating units"])
            {
                int orderCommitted = commitNpcEnclaveCampaignOrder(Player,
                    "argalach castle", campaignId, participant, "attack");
                mapping currentCampaign = Player->getActiveDomainCampaign(
                    "argalach castle");
                mapping currentUnit = Player->getDomainUnitRoster(
                    "argalach castle")[participant];
                ExpectTrue(orderCommitted, sprintf(
                    "Order for %s; status %s; deployment %s; orders %O",
                    participant, currentUnit["status"],
                    currentUnit["deployment"], currentCampaign["orders"]));
            }
            campaignResult = resolveNpcEnclaveCampaign(Player,
                "argalach castle", campaignId);
            ExpectTrue(mappingp(campaignResult),
                "Each committed campaign round resolves");
            campaign = Player->getActiveDomainCampaign("argalach castle");
            campaignRounds++;
        }
        ExpectTrue(campaignRounds > 1,
            "The tutorial campaign requires multiple rounds");
        ExpectTrue(mappingp(campaignResult) && campaignResult["success"],
            "The campaign must actually defeat the enclave");
        ExpectEq("vehicle combat", Player->questState(QuestPath),
            "A successful enclave campaign advances the tutorial");

        mapping routeInfo = ([
            "type": "overland",
            "days": 1,
            "danger": 80
        ]);
        TravelEventSelector = clone_object(
            "/lib/modules/domains/trading/selectors/travelEventSelector.c");
        TravelEventSelector->setVehicle(vehicle);
        TravelEventSelector->setRouteInfo(routeInfo);
        TravelEventSelector->setDestination("Argalen Keep");
        TravelEventSelector->setEventTypeForTesting("bandits");
        TravelEventSelector->setEncounterRollsForTesting(([
            "enemy power": 0,
            "attack": 4,
            "enemy defense": 0
        ]));
        mapping eventData = TravelEventSelector->getJourneyEventData();
        string journeyId = sprintf("tutorial-journey:%d", time());
        Player->setCurrentLocation(marketName);
        ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
            marketName,
            "Argalen Keep", routeInfo, 0, vehicle, eventData));
        TravelEventSelector->setJourneyId(journeyId);
        TravelEventSelector->setJourneyEventData(eventData);
        move_object(TravelEventSelector, Player);
        TravelEventSelector->initiateSelector(Player);
        mapping journey = getService("travel")->getPendingJourney(Player);
        int encounterRounds = 0;
        while (journey["status"] == "encounter" &&
            encounterRounds < 10)
        {
            command("1", Player);
            journey = getService("travel")->getPendingJourney(Player);
            encounterRounds++;
        }
        ExpectEq("engage", journey["encounter result"]["order"],
            "The player resolves a genuine bandit encounter");
        ExpectTrue(encounterRounds > 1,
            "The player must defeat the bandits over several rounds");
        ExpectEq(encounterRounds, sizeof(journey["encounter rounds"]));
        ExpectTrue(vehicle->getCurrentStructure() <
            vehicle->getMaxStructure(),
            "The encounter leaves repairable hull damage");
        ExpectEq("vehicle repair", Player->questState(QuestPath),
            "A damaging encounter opens the ordinary repair lesson");

        object calendar = getService("environment");
        mapping journeyState = Player->getTravelJourneyState();
        journeyState["arrival minute"] = calendar->worldMinute();
        ExpectTrue(Player->setTravelJourneyState(journeyState),
            "The test makes the persisted arrival due");
        Player->setCurrentLocation("Argalen Keep");
        vehicle->setLocation("Argalen Keep");
        ExpectTrue(getService("travel")->completeJourney(Player, journeyId,
            1), "The player completes the real journey after the encounter");

        int repairCost = (vehicle->getMaxStructure() -
            vehicle->getCurrentStructure()) * 5;
        int cashBeforeRepair = Player->getCash();
        VehicleManagementSelector = clone_object(
            "/lib/modules/domains/trading/selectors/vehicleSelector.c");
        VehicleManagementSelector->setLocation("Argalen Keep");
        move_object(VehicleManagementSelector, Player);
        Player->resetCatchList();
        VehicleManagementSelector->initiateSelector(Player);
        string repairOption = findOptionByText("Repair Picard");
        ExpectTrue(repairOption != "0",
            "The normal vehicle menu offers its paid repair option");
        if (repairOption != "0")
        {
            command(repairOption, Player);
        }
        ExpectEq(vehicle->getMaxStructure(),
            vehicle->getCurrentStructure(),
            "The ordinary repair option restores the vessel");
        ExpectEq(cashBeforeRepair - repairCost, Player->getCash(),
            "The ordinary repair option charges its real gold cost");
        ExpectEq("completed", Player->questState(QuestPath),
            "Only the successful ordinary repair completes the lesson");
    }
}

void KeepTutorialDescribesItsRealWarfareLessons()
{
    object quest = load_object(QuestPath);
    ExpectTrue(quest->questInCompletionState("completed"));
    ExpectSubStringMatch("Vehicle Combat Basics",
        quest->getStateDescription("research"));
    ExpectSubStringMatch("Commercial Operations",
        quest->getStateDescription("research"));
    ExpectSubStringMatch("Market Analysis",
        quest->getStateDescription("research"));
    ExpectSubStringMatch("unrelated research does not count",
        quest->getStateDescription("research"));
    ExpectSubStringMatch("Raider Frontier Enclave",
        quest->getStateDescription("campaign"));
    ExpectSubStringMatch("pirate or bandit encounter",
        quest->getStateDescription("vehicle combat"));
    ExpectSubStringMatch("normal vehicle-management Repair option",
        quest->getStateDescription("vehicle repair"));
    ExpectSubStringMatch("5 gold per missing structure point",
        quest->getStateDescription("vehicle repair"));
}
