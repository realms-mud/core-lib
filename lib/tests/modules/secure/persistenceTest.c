//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

#include "/lib/include/inventory.h"

object Player;
private mapping OriginalGorthaurData;

/////////////////////////////////////////////////////////////////////////////
private string *henchmanEquipment(object worker)
{
    string *ret = ({});

    foreach (object item in all_inventory(worker))
    {
        ret += ({ program_name(item) });
    }

    return sort_array(ret, (: $1 > $2 :));
}

/////////////////////////////////////////////////////////////////////////////
private string *henchmanEquippedItems(object worker)
{
    string *ret = ({});

    foreach (object item in all_inventory(worker))
    {
        if (worker->isEquipped(item))
        {
            ret += ({ program_name(item) });
        }
    }

    return sort_array(ret, (: $1 > $2 :));
}

/////////////////////////////////////////////////////////////////////////////
private mapping persistenceBuildSections()
{
    mapping selectedMaterials = ([
        "stone": "granite",
        "wood": "pine",
        "metal": "iron"
    ]);

    return ([
        "central stone tower": ([
            "selection": "Octagonal Stone Tower",
            "materials": selectedMaterials + ([])
        ]),
        "main stone keep": ([
            "selection": "Simple Octagonal Stone Keep",
            "materials": selectedMaterials + ([])
        ]),
        "stone battlement": ([
            "selection": "Simple Stone Battlement",
            "materials": selectedMaterials + ([])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping persistenceBuildWorkers()
{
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
            object worker = Player.addHenchman("argalach castle",
                workerData);
            workers[sprintf("%s %d", workerTypes[i], workerNumber)] = ([
                "object": worker,
                "benefits": (["description": "", "duration": 10]),
                "level": "low end worker"
            ]);
        }
        assignedWorkers[workerTypes[i]] = workers;
    }

    return assignedWorkers;
}

/////////////////////////////////////////////////////////////////////////////
private void addPersistenceBuildMaterials()
{
    string *materialPaths = ({
        "/lib/instances/items/materials/stone/granite.c",
        "/lib/instances/items/materials/wood/pine.c",
        "/lib/instances/items/materials/metal/iron.c"
    });
    int *materialQuantities = ({ 1000, 200, 50 });

    for (int i = 0; i < sizeof(materialPaths); i++)
    {
        object material = clone_object(materialPaths[i]);
        material->set("quantity", materialQuantities[i]);
        move_object(material, Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void enablePersistenceStorehouse(mapping inventory)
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
    holding["storehouse"] = ([ "inventory": inventory + ([]) ]);
}

/////////////////////////////////////////////////////////////////////////////
private void removePersistenceMaterial(string blueprint)
{
    foreach (object item in deep_inventory(Player))
    {
        if (objectp(item) &&
            member(inherit_list(item), "/lib/items/material.c") > -1 &&
            item->query("blueprint") == blueprint)
        {
            destruct(item);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping persistenceBuildDraft()
{
    string researchTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string buildingResearch =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    string keepResearch =
        "/lib/instances/research/domains/construction/keeps/buildKeep.c";
    if (!Player->isResearched(buildingResearch))
    {
        Player->addResearchTree(researchTree);
        Player->initiateResearch(buildingResearch);
    }
    if (!Player->isResearched(keepResearch))
    {
        Player->initiateResearch(keepResearch);
    }
    return ([
        "type": "keep",
        "name": "stone keep",
        "selected sections": persistenceBuildSections(),
        "assigned workers": persistenceBuildWorkers()
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerMaterialQuantities()
{
    mapping ret = ([]);

    foreach (object item in deep_inventory(Player))
    {
        if (objectp(item) &&
            member(inherit_list(item), "/lib/items/material.c") > -1)
        {
            string blueprint = item->query("blueprint");
            int quantity = item->query("quantity");
            if (stringp(blueprint) && intp(quantity) && quantity > 0)
            {
                ret[blueprint] = member(ret, blueprint) ?
                    ret[blueprint] + quantity : quantity;
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int personalItemStackCount(object player, string itemBlueprint)
{
    int ret = 0;
    foreach (object item in all_inventory(player))
    {
        if (objectp(item) && program_name(item) == itemBlueprint)
        {
            ret++;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    ignoreList += ({ "henchmanEquipment", "henchmanEquippedItems",
        "reloadPersistenceTestPlayer", "persistenceBuildSections",
        "persistenceBuildWorkers", "addPersistenceBuildMaterials",
        "enablePersistenceStorehouse", "removePersistenceMaterial",
        "persistenceBuildDraft", "playerMaterialQuantities",
        "personalItemStackCount" });
    object database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    database.PrepDatabase();

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    dataAccess.savePlayerData(database.Gorthaur());
    dataAccess.savePlayerData(database.GetWizardOfLevel("elder"));

    destruct(dataAccess);
    destruct(database);
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    OriginalGorthaurData = 0;
    Player = clone_object("/lib/realizations/player.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    // Need to clean up database stuff and the cost of doing a PrepDatabase for each
    // test is pretty high.
    object *items = all_inventory(Player);
    if (sizeof(items))
    {
        foreach(object item in items)
        {
            if (function_exists("unequip", item))
            {
                item.unequip(item.query("name"), 1);
            }
            destruct(item);
        }
        Player.save();
    }
    destruct(Player);

    if (mappingp(OriginalGorthaurData))
    {
        object dataAccess =
            clone_object("/lib/modules/secure/dataAccess.c");
        mapping currentPlayerData =
            dataAccess->getPlayerData("gorthaur");
        OriginalGorthaurData["runtime domain revision"] =
            currentPlayerData["runtime domain revision"];
        dataAccess.savePlayerData(OriginalGorthaurData);
        destruct(dataAccess);
        OriginalGorthaurData = 0;
    }
}

/////////////////////////////////////////////////////////////////////////////
void PlayerMaterialAttributesRestored()
{
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");

    Player.restore("gorthaur");
    ExpectEq("Gorthaur", Player.Name());
    ExpectEq("male", Player.Gender());
    ExpectEq(1, Player.Age());
    ExpectEq(0, Player.Ghost());
    ExpectEq(0, Player.Invisibility());
    ExpectEq("is now here", Player.MessageIn());
    ExpectEq("leaves", Player.MessageOut());
    ExpectEq("blah", Player.MagicalMessageIn());
    ExpectEq("de-blahs", Player.MagicalMessageOut());
    ExpectEq("blarg", Player.MessageHome());
    ExpectEq("does stuff", Player.MessageClone());
    ExpectEq("the title-less", Player.Title());
    ExpectEq("Weasel Lord", Player.Pretitle());
    ExpectEq("blah", Player.short());
    ExpectEq("This is a long description", Player.description());
    ExpectTrue(Player.creationDate());
    ExpectEq(StartLocation(), Player.savedLocation());
}

/////////////////////////////////////////////////////////////////////////////
void ActiveQuestEventsAreRestoredWithPlayerState()
{
    string questPath = "/lib/tests/support/quests/fakeQuestItem.c";
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    mapping playerData = ([]);

    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    playerData = dataAccess->getPlayerData("gorthaur");
    playerData["quests"] = ([
        questPath: ([
            "name": "Hail to the king, baby!",
            "state": "meet the king",
            "states completed": "",
            "is active": 1,
            "is completed": 0
        ])
    ]);
    dataAccess->savePlayerData(playerData);
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    ExpectTrue(Player.notifyCustomEvent("meetTheKing"),
        "The restored player publishes the quest event");
    ExpectEq("met the king", Player.questState(questPath),
        "An active quest receives events after player restore");
}

/////////////////////////////////////////////////////////////////////////////
void NormalSaveAndRestoreDoNotMisrouteRuntimeDomainSnapshot()
{
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    object worker = Player.addHenchman("argalach castle", ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]));
    ExpectTrue(objectp(worker));
    string rosterId = worker->rosterId();
    int spellcraft = worker->getSkill("spellcraft");
    string *equipment = henchmanEquipment(worker);
    string *equippedItems = henchmanEquippedItems(worker);
    ExpectTrue(sizeof(equippedItems) > 0);

    Player.save();

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping savedPlayerData = dataAccess.getPlayerData("gorthaur");
    ExpectFalse(member(savedPlayerData, "domains"));
    ExpectEq(Player.getDomainType("argalach castle"),
        savedPlayerData["holdings"]["argalach castle"]["type"]);
    ExpectEq(Player.getDomainUpgrades("argalach castle"),
        savedPlayerData["holdings"]["argalach castle"]["upgrades"]);
    ExpectEq(1, savedPlayerData["henchmen"]["argalach castle"]
        [rosterId]["record version"]);
    ExpectTrue(stringp(savedPlayerData["henchmen"]["argalach castle"]
        [rosterId]["follower data"]));
    ExpectTrue(mappingp(savedPlayerData["henchmen"]["argalach castle"]
        [rosterId]["inventory data"]));
    ExpectTrue(mappingp(savedPlayerData["henchmen"]["argalach castle"]
        [rosterId]["inventory data"]["inventory"]));

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq("castle", Player.getDomainType("argalach castle"));
    ExpectEq(savedPlayerData["holdings"]["argalach castle"]["upgrades"],
        Player.getDomainUpgrades("argalach castle"));
    object restoredWorker = Player.getHenchman("Tantor the Unclean",
        "argalach castle");
    ExpectTrue(objectp(restoredWorker));
    ExpectEq(rosterId, restoredWorker->rosterId());
    ExpectEq(spellcraft, restoredWorker->getSkill("spellcraft"));
    ExpectEq(equipment, henchmanEquipment(restoredWorker));
    ExpectEq(equippedItems, henchmanEquippedItems(restoredWorker));
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void NormalSaveAndRestorePreservesHenchmanDutyAssignment()
{
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    Player.addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player.initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");

    object worker = Player.addHenchman("argalach castle", ([
        "name": "Mira",
        "gender": "female",
        "type": "architect",
        "persona": "mage",
        "level": 5,
        "activity": "idle"
    ]));
    string rosterId = worker->rosterId();
    ExpectTrue(getService("domain")->assignHenchmanToDutyForPlayer(Player,
        rosterId, "domain duty", "argalach castle"));

    Player.save();
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    object restoredWorker = Player->getHenchmanById(rosterId);
    ExpectTrue(objectp(restoredWorker));
    ExpectEq(([
        "duty": "domain duty",
        "reference": "argalach castle"
    ]), restoredWorker->dutyAssignment());
    ExpectEq("domain duty", restoredWorker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void ConstructionStartPersistsProjectAndConsumedMaterialsTogether()
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    addPersistenceBuildMaterials();
    mapping initialMaterials = playerMaterialQuantities();
    mapping draft = persistenceBuildDraft();
    object domainService = getService("domain");

    ExpectTrue(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "keep",
        "stone keep", draft));
    mapping remainingMaterials = playerMaterialQuantities();
    ExpectTrue(remainingMaterials["granite"] < initialMaterials["granite"]);
    ExpectTrue(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping savedData = dataAccess->getPlayerData("gorthaur");
    mapping savedHolding = savedData["holdings"]["argalach castle"];
    mapping savedProject = savedHolding["pending projects"]["keep"];
    ExpectTrue(mappingp(savedProject));
    ExpectTrue(mappingp(savedData["inventory"]));
    destruct(dataAccess);

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    ExpectEq(savedProject,
        Player->getPendingDomainProjects("argalach castle")["keep"]);
    ExpectEq(remainingMaterials, playerMaterialQuantities());
}

/////////////////////////////////////////////////////////////////////////////
void LostConstructionCommitResponseDoesNotConsumeMaterialsAgain()
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    addPersistenceBuildMaterials();
    removePersistenceMaterial("granite");
    enablePersistenceStorehouse((["granite": 1000]));
    mapping initialMaterials = playerMaterialQuantities();
    mapping draft = persistenceBuildDraft();
    object domainService = getService("domain");

    ExpectTrue(Player->setLostPlayerSaveResponseForTesting(1));
    ExpectFalse(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "keep",
        "stone keep", draft));
    mixed saveFailure = catch(Player->save(); nolog);
    ExpectTrue(stringp(saveFailure),
        "An uncertain construction save must block further persistence.");

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    mapping savedProject = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    mapping committedMaterials = playerMaterialQuantities();
    mapping committedStorehouse = domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"];
    ExpectTrue(mappingp(savedProject),
        "A committed construction project should survive reconnect.");
    ExpectTrue(committedMaterials["pine"] < initialMaterials["pine"]);
    if (mappingp(savedProject) &&
        mappingp(savedProject["required materials"]))
    {
        ExpectEq(1000 - savedProject["required materials"]["granite"],
            committedStorehouse["granite"]);
    }
    ExpectFalse(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "keep",
        "stone keep", ([])));
    ExpectEq(savedProject, Player->getPendingDomainProjects(
        "argalach castle")["keep"]);
    ExpectEq(committedMaterials, playerMaterialQuantities());
    ExpectEq(committedStorehouse, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"]);
}

/////////////////////////////////////////////////////////////////////////////
void ConstructionStartPersistsStorehouseMaterialsAndProjectTogether()
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    addPersistenceBuildMaterials();
    removePersistenceMaterial("granite");
    enablePersistenceStorehouse((["granite": 1000]));
    mapping draft = persistenceBuildDraft();
    object domainService = getService("domain");

    ExpectTrue(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "keep",
        "stone keep", draft));

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    int graniteRequired = project["required materials"]["granite"];
    mapping storehouseInventory = domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"];
    int graniteRemaining = member(storehouseInventory, "granite") ?
        storehouseInventory["granite"] : 0;
    ExpectEq(1000 - graniteRequired, graniteRemaining);

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping savedData = dataAccess->getPlayerData("gorthaur");
    mapping savedHolding = savedData["holdings"]["argalach castle"];
    ExpectEq(project, savedHolding["pending projects"]["keep"]);
    ExpectEq(storehouseInventory,
        savedHolding["storehouse"]["inventory"]);
    destruct(dataAccess);

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    ExpectEq(project,
        Player->getPendingDomainProjects("argalach castle")["keep"]);
    ExpectEq(storehouseInventory, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"]);
}

/////////////////////////////////////////////////////////////////////////////
void ConstructionCancellationPersistsProjectRemovalAndReleasedWorkers()
{
    object dataAccess =
        clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    addPersistenceBuildMaterials();
    mapping draft = persistenceBuildDraft();
    object domainService = getService("domain");
    ExpectTrue(domainService->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), "argalach castle", "keep",
        "stone keep", draft));

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    string workerType = m_indices(project["assigned workers"])[0];
    string workerId =
        m_indices(project["assigned workers"][workerType])[0];
    object worker = Player->getHenchmanById(workerId);
    mapping remainingMaterials = playerMaterialQuantities();

    ExpectEq("pending project", worker->activity());
    ExpectTrue(domainService->cancelDomainProject(Player,
        "argalach castle", "keep"));
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectEq("idle", worker->activity());

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping savedData = dataAccess->getPlayerData("gorthaur");
    ExpectFalse(member(savedData["holdings"]["argalach castle"]
        ["pending projects"], "keep"));
    destruct(dataAccess);

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectEq(remainingMaterials, playerMaterialQuantities());
    ExpectEq("idle", Player->getHenchmanById(workerId)->activity());
}

/////////////////////////////////////////////////////////////////////////////
void RuntimeDomainSnapshotPersistsMiningProductionState()
{
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    destruct(Player);
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.Name("Gorthaur");
    Player.addPlayerHolding("argalach castle");
    Player.addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player.initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    Player.seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company");
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player.addHenchman("argalach castle", ([
        "name": "Mine Mira",
        "gender": "female",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player.addHenchman("argalach castle", ([
        "name": "Foreman Tomas",
        "gender": "male",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string minerId = miner->rosterId();
    object domainService = getService("domain");
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "argalach castle", minerId));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "argalach castle", foreman->rosterId()));
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "argalach castle", time() - 3 * 3600));
    ExpectEq(3,
        getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0));
    string ironOre =
        "/lib/instances/items/materials/metal-ores/iron.c";
    Player->initializeTrader();
    Player->addCash(200);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, ironOre, 1,
        "Eledhel"),
        "Create the authorized destination warehouse");
    ExpectTrue(member(Player->getPlayerHoldingLocations(),
        "argalach castle") > -1,
        "The source holding belongs to the player");
    ExpectTrue(sizeof(Player->getDomainFacilityWorkOrder(
        "argalach castle")) > 0,
        "The mining company work order exists");
    ExpectTrue(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"),
        "The destination warehouse exists");
    int hasAnchoredEledhel = 0;
    foreach (object port in getService("trading")->getAvailablePorts())
    {
        hasAnchoredEledhel ||= objectp(port) &&
            port->getPortName() == "Eledhel" &&
            sizeof(port->getPortAnchor());
    }
    ExpectTrue(hasAnchoredEledhel,
        "Eledhel is a registered authored port");
    ExpectTrue(function_exists("savePlayerDomains", Player));
    ExpectTrue(function_exists("Name", Player));
    mapping traderState = Player.snapshotTraderForTest();
    ExpectTrue(mappingp(traderState),
        "Trader state must serialize at the snapshot boundary");
    ExpectTrue(domainService->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "Persist the explicit holding-to-port link");
    ExpectTrue(domainService->transferDomainFacilityStockToPortForPlayer(
        Player, "argalach castle", ironOre, 2,
        "persistence-mine-transfer"),
        sprintf("Persist both sides of the stock transfer: %s",
            Player->domainSnapshotSaveFailureForTest()));

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping savedData = dataAccess->getPlayerData("gorthaur");
    ExpectTrue(mappingp(savedData["holdings"]),
        "The owner runtime snapshot must be readable after save");
    mapping savedHolding = mappingp(savedData["holdings"]) ?
        savedData["holdings"]["argalach castle"] : 0;
    ExpectTrue(mappingp(savedHolding),
        "The completed holding must be present in the saved snapshot");
    mapping savedWorkOrders = mappingp(savedHolding) ?
        savedHolding["facility work orders"] : 0;
    ExpectTrue(mappingp(savedWorkOrders),
        "The facility work order must be persisted with its holding");
    mapping savedOrder = mappingp(savedWorkOrders) ?
        savedWorkOrders["mining company"] : 0;
    ExpectTrue(mappingp(savedOrder),
        "The work order must survive a revisioned runtime snapshot save");
    ExpectEq(4, mappingp(savedOrder) ? savedOrder["stock"] : 0);
    ExpectEq(9, mappingp(savedOrder) ?
        savedOrder["source remaining"] : 0);
    ExpectEq("Eledhel", mappingp(savedOrder) ?
        savedOrder["port link"] : 0);
    ExpectTrue(intp(savedData["runtime domain revision"]) &&
        savedData["runtime domain revision"] > 0,
        "The handoff persists through the revisioned snapshot boundary");
    ExpectTrue(mappingp(savedOrder["stock transfer receipts"]) &&
        member(savedOrder["stock transfer receipts"],
            "persistence-mine-transfer"));
    mapping savedTrader = mappingp(savedData["trader"]) ?
        savedData["trader"] : ([]);
    mapping company = mappingp(savedTrader["company"]) ?
        savedTrader["company"] : ([]);
    mapping warehouses = mappingp(company["warehouses"]) ?
        company["warehouses"] : ([]);
    mapping eledhelWarehouse = mappingp(warehouses["Eledhel"]) ?
        warehouses["Eledhel"] : ([]);
    mapping warehouseInventory =
        mappingp(eledhelWarehouse["inventory"]) ?
        eledhelWarehouse["inventory"] : ([]);
    ExpectEq(3, warehouseInventory[ironOre],
        "Mine stock and port warehouse changes share the saved snapshot");
    destruct(dataAccess);

    destruct(Player);
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->restoreDomainsForTest(savedData);
    Player->restoreTraderForTest(savedData);
    mapping restoredOrder = Player->getDomainFacilityWorkOrder(
        "argalach castle");
    ExpectEq(4, mappingp(restoredOrder) ? restoredOrder["stock"] : 0);
    ExpectEq(9, mappingp(restoredOrder) ?
        restoredOrder["source remaining"] : 0);
    object restoredTrader = Player;
    ExpectEq(3, restoredTrader->getWarehouse("Eledhel")
        ["inventory"][ironOre]);
    ExpectTrue(domainService->transferDomainFacilityStockToPortForPlayer(
        Player, "argalach castle", ironOre, 2,
        "persistence-mine-transfer"),
        "The persisted receipt prevents a second delivery after restore");
    ExpectEq(4, mappingp(restoredOrder) ? restoredOrder["stock"] : 0);
    ExpectEq(3, Player->getWarehouse("Eledhel")["inventory"][ironOre]);
    mapping restoredAssignments = mappingp(restoredOrder) ?
        restoredOrder["assigned workers"] : 0;
    ExpectTrue(mappingp(restoredAssignments));
    ExpectEq(minerId, mappingp(restoredAssignments) ?
        restoredAssignments["miner"] : 0);
}

/////////////////////////////////////////////////////////////////////////////
void NormalSaveAndRestorePersistsHenchmanTraitRemoval()
{
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");

    string trait = "/lib/instances/traits/domains/"
        "apprentice-seneschal.c";
    string *workerTraits;
    object worker = Player.addHenchman("argalach castle", ([
        "name": "Mira",
        "gender": "female",
        "type": "seneschal",
        "persona": "mage",
        "level": 5,
        "traits": ({ trait }),
        "activity": "idle"
    ]));
    ExpectTrue(objectp(worker));
    ExpectTrue(member(worker->Traits(), trait) >= 0);
    string rosterId = worker->rosterId();
    workerTraits = worker->Traits();

    Player.save();
    foreach (string workerTrait in workerTraits)
    {
        ExpectTrue(worker->removeTrait(workerTrait));
    }
    ExpectEq(({}), worker->Traits());
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");

    object restoredWorker = Player->getHenchmanById(rosterId);
    ExpectTrue(objectp(restoredWorker));
    ExpectEq(({}), restoredWorker->Traits(),
        "Saving an empty trait list must remove persisted traits");
}

/////////////////////////////////////////////////////////////////////////////
void NormalPlayerSaveAndRestoreRoundTripsTradingState()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    Player.restore("gorthaur");
    Player.initializeTrader();
    ExpectTrue(getService("trading")->setupStartingChoice(Player, 1));
    getService("trading")->setFirmName(Player, "Normal Trading Co");
    Player.setCurrentLocation("Eledhel");
    getService("trading")->depositMoney(Player, 100);
    Player.addCash(25);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    getService("warehouse")->storeInWarehouse(Player, "grain", 7,
        "Eledhel");

    object *vehicles = Player.getVehicles();
    ExpectEq(1, sizeof(vehicles),
        "The starting choice should create the owned vehicle.");
    object vehicle = sizeof(vehicles) ? vehicles[0] : 0;
    if (objectp(vehicle))
    {
        vehicle->setLocation("Eledhel");
        vehicle->set("components", ([
            "frame": "basic wagon frame",
            "cargo1": "wagon cargo bed",
            "cargo2": "unbuilt cargo"
        ]));
        vehicle->set("pending construction", ([
            "cargo2": ([
                "component": "wagon cargo bed",
                "construction started": time() - 30,
                "construction completion": time() + 3600,
                "materials": ([ "wood": "oak" ]),
                "workers": ([])
            ])
        ]));
        vehicle->addCargo("grain", 3);
        vehicle->assignHenchman("driver", "worker-roster-7");
        vehicle->takeDamage(2);
    }
    Player.acceptContract("grain-run", ([ "reward": 125 ]));
    Player.assignVehicleToTradeRun("grain-run", vehicle);

    Player.save();
    object savedDataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    mapping savedData = savedDataAccess->getPlayerData("gorthaur");
    destruct(savedDataAccess);
    mapping savedTrader = mappingp(savedData["trader"]) ?
        savedData["trader"] : ([]);
    ExpectTrue(mappingp(savedData["trader"]),
        "Trading snapshots should be included in normal player saves.");
    ExpectEq(1, pointerp(savedTrader["vehicles"]) ?
        sizeof(savedTrader["vehicles"]) : 0,
        "Normal saves should include the owned vehicle.");
    Player.restore("gorthaur");

    vehicles = Player.getVehicles();
    ExpectEq(1, sizeof(vehicles),
        "Normal restore should reload the owned vehicle.");
    vehicle = sizeof(vehicles) ? vehicles[0] : 0;
    mapping warehouse = Player.getWarehouse("Eledhel");
    mapping contracts = Player.getActiveContracts();
    mapping components = objectp(vehicle) ?
        vehicle->getComponents() : ([]);
    mapping pendingConstruction = objectp(vehicle) ?
        vehicle->query("pending construction") : ([]);
    mapping crew = objectp(vehicle) ? vehicle->getCrew() : ([]);
    ExpectEq("Normal Trading Co", Player.getFirmName());
    ExpectEq(225, Player.getCash());
    ExpectEq(100, Player.getBank());
    ExpectEq(5000, Player.getDebt());
    ExpectEq("Eledhel", Player.getCurrentLocation());
    ExpectEq(7, warehouse["inventory"]["grain"]);
    ExpectTrue(warehouse["rent paid"] > time(),
        "The paid warehouse expiry should survive trader restore.");
    ExpectEq("unbuilt cargo", components["cargo2"]);
    ExpectTrue(mappingp(pendingConstruction["cargo2"]),
        "Pending vehicle construction should survive rehydration.");
    ExpectEq("wagon cargo bed",
        pendingConstruction["cargo2"]["component"]);
    ExpectEq("oak",
        pendingConstruction["cargo2"]["materials"]["wood"]);
    ExpectEq(3, objectp(vehicle) ?
        vehicle->getCargoQuantity("grain") : 0);
    ExpectFalse(member(crew, "driver"));
    ExpectTrue(objectp(vehicle) && vehicle->getCurrentStructure() <
        vehicle->getMaxStructure());
    ExpectEq(125, contracts["grain-run"]["reward"]);
    ExpectTrue(objectp(Player.getVehicleForTradeRun("grain-run")));

    foreach (object savedVehicle in vehicles)
    {
        destruct(savedVehicle);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void reloadPersistenceTestPlayer()
{
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
}

/////////////////////////////////////////////////////////////////////////////
void PendingPersonalTransferIntentSurvivesPlayerRestore()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    Player.restore("gorthaur");
    Player.initializeTrader();
    mapping intent = ([
        "request id": "pending-transfer-reconnect-test",
        "direction": "deposit",
        "item": "/lib/instances/items/materials/wood/oak.c",
        "quantity": 2,
        "location": "Eledhel"
    ]);
    ExpectTrue(Player->setPendingPersonalWarehouseTransfer(intent));
    Player.save();
    reloadPersistenceTestPlayer();

    ExpectEq(intent, Player->getPendingPersonalWarehouseTransfer());
    ExpectTrue(Player->clearPendingPersonalWarehouseTransfer(
        intent["request id"]));
    Player.save();
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseTransfersPersistBothSidesBeforeReturning()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    Player.restore("gorthaur");
    Player.initializeTrader();
    getService("trading")->setupStartingChoice(Player, 1);
    Player.setCurrentLocation("Eledhel");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    string depositRequestId = sprintf("persist-deposit-%d-%d", time(),
        random(1000000000));
    string secondDepositRequestId = sprintf("persist-deposit-%d-%d",
        time(), random(1000000000));
    string withdrawalRequestId = sprintf("persist-withdraw-%d-%d", time(),
        random(1000000000));
    mapping personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    int startingPersonal = member(personalInventory, oakPath) ?
        personalInventory[oakPath] : 0;
    mapping warehouse = Player.getWarehouse("Eledhel");
    int startingWarehouse = member(warehouse["inventory"], oakPath) ?
        warehouse["inventory"][oakPath] : 0;
    object oak = clone_object(oakPath);
    oak->set("quantity", 5);
    move_object(oak, Player);

    ExpectTrue(getService("warehouse")->transferPersonalInventoryToWarehouse(
        Player, oakPath, 2, "Eledhel", depositRequestId));
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(startingPersonal + 3, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player.getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectTrue(getService("warehouse")->transferPersonalInventoryToWarehouse(
        Player, oakPath, 2, "Eledhel", depositRequestId));
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(startingPersonal + 3, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player.getWarehouse("Eledhel")["inventory"][oakPath]);

    object finalOak = clone_object(oakPath);
    finalOak->set("quantity", 1);
    move_object(finalOak, Player);
    ExpectTrue(getService("warehouse")->transferPersonalInventoryToWarehouse(
        Player, oakPath, 1, "Eledhel", secondDepositRequestId));
    reloadPersistenceTestPlayer();

    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(startingPersonal + 3, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 3,
        Player.getWarehouse("Eledhel")["inventory"][oakPath]);

    int stackCountBeforeWithdrawal = personalItemStackCount(Player, oakPath);
    ExpectTrue(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 1, "Eledhel", withdrawalRequestId));
    reloadPersistenceTestPlayer();

    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(stackCountBeforeWithdrawal,
        personalItemStackCount(Player, oakPath),
        "A persisted withdrawal should merge into the existing stack");
    ExpectEq(startingPersonal + 4, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player.getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectTrue(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 1, "Eledhel", withdrawalRequestId));
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(stackCountBeforeWithdrawal,
        personalItemStackCount(Player, oakPath),
        "Replaying a withdrawal must not create another stack");
    ExpectEq(startingPersonal + 4, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player.getWarehouse("Eledhel")["inventory"][oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void LostPersonalTransferCommitResponsesReplayWithoutDuplicateMovement()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.initializeTrader();
    getService("trading")->setupStartingChoice(Player, 1);
    Player.setCurrentLocation("Eledhel");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    mapping personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    int startingPersonal = member(personalInventory, oakPath) ?
        personalInventory[oakPath] : 0;
    mapping warehouse = Player->getWarehouse("Eledhel");
    int startingWarehouse = member(warehouse["inventory"], oakPath) ?
        warehouse["inventory"][oakPath] : 0;
    object oak = clone_object(oakPath);
    oak->set("quantity", 5);
    move_object(oak, Player);
    string depositRequestId = sprintf("ambiguous-deposit-%d-%d",
        time(), random(1000000000));

    ExpectTrue(Player->setLostPlayerSaveResponseForTesting(2));
    ExpectFalse(getService("warehouse")->transferPersonalInventoryToWarehouse(
        Player, oakPath, 2, "Eledhel", depositRequestId));
    mixed saveFailure = catch(Player->save(); nolog);
    ExpectTrue(stringp(saveFailure),
        "An uncertain deposit save must block further persistence.");
    ExpectEq(5, oak->query("quantity"));
    ExpectEq(startingWarehouse,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(startingPersonal + 3, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectTrue(sizeof(Player->getPersonalWarehouseTransferReceipt(
        depositRequestId)) > 0,
        "The committed deposit receipt should survive reconnect.");

    ExpectTrue(getService("warehouse")->transferPersonalInventoryToWarehouse(
        Player, oakPath, 2, "Eledhel", depositRequestId),
        "Retrying a committed deposit should return its receipt.");
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(startingPersonal + 3, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 2,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);

    int personalBeforeWithdrawal = personalInventory[oakPath];
    string withdrawalRequestId = sprintf("ambiguous-withdrawal-%d-%d",
        time(), random(1000000000));
    ExpectTrue(Player->setLostPlayerSaveResponseForTesting(2));
    ExpectFalse(getService("warehouse")->
        transferWarehouseToPersonalInventory(Player, oakPath, 1, "Eledhel",
            withdrawalRequestId));
    saveFailure = catch(Player->save(); nolog);
    ExpectTrue(stringp(saveFailure),
        "An uncertain withdrawal save must block further persistence.");

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(personalBeforeWithdrawal + 1, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 1,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectTrue(sizeof(Player->getPersonalWarehouseTransferReceipt(
        withdrawalRequestId)) > 0,
        "The committed withdrawal receipt should survive reconnect.");

    ExpectTrue(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 1, "Eledhel", withdrawalRequestId),
        "Retrying a committed withdrawal should return its receipt.");
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(personalBeforeWithdrawal + 1, personalInventory[oakPath]);
    ExpectEq(startingWarehouse + 1,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void LostBankTransactionCommitResponsesReplayWithoutDuplicateEffects()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    Player.restore("gorthaur");
    Player.initializeTrader();

    string *types = ({ "deposit", "withdraw", "borrow", "repay" });
    string requestPrefix = sprintf("bank-replay-%d", time());
    for (int index = 0; index < sizeof(types); index++)
    {
        mapping state = Player->getTradingFinancialState();
        state["cash"] = types[index] == "deposit" ||
            types[index] == "borrow" || types[index] == "repay" ? 400 : 0;
        state["bank"] = types[index] == "withdraw" ? 400 : 0;
        state["debt"] = types[index] == "repay" ? 500 : 0;
        Player->setTradingFinancialState(state);
        Player.save();

        string requestId = sprintf("%s-%d", requestPrefix, index);
        ExpectTrue(Player->setLostPlayerSaveResponseForTesting(2));
        ExpectEq(3, getService("trading")->executeBankTransaction(Player,
            types[index], 100, requestId));
        mixed saveFailure = catch(Player.save(); nolog);
        ExpectTrue(stringp(saveFailure),
            "An uncertain bank save must block persistence until reconnect.");

        reloadPersistenceTestPlayer();
        mapping restored = Player->getTradingFinancialState();
        mapping receipt = Player->getBankTransactionReceipt(requestId);
        ExpectEq(types[index], receipt["type"]);
        ExpectEq(100, receipt["amount"]);

        switch (types[index])
        {
            case "deposit":
                ExpectEq(300, restored["cash"]);
                ExpectEq(100, restored["bank"]);
                break;
            case "withdraw":
                ExpectEq(100, restored["cash"]);
                ExpectEq(300, restored["bank"]);
                break;
            case "borrow":
                ExpectEq(500, restored["cash"]);
                ExpectEq(100, restored["debt"]);
                break;
            case "repay":
                ExpectEq(300, restored["cash"]);
                ExpectEq(400, restored["debt"]);
                break;
        }

        ExpectEq(4, getService("trading")->executeBankTransaction(Player,
            types[index], 100, requestId));
        restored = Player->getTradingFinancialState();
        switch (types[index])
        {
            case "deposit":
                ExpectEq(300, restored["cash"]);
                ExpectEq(100, restored["bank"]);
                break;
            case "withdraw":
                ExpectEq(100, restored["cash"]);
                ExpectEq(300, restored["bank"]);
                break;
            case "borrow":
                ExpectEq(500, restored["cash"]);
                ExpectEq(100, restored["debt"]);
                break;
            case "repay":
                ExpectEq(300, restored["cash"]);
                ExpectEq(400, restored["debt"]);
                break;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void DomainStorehouseTransferPersistsLedgerAndInventoryTogether()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    holding["upgrades"]["storage northwest castle building"] = ([
        "name": "Storehouse",
        "construction completion": time(),
        "selected sections": ([
            "storage floorplan": ([ "selection": "warehouse" ])
        ])
    ]);

    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    mapping personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    int startingPersonal = member(personalInventory, oakPath) ?
        personalInventory[oakPath] : 0;
    object oak = clone_object(oakPath);
    oak->set("quantity", 3);
    move_object(oak, Player);

    string requestId = sprintf("domain-storehouse-%d-1", time());
    ExpectTrue(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oakPath, 2,
            "argalach castle", requestId));
    reloadPersistenceTestPlayer();

    ExpectTrue(getService("domain")->
        transferPersonalInventoryToDomainStorehouse(Player, oakPath, 2,
            "argalach castle", requestId));
    mapping storehouse =
        getService("domain")->getDomainStorehouse(Player, "argalach castle");
    personalInventory =
        getService("warehouse")->getPersonalWarehouseInventory(Player);
    ExpectEq(2, storehouse["inventory"][oakPath]);
    ExpectEq(startingPersonal + 1, personalInventory[oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void HoldingDispatchPersistsThroughDatabaseRestoreAndFreshDueWork()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    OriginalGorthaurData = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);

    Player.restore("gorthaur");
    Player.addPlayerHolding("argalach castle");
    Player.initializeTrader();
    getService("trading")->setupStartingChoice(Player, 1);
    Player.addCash(2000);
    Player.setCurrentLocation("argalach castle");

    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    enablePersistenceStorehouse(([ oakPath: 3 ]));
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    mapping warehouse = Player->getWarehouse("Eledhel");
    int startingWarehouseQuantity =
        mappingp(warehouse["inventory"]) &&
        member(warehouse["inventory"], oakPath) ?
            warehouse["inventory"][oakPath] : 0;

    object vehicle = Player.addVehicle("caravel", "argalach castle");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
    vehicle->set("components", ([
        "cargo1": "small cargo hold",
        "cargo2": "small cargo hold"
    ]));
    string vehicleId = Player->getTraderVehicleId(vehicle);
    string transferId = sprintf("domain-storehouse-%d-1", time());
    object domainService = getService("domain");
    ExpectTrue(domainService->transferDomainStorehouseToVehicleForPlayer(
        Player, oakPath, 2, "argalach castle", transferId, vehicleId));
    ExpectEq(1, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oakPath]);
    ExpectEq(2, vehicle->getCargoQuantity(oakPath));

    object dispatchService = getService("holdingFleetDispatch");
    ExpectTrue(dispatchService->setEncounterForTesting(99, "", ([])));
    string requestId = sprintf("holding-dispatch-%d-1", time());
    mapping started = dispatchService->startHoldingFleetDispatch(Player,
        requestId, vehicleId, "Eledhel");
    ExpectTrue(started["success"], started["reason"]);
    int arrivalMinute = started["dispatch"]["arrival minute"];

    reloadPersistenceTestPlayer();
    vehicle = Player->getTraderVehicleById(vehicleId);
    ExpectTrue(objectp(vehicle));
    ExpectEq(2, vehicle->getCargoQuantity(oakPath));
    ExpectTrue(domainService->transferDomainStorehouseToVehicleForPlayer(
        Player, oakPath, 2, "argalach castle", transferId, vehicleId));
    ExpectEq(1, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][oakPath]);
    ExpectEq(2, vehicle->getCargoQuantity(oakPath));

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping snapshot = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);
    object dueWork = clone_object("/lib/services/dueWorkService.c");
    mapping arrival = dueWork->processDueWorkSnapshotForTesting(snapshot,
        arrivalMinute);
    ExpectTrue(arrival["success"], arrival["error"]);
    ExpectEq("arrived", arrival["data"]["trader"]["company"]
        ["holding fleet dispatches"][requestId]["status"]);
    ExpectTrue(dueWork->saveDueWorkSnapshotForTesting("gorthaur",
        arrival["data"]));
    destruct(dueWork);

    reloadPersistenceTestPlayer();
    vehicle = Player->getTraderVehicleById(vehicleId);
    mapping dispatchStatus =
        dispatchService->getHoldingFleetDispatchStatus(Player,
        requestId);
    ExpectEq("arrived", dispatchStatus["dispatch"]["status"]);
    ExpectEq("holding-dispatch-arrival:" + requestId,
        dispatchStatus["dispatch"]["arrival receipt"]);
    ExpectEq("Eledhel", vehicle->getLocation());
    ExpectEq(2, vehicle->getCargoQuantity(oakPath));

    dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    snapshot = dataAccess->getPlayerData("gorthaur");
    destruct(dataAccess);
    dueWork = clone_object("/lib/services/dueWorkService.c");
    mapping replay = dueWork->processDueWorkSnapshotForTesting(snapshot,
        arrivalMinute);
    ExpectTrue(replay["success"]);
    ExpectFalse(replay["changed"]);
    ExpectEq("holding-dispatch-arrival:" + requestId,
        replay["data"]["trader"]["company"]
            ["holding fleet dispatches"][requestId]["arrival receipt"]);
    destruct(dueWork);

    mapping claimed = dispatchService->claimHoldingFleetDispatch(Player,
        requestId);
    ExpectTrue(claimed["success"], claimed["reason"]);
    reloadPersistenceTestPlayer();
    mapping repeatedClaim = dispatchService->claimHoldingFleetDispatch(
        Player, requestId);
    ExpectTrue(repeatedClaim["success"], repeatedClaim["reason"]);
    reloadPersistenceTestPlayer();
    vehicle = Player->getTraderVehicleById(vehicleId);
    warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(startingWarehouseQuantity + 2,
        warehouse["inventory"][oakPath]);
    ExpectEq(0, vehicle->getCargoQuantity(oakPath));
    mapping delivered =
        dispatchService->getHoldingFleetDispatchStatus(Player, requestId);
    ExpectEq("delivered", delivered["dispatch"]["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerAttributesRestored()
{
    Player.restore("gorthaur");
    ExpectEq(10, Player.attributeValue("strength", 1));
    ExpectEq(11, Player.attributeValue("intelligence", 1));
    ExpectEq(12, Player.attributeValue("dexterity", 1));
    ExpectEq(13, Player.attributeValue("wisdom", 1));
    ExpectEq(14, Player.attributeValue("constitution", 1));
    ExpectEq(15, Player.attributeValue("charisma", 1));
    ExpectEq(1, Player.attributePoints());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerBiologicalAttributesRestored()
{
    Player.restore("gorthaur");
    ExpectEq(5, Player.Intoxicated());
    ExpectEq(2, Player.Soaked());
    ExpectEq(4, Player.Stuffed());
    ExpectEq(3, Player.Drugged());
    ExpectEq(1, Player.haveHeadache());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerCombatAttributesRestored()
{
    Player.restore("gorthaur");
    ExpectEq(100, Player.hitPoints());
    ExpectEq(200, Player.maxHitPoints());
    ExpectEq(120, Player.spellPoints());
    ExpectEq(235, Player.maxSpellPoints());
    ExpectEq(140, Player.staminaPoints());
    ExpectEq(150 + (3 * Player.Con()) + (3 * Player.Str()),
        Player.maxStaminaPoints());
    ExpectEq(70, Player.Wimpy());
    ExpectTrue(Player.onKillList());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerGuildsRestored()
{
    Player.restore("gorthaur");
    ExpectEq(({ "fake mage", "blarg" }), Player.memberOfGuilds());
    ExpectEq(22, Player.effectiveLevel());
    ExpectEq(120587, Player.effectiveExperience());
    ExpectEq(16, Player.guildLevel("fake mage"));
    ExpectEq(133, Player.guildExperience("fake mage"));
    ExpectEq("acolyte", Player.guildRank("fake mage"));
    ExpectEq("the blah blah", Player.guildTitle("fake mage"));
    ExpectEq("Mage", Player.guildPretitle("fake mage"));
    ExpectFalse(Player.isAnathema("fake mage"));
    ExpectEq(2333, Player.ageWhenRankAdvanced("fake mage"));

    // Even though the guild level for fighter is 5, since they left,
    // it's effectively 0.
    ExpectEq(0, Player.guildLevel("fake fighter"));
    ExpectTrue(Player.isAnathema("fake fighter"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerQuestsRestored()
{
    Player.restore("gorthaur");
    ExpectEq(({ "/lib/tests/support/quests/fakeQuestItem.c" }), Player.activeQuests());

    object quest = load_object("/lib/tests/support/quests/fakeQuestItem.c");
    ExpectEq(sprintf("\x1b[0;36m%s\x1b[0m", "I've been asked to meet the king! I met King Tantor the Unclean of Thisplace. He seems to like me. The king asked me - ME - to be his personal manservant. Yay me!"),
        Player.questStory("/lib/tests/support/quests/fakeQuestItem.c"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerRaceRestored()
{
    Player.restore("gorthaur");
    ExpectEq("elf", Player.Race());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerResearchRestored()
{
    Player.restore("gorthaur");
    ExpectEq(3, Player.researchPoints());
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testGrantedResearchItem.c"));
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"));
    ExpectEq(({ "/lib/instances/research/domains/domainStewardship.c",
        "/lib/tests/support/research/testSecondResearchTree.c", 
        "/lib/tests/support/research/testBlargTree.c",
        "/lib/tests/support/research/testConstructedTree.c"}), Player.availableResearchTrees());
    ExpectTrue(Player.selectResearchChoice("/lib/tests/support/research/testPersistedActiveTraitResearch.c",
        "Test", "1"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerExperiencesRestored()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");

    mapping *observations = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type":"combat.kill" ]), 0, 0);

    ExpectEq(1, sizeof(observations));
    ExpectEq("combat.kill", observations[0]["type"]);
    ExpectEq("orc marauder", observations[0]["subject"]);
    ExpectEq(142, observations[0]["metadata"]["damage"]);
    ExpectEq("snow", observations[0]["context"]["weather"]);

    ExpectTrue(dataAccess.hasObservationByPlayer("gorthaur",
        ([ "type": "combat.kill" ])));
    ExpectEq(1, dataAccess.countObservationsByPlayer("gorthaur",
        ([ "type": "combat" ])));

    mapping *filtered = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type": "combat.kill", "weather": "snow", "weapon": "katana" ]),
        0, 0);
    ExpectEq(1, sizeof(filtered));

    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerRelationshipsRestored()
{
    string targetKey = "/lib/realizations/monster#fred";

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");

    ExpectTrue(dataAccess.hasRelationshipByPlayerAndTarget("gorthaur",
        targetKey));
    ExpectEq(5, dataAccess.relationshipDimensionByPlayerAndTarget("gorthaur",
        targetKey, "trust"));
    ExpectEq(2, dataAccess.relationshipDimensionByPlayerAndTarget("gorthaur",
        targetKey, "respect"));
    ExpectEq(1, sizeof(dataAccess.relationshipHistoryByPlayerAndTarget(
        "gorthaur", targetKey, ([]))));

    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerSkillsRestored()
{
    Player.restore("gorthaur");
    ExpectEq(16, Player.getSkill("long sword"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerMoneyRestored()
{
    Player.restore("gorthaur");
    ExpectEq(12345, Player.Money());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTraitsRestored()
{
    Player.restore("gorthaur");
    ExpectEq(({ "/lib/tests/support/traits/testTrait.c", 
        "/lib/tests/support/traits/testTraitWithDuration.c" }), 
        Player.Traits());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerFactionsRestored()
{
    Player.restore("gorthaur");
    ExpectTrue(Player.memberOfFaction("/lib/tests/support/factions/badGuys.c"));
    ExpectFalse(Player.memberOfFaction("/lib/tests/support/factions/goodGuys.c"));
    ExpectEq("admiring", Player.factionDispositionToward("/lib/tests/support/factions/badGuys.c"));
    ExpectEq("fearful", Player.factionDispositionToward("/lib/tests/support/factions/goodGuys.c"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerMaterialAttributesSaved()
{
    Player.restore("gorthaur");
    Player.Invisibility(1);
    Player.Gender("female");
    Player.MessageIn("a");
    Player.MessageOut("b");
    Player.MagicalMessageIn("c");
    Player.MagicalMessageOut("d");
    Player.MessageHome("e");
    Player.MessageClone("f");
    Player.Title("g");
    Player.Pretitle("h");
    Player.short("i");
    Player.description("j");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    move_object(Player, "/lib/tests/support/environment/fakeEnvironment.c");
    ExpectEq("Gorthaur", Player.Name());
    ExpectEq("female", Player.Gender());
    ExpectTrue(Player.Invisibility());
    ExpectEq("a", Player.MessageIn());
    ExpectEq("b", Player.MessageOut());
    ExpectEq("c", Player.MagicalMessageIn());
    ExpectEq("d", Player.MagicalMessageOut());
    ExpectEq("e", Player.MessageHome());
    ExpectEq("f", Player.MessageClone());
    ExpectEq("g", Player.Title());
    ExpectEq("h", Player.Pretitle());
    Player.Invisibility(1);
    ExpectEq("i", Player.short());
    ExpectEq("j", Player.description());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerAttributesSaved()
{
    Player.restore("gorthaur");
    Player.Str(6);
    Player.Int(7);
    Player.Dex(8);
    Player.Wis(9);
    Player.Con(10);
    Player.Chr(11);
    Player.addAttributePointsToSpend(4);
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    ExpectEq(6, Player.attributeValue("strength", 1));
    ExpectEq(7, Player.attributeValue("intelligence", 1));
    ExpectEq(8, Player.attributeValue("dexterity", 1));
    ExpectEq(9, Player.attributeValue("wisdom", 1));
    ExpectEq(10, Player.attributeValue("constitution", 1));
    ExpectEq(11, Player.attributeValue("charisma", 1));
    ExpectEq(5, Player.attributePoints());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerBiologicalAttributesSaved()
{
    Player.restore("gorthaur");
    Player.addIntoxication(2);
    Player.addStuffed(2);
    Player.addDrugged(2);
    Player.addSoaked(2);
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq(7, Player.Intoxicated());
    ExpectEq(4, Player.Soaked());
    ExpectEq(6, Player.Stuffed());
    ExpectEq(5, Player.Drugged());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerCombatAttributesSaved()
{
    Player.restore("gorthaur");
    ExpectEq(100, Player.hitPoints());
    ExpectEq(120, Player.spellPoints());
    ExpectEq(140, Player.staminaPoints());
    ExpectEq(70, Player.Wimpy());
    ExpectTrue(Player.onKillList());
    Player.hitPoints(10);
    Player.spellPoints(10);
    Player.staminaPoints(10);
    Player.Wimpy("40");
    Player.toggleKillList();
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq(110, Player.hitPoints());
    ExpectEq(130, Player.spellPoints());
    ExpectEq(150, Player.staminaPoints());
    ExpectEq(40, Player.Wimpy());
    ExpectFalse(Player.onKillList());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerGuildsSaved()
{
    object dict = getService("guilds");
    object mage = load_object("/lib/tests/support/guilds/mageGuild.c");
    object blarg = load_object("/lib/tests/support/guilds/blargGuild.c");

    object guild = load_object("/lib/tests/support/guilds/testGuild.c");

    Player.restore("gorthaur");
    ExpectTrue(Player.joinGuild("test"));
    Player.addExperience(2000);
    Player.save();
    ExpectTrue(Player.memberOfGuild("test"));

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    ExpectEq(122082, Player.effectiveExperience());
    ExpectTrue(Player.memberOfGuild("test"));
    ExpectEq(1,Player.guildLevel("test"));
    ExpectEq("neophyte", Player.guildRank("test"));
    ExpectEq(101, Player.guildExperience("test"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerQuestsSaved()
{
    Player.restore("gorthaur");
    Player.advanceQuestState("/lib/tests/support/quests/fakeQuestItem.c", "king is dead");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    ExpectEq(({ "/lib/tests/support/quests/fakeQuestItem.c" }), Player.completedQuests());

    object quest = load_object("/lib/tests/support/quests/fakeQuestItem.c");
    ExpectEq(sprintf("\x1b[0;36m%s\x1b[0m\x1b[0;31;1m%s\x1b[0m", "I've been "
        "asked to meet the king! I met King Tantor the Unclean of Thisplace. "
        "He seems to like me. The king asked me - ME - to be his personal "
        "manservant. Yay me! I must lay off the sauce - and the wenches. King "
        "Tantor is dead because of my night of debauchery.", " [Failure]"),
        Player.questStory("/lib/tests/support/quests/fakeQuestItem.c"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerRaceSaved()
{
    Player.restore("gorthaur");
    ExpectEq("elf", Player.Race());
    Player.Race("dwarf");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq("dwarf", Player.Race());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerResearchSaved()
{
    Player.restore("gorthaur");
    ExpectEq(4, Player.researchPoints());
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testGrantedResearchItem.c"));
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"));
    ExpectEq (({ "/lib/instances/research/domains/domainStewardship.c",
        "/lib/tests/support/research/testSecondResearchTree.c", 
        "/lib/tests/support/research/testBlargTree.c",
        "/lib/tests/support/research/testConstructedTree.c" }),
        Player.availableResearchTrees());
    ExpectTrue(Player.selectResearchChoice("/lib/tests/support/research/testPersistedActiveTraitResearch.c",
        "Test", "1"));
    Player.initiateResearch("/lib/tests/support/research/testPointsResearchItem.c");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq(3, Player.researchPoints());
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testPointsResearchItem.c"));
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testPersistedActiveTraitResearch.c"));
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"));
    ExpectTrue(Player.sustainedResearchIsActive("/lib/tests/support/research/testSustainedResearchItem.c"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerExperiencesSaved()
{
    Player.restore("gorthaur");
    mapping recorded = Player.recordObservation(([
        "type": "movement.enter",
        "subject": "tol-dhurath temple",
        "participants": ({ }),
        "timestamp": 1234,
        "location": "/areas/tol-dhurath/entry/1x0.c",
        "context": ([
            "terrain": "forest",
            "details": ([ "wind": "north", "conditions": ({ "snow", "ice" }) ])
        ]),
        "metadata": ([
            "speed": "walk",
            "measurements": ({ "slow", 2 })
        ])
    ]));
    ExpectTrue(Player.hasObservation(([ "type": "combat.kill" ])));

    recorded["context"]["details"]["wind"] = "east";
    recorded["metadata"]["measurements"][0] = "fast";

    Player.save();

    object restoredPlayer = clone_object("/lib/realizations/player.c");
    restoredPlayer.restore("gorthaur");

    ExpectTrue(restoredPlayer.hasObservation(([
        "type": "movement.enter", "terrain": "forest" ])));
    mapping *observations = restoredPlayer.queryObservations(([
        "type": "movement.enter" ]));
    ExpectFalse(member(recorded, "ID"));
    ExpectTrue(to_int(observations[0]["ID"]) > 0);
    ExpectEq(observations[0]["ID"], Player.queryObservations(([
        "type": "movement.enter" ]))[0]["ID"]);
    ExpectEq("north", observations[0]["context"]["details"]["wind"]);
    ExpectEq(({ "snow", "ice" }),
        observations[0]["context"]["details"]["conditions"]);
    ExpectEq(({ "slow", 2 }), observations[0]["metadata"]["measurements"]);
    ExpectEq(1, restoredPlayer.countObservations(([
        "type": "movement.enter",
        "context": ([ "details": ([ "wind": "north" ]) ])
    ])));
    ExpectTrue(restoredPlayer.hasObservation(([ "type": "combat.kill" ])));
    restoredPlayer.restore("gorthaur");
    ExpectEq(1, restoredPlayer.countObservations(([
        "type": "movement.enter",
        "timestamp": 1234
    ])));

    destruct(restoredPlayer);
}

/////////////////////////////////////////////////////////////////////////////
void ExperiencesV2CodecPreservesScalarsAndDelimiters()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping context = ([
        "": "",
        "note##:=:": "a##b:=:c:@experience-v1@",
        "nested": ([ "empty": ([]), "list": ({ }) ])
    ]);
    mapping metadata = ([
        "ratio": 1.25,
        "negative": -2.5,
        "count": -7,
        "values": ({ "", 0, 3.5, "##:=:" })
    ]);
    mapping recorded = dataAccess.recordObservation("gorthaur", ([
        "type": "test.codec.v2",
        "participants": ({ "", "a##b:=:c" }),
        "context": context,
        "metadata": metadata
    ]));
    ExpectTrue(stringp(recorded["ID"]));
    ExpectTrue(to_int(recorded["ID"]) > 0);
    ExpectFalse(member(recorded, "_observationId"));

    dataAccess.recordObservation("gorthaur", recorded);
    mapping *observations = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type": "test.codec.v2" ]));
    ExpectEq(1, sizeof(observations));
    ExpectEq(recorded["ID"], observations[0]["ID"]);
    ExpectEq(context, observations[0]["context"]);
    ExpectEq(metadata, observations[0]["metadata"]);
    ExpectTrue(floatp(observations[0]["metadata"]["ratio"]));
    ExpectTrue(intp(observations[0]["metadata"]["count"]));
    ExpectEq(({ "", "a##b:=:c" }), observations[0]["participants"]);

    int dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "use " + RealmsDatabase() + ";");
    db_exec(dbHandle, sprintf("select participants, observationContext, "
        "observationMetadata from experienceObservations "
        "where id = %d;", to_int(recorded["ID"])));
    mixed row = db_fetch(dbHandle);
    ExpectSubStringMatch("@experiences-v2@array:", row[0]);
    ExpectSubStringMatch("@experiences-v2@mapping:", row[1]);
    ExpectSubStringMatch("string:0:", row[1]);
    ExpectSubStringMatch("integer:2:-7", row[2]);
    ExpectSubStringMatch("float:", row[2]);
    while (db_fetch(dbHandle));
    db_close(dbHandle);
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void PersistedSocialExperienceUnlocksRealResearch()
{
    string research = "/lib/tests/support/research/observant-diplomat.c";
    Player.restore("gorthaur");
    object room = clone_object("/lib/environment/environment.c");
    move_object(Player, room);
    object soul = load_object("/lib/commands/player/soul.c");
    ExpectFalse(Player.canResearch(research));
    ExpectFalse(Player.initiateResearch(research));
    ExpectTrue(soul.execute("smile", Player));
    ExpectTrue(Player.hasObservation(([
        "type": "social.emote",
        "action": "smile"
    ])));
    Player.save();
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectTrue(Player.canResearch(research));
    Player.addResearchPoints(1);
    ExpectTrue(Player.initiateResearch(research));
    ExpectTrue(Player.isResearched(research));
    Player.save();
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectTrue(Player.isResearched(research));
    destruct(room);
}

/////////////////////////////////////////////////////////////////////////////
private void saveEncodedExperience(string type, string participants,
    string context, string metadata)
{
    int dbHandle = db_connect(RealmsDatabase());
    db_exec(dbHandle, "use " + RealmsDatabase() + ";");
    db_exec(dbHandle, "select id from players where name = 'gorthaur';");
    mixed playerRow = db_fetch(dbHandle);
    while (db_fetch(dbHandle));
    db_exec(dbHandle, sprintf("call saveExperienceObservation("
        "'',%d,'%s','','','%s',777,'','%s','%s');",
        to_int(playerRow[0]),
        db_conv_string(type), db_conv_string(participants),
        db_conv_string(context), db_conv_string(metadata)));
    while (db_fetch(dbHandle));
    db_close(dbHandle);
}

/////////////////////////////////////////////////////////////////////////////
void ExperiencesLegacyV1CodecRemainsReadable()
{
    string nestedPayload = "1:string:5:countinteger:2:-7";
    string contextPayload = "3:string:5:emptystring:0:"
        "string:4:notestring:8:a##b:=:c" +
        sprintf("string:6:nestedmapping:%d:%s", sizeof(nestedPayload),
            nestedPayload);
    string metadataPayload = "1:string:5:ratiofloat:4:1.25";
    saveEncodedExperience("test.codec.v1",
        "@experience-v1@array:28:2:string:0:string:8:a##b:=:c",
        sprintf("@experience-v1@mapping:%d:%s", sizeof(contextPayload),
            contextPayload),
        sprintf("@experience-v1@mapping:%d:%s", sizeof(metadataPayload),
            metadataPayload));

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping *observations = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type": "test.codec.v1" ]));
    ExpectEq(1, sizeof(observations));
    ExpectEq(({ "", "a##b:=:c" }), observations[0]["participants"]);
    ExpectEq(([ "empty": "", "note": "a##b:=:c",
        "nested": ([ "count": -7 ]) ]), observations[0]["context"]);
    ExpectEq(([ "ratio": 1.25 ]), observations[0]["metadata"]);
    ExpectTrue(floatp(observations[0]["metadata"]["ratio"]));
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void ExperiencesLegacyPlainCodecRemainsReadable()
{
    saveEncodedExperience("test.codec.plain", "first##second",
        "weather:=:snow##count:=:-7", "damage:=:142##note:=:\"old\"");
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    mapping *observations = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type": "test.codec.plain" ]));
    ExpectEq(1, sizeof(observations));
    ExpectEq(({ "first", "second" }), observations[0]["participants"]);
    ExpectEq(([ "weather": "snow", "count": -7 ]),
        observations[0]["context"]);
    ExpectEq(([ "damage": 142, "note": "old" ]),
        observations[0]["metadata"]);
    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void StalePlayerSaveDoesNotDeleteNewObservations()
{
    Player.restore("gorthaur");
    object stalePlayer = clone_object("/lib/realizations/player.c");
    stalePlayer.restore("gorthaur");

    Player.recordObservation(([ "type": "test.append.first" ]));
    Player.save();

    stalePlayer.recordObservation(([ "type": "test.append.second" ]));
    string error = catch(stalePlayer->save(); nolog);
    ExpectTrue(stringp(error));
    destruct(stalePlayer);

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    ExpectEq(1, dataAccess.countObservationsByPlayer("gorthaur",
        ([ "type": "test.append.first" ])));
    ExpectEq(1, dataAccess.countObservationsByPlayer("gorthaur",
        ([ "type": "test.append.second" ])));

    destruct(dataAccess);
    destruct(stalePlayer);
}

/////////////////////////////////////////////////////////////////////////////
void FilteredObservationsPaginationAppliesAfterMatching()
{
    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    dataAccess.recordObservation("gorthaur", ([
        "type": "test.page.match",
        "subject": "first"
    ]));
    dataAccess.recordObservation("gorthaur", ([
        "type": "test.page.skip",
        "subject": "unmatched"
    ]));
    dataAccess.recordObservation("gorthaur", ([
        "type": "test.page.match",
        "subject": "second"
    ]));

    mapping *page = dataAccess.queryObservationsByPlayer("gorthaur",
        ([ "type": "test.page.match" ]), 1, 1);

    ExpectEq(1, sizeof(page));
    ExpectEq("second", page[0]["subject"]);

    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerRelationshipsSaved()
{
    string targetKey = "/lib/realizations/monster#fred";

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");

    dataAccess.updateRelationshipByPlayerAndTarget("gorthaur", targetKey,
        ([ "trust": 3 ]),
        ([ "event": "gift" ]),
        ([ "item": "amulet" ]),
        "relationship.gift");

    ExpectEq(8, dataAccess.relationshipDimensionByPlayerAndTarget("gorthaur",
        targetKey, "trust"));
    ExpectEq(1, sizeof(dataAccess.relationshipHistoryByPlayerAndTarget(
        "gorthaur", targetKey, ([]))));

    destruct(dataAccess);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerSkillsSaved()
{
    Player.restore("gorthaur");
    ExpectEq(21, Player.getSkill("long sword"));
    ExpectEq(7, Player.AvailableSkillPoints());
    Player.addSkillPoints(40);
    Player.advanceSkill("long sword", 5);
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq(26, Player.getSkill("long sword"));
    ExpectEq(42, Player.AvailableSkillPoints());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTraitsSaved()
{
    Player.restore("gorthaur");
    ExpectEq(({ "/lib/tests/support/traits/testTrait.c", 
        "/lib/tests/support/traits/testTraitWithDuration.c" }),
        Player.Traits());
    Player.addTrait("/lib/instances/traits/personality/abrasive.c");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectEq(({ "/lib/instances/traits/personality/abrasive.c", 
        "/lib/tests/support/traits/testTrait.c", 
        "/lib/tests/support/traits/testTraitWithDuration.c" }),
        Player.Traits());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerInventorySaved()
{
    Player.restore("gorthaur");

    move_object(clone_object("/lib/tests/support/items/testSword.c"), Player);
    Player.addMoney(200000);
    Player.save();
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    ExpectFalse(present("Sword of Weasels", Player));
    ExpectEq(0, Player.Money());
    Player.restore("gorthaur");
    ExpectTrue(present("Sword of Weasels", Player)); 
    ExpectEq(212345, Player.Money());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerCanSaveMultiplesOfSameBlueprint()
{
    Player.restore("gorthaur");

    ExpectEq(0, sizeof(all_inventory(Player)));
    move_object(clone_object("/lib/tests/support/items/testSword.c"), Player);
    move_object(clone_object("/lib/tests/support/items/testSword.c"), Player);
    Player.save();
    ExpectEq(2, sizeof(all_inventory(Player)));
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    ExpectEq(0, sizeof(all_inventory(Player)));
    Player.restore("gorthaur");

    object *items = all_inventory(Player);
    ExpectEq(2, sizeof(items));
    ExpectEq("/lib/tests/support/items/testSword.c", items[0]);
    ExpectEq("/lib/tests/support/items/testSword.c", items[1]);
}

/////////////////////////////////////////////////////////////////////////////
void ModifierObjectsAreSavedAndRestored()
{
    Player.restore("gorthaur");
    object modifier = clone_object("/lib/items/modifierObject");
    modifier.set("fully qualified name", "blah");
    modifier.set("bonus hit points", 6);

    ExpectEq(({}), Player.registeredInventoryObjects());
    ExpectEq(1, modifier.set("registration list", ({ Player })), "registration list can be set");
    ExpectEq(({"/lib/items/modifierObject.c"}), Player.registeredInventoryObjects());
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    ExpectEq(({}), Player.registeredInventoryObjects());
    Player.restore("gorthaur");

    ExpectEq(({"/lib/items/modifierObject.c"}), Player.registeredInventoryObjects());
    object item = Player.registeredInventoryObject("blah");
    ExpectTrue(item);
    ExpectEq(6, item.query("bonus hit points"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerInventoryMaintainsWieldedAndWornStateWhenEquippedAtSave()
{
    getService("environment");

    ToggleCallOutBypass();
    Player.restore("gorthaur");

    object weapon = clone_object("/lib/instances/items/weapons/swords/long-sword.c");
    weapon.set("name", "Sword of Weasels");
    move_object(weapon, Player);
    ExpectTrue(weapon.equip("Sword of Weasels"), "sword equip succeeded");
    ExpectTrue(Player.isEquipped(weapon), "sword equipped");

    object shield = clone_object("/lib/items/weapon");
    shield.set("name", "Shield of Weasels");
    shield.set("defense class", 1);
    shield.set("material", "steel");
    shield.set("craftsmanship", 20);
    shield.set("weapon type", "shield");
    move_object(shield, Player);
    ExpectTrue(shield.equip("Shield of Weasels"), "shield equip succeeded");
    ExpectTrue(Player.isEquipped(shield), "shield equipped");

    object armor = clone_object("/lib/items/armor");
    armor.set("name", "Armor of Weasels");
    armor.set("bonus hit points", 4);
    armor.set("armor class", 5);
    armor.set("armor type", "chainmail");
    move_object(armor, Player);
    ExpectTrue(armor.equip("Armor of Weasels"), "armor equip succeeded");
    ExpectTrue(Player.isEquipped(armor), "armor equipped");

    Player.save();

    destruct(armor);
    destruct(weapon);
    destruct(shield);
    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    ExpectFalse(present("Sword of Weasels", Player), "sword not present after re-clone");
    Player.restore("gorthaur");
    ExpectTrue(present("Sword of Weasels", Player), "sword equip after re-clone");
    ExpectEq("/lib/instances/items/weapons/swords/long-sword.c",
        Player.equipmentInSlot("wielded primary"), "sword wielded after re-clone");

    shield = Player.equipmentInSlot("wielded offhand");
    ExpectEq("/lib/items/weapon.c", shield, "shield still in slot");
    // It's also important that the "generic" items maintain set data!
    ExpectEq("Shield of Weasels", shield.query("name"));

    armor = Player.equipmentInSlot("armor");
    ExpectEq("/lib/items/armor.c", armor, "armor still in slot");
    // It's also important that the "generic" items maintain set data!
    ExpectEq("Armor of Weasels", armor.query("name"));
    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void PlayerFactionsSaved()
{
    Player.restore("gorthaur");
    ExpectTrue(Player.memberOfFaction("/lib/tests/support/factions/badGuys.c"));
    Player.leaveFaction("/lib/tests/support/factions/badGuys.c");
    Player.save();
    destruct(Player);

    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectFalse(Player.memberOfFaction("/lib/tests/support/factions/badGuys.c"));
    ExpectEq("betrayed", Player.factionDispositionToward("/lib/tests/support/factions/badGuys.c"));
}

/////////////////////////////////////////////////////////////////////////////
void CombatStatisticsCorrectlyApplied()
{
    Player.restore("gorthaur");

    object foe = clone_object("/lib/realizations/monster.c");
    foe.Name("Rargh!");
    foe.Race("orc");
    foe.effectiveLevel(8);

    Player.saveCombatStatistics(Player, foe);

    ExpectTrue(Player.bestKillMeetsLevel(8));
    ExpectTrue(Player.racialKillsMeetCount("orc", 1));
}

/////////////////////////////////////////////////////////////////////////////
void GetBestKillReturnsBestKill()
{
    Player.restore("gorthaur");

    object foe = clone_object("/lib/realizations/monster.c");
    foe.Name("blarg");
    foe.Race("orc");
    foe.effectiveLevel(18);

    Player.saveCombatStatistics(Player, foe);

    ExpectEq((["name": "Blarg",
               "level" : 18,
               "key" : "/lib/realizations/monster.c#Blarg",
               "times killed" : 1]),
        Player.getBestKill("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void GetNemesisReturnsNemesis()
{
    Player.restore("gorthaur");

    object foe = clone_object("/lib/realizations/monster.c");
    foe.Name("Rargh!");
    foe.Race("orc");
    foe.effectiveLevel(8);

    Player.saveCombatStatistics(Player, foe);

    ExpectEq((["name": "Rargh!",
               "level" : 8,
               "key" : "/lib/realizations/monster.c#Rargh!",
               "times killed" : 2]),
        Player.getNemesis("gorthaur"));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerTypeReturnsForWizard()
{
    object wizard = clone_object("/lib/realizations/wizard.c");
    wizard.restore("earl");
    ExpectEq(({ "admin", "apprentice", "creator", "elder", "highwizard", "player", "senior", "wizard" }),
        wizard.groups());
    destruct(wizard);
}

/////////////////////////////////////////////////////////////////////////////
void OpinionOfCharacterReturnsCorrectValue()
{
    Player.restore("gorthaur");
    object foe = clone_object("/lib/realizations/monster.c");
    foe.Name("Betty");

    ExpectEq(0, Player.opinionOfCharacter(foe));
    ExpectEq(5, Player.opinionOfCharacter(foe, 5));
    ExpectEq(11, Player.opinionOfCharacter(foe, 6));
    ExpectEq(11, Player.opinionOfCharacter(foe));
}

/////////////////////////////////////////////////////////////////////////////
void CharacterStateReturnsCorrectValue()
{
    Player.restore("gorthaur");
    object foe = clone_object("/lib/realizations/monster.c");
    foe.Name("Betty");

    ExpectEq(0, Player.characterState(foe));
    ExpectEq("some state", Player.characterState(foe, "some state"));
    ExpectEq("new state", Player.characterState(foe, "new state"));
    ExpectEq("new state", Player.characterState(foe));
}

/////////////////////////////////////////////////////////////////////////////
void HeartBeatChecksForLinkDeathThenSavesAndDestroysTheLinkDead()
{
    ToggleInteractive();
    Player.restore("gorthaur");
    setUsers(({ Player }));
    Player.heart_beat();

    ExpectTrue(Player);
    ExpectEq(StartLocation(), Player.savedLocation());

    move_object(Player, "/lib/tests/support/environment/startingRoom.c");
    setUsers(({ }));

    Player.heart_beat();
    ExpectFalse(Player);

    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    ExpectEq("/lib/tests/support/environment/startingRoom", Player.savedLocation());
    ToggleInteractive();
}

/////////////////////////////////////////////////////////////////////////////
void PlayerSettingsSaved()
{
    Player.restore("gorthaur");
    Player.setBusy("on");
    Player.setEarmuffs("on");
    Player.pageSize(35);
    Player.colorConfiguration("24-bit");
    Player.charsetConfiguration("unicode");
    Player.combatVerbosity("digest");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");

    ExpectTrue(Player.isBusy());
    ExpectTrue(Player.isEarmuffed());
    ExpectEq(35, Player.pageSize());
    ExpectEq("24-bit", Player.colorConfiguration());
    ExpectEq("unicode", Player.charsetConfiguration());
    ExpectEq("digest", Player.combatVerbosity());
    ExpectEq(5, Player.attributePoints());
}

/////////////////////////////////////////////////////////////////////////////
void PlayerBlockSettingsSaved()
{
    Player.restore("gorthaur");
    Player.block("gorthaur");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectTrue(Player.blocked(Player));

    Player.unblock("gorthaur");
    Player.save();

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectFalse(Player.blocked(Player));
}

/////////////////////////////////////////////////////////////////////////////
void PlayerRemoveGuildRemovesPersistedData()
{
    object blarg = load_object("/lib/tests/support/guilds/blargGuild.c");

    Player.restore("gorthaur");
    ExpectTrue(Player.memberOfGuild("blarg"), "Is member of blarg");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testGrantedResearchItem.c"), "granted research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/compositeResearchItemA.c"), "A research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/compositeResearchItemB.c"), "B research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/compositeResearchItemC.c"), "C research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/compositeRoot.c"), "compositeRoot research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"), "sustained research is researched");
    ExpectEq(({ "/lib/instances/research/domains/domainStewardship.c",
        "/lib/tests/support/research/testSecondResearchTree.c", 
        "/lib/tests/support/research/testBlargTree.c",
        "/lib/tests/support/research/testConstructedTree.c" }),
        Player.availableResearchTrees());
    ExpectTrue(member(Player.getCompositeResearch("/lib/tests/support/research/compositeRoot.c"), "Song of the Weasels"), "Composite present");

    ExpectTrue(Player.isResearched("/lib/tests/support/research/constructedRoot.c"), "constructedRoot research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/constructedFormA.c"), "constructedFormA research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/constructedFunctionA.c"), "constructedFunctionA research is researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/constructedEffectA.c"), "constructedEffectA research is researched");
    ExpectTrue(member(Player.getConstructedResearch("/lib/tests/support/research/constructedRoot.c"), "Bolt of Doom"), "Bolt of Doom present");

    Player.removeGuild("blarg");

    ExpectFalse(Player.memberOfGuild("blarg"), "Is not member of blarg");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testGrantedResearchItem.c"), "granted research is researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemA.c"), "A research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemB.c"), "B research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemC.c"), "C research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeRoot.c"), "compositeRoot research is not researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"), "sustained research is researched");
    ExpectEq(({ "/lib/instances/research/domains/domainStewardship.c",
        "/lib/tests/support/research/testSecondResearchTree.c" }),
        Player.availableResearchTrees());
    ExpectFalse(member(Player.getCompositeResearch("/lib/tests/support/research/compositeRoot.c"), "Song of the Weasels"), "Composite present");

    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedRoot.c"), "constructedRoot research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedFormA.c"), "constructedFormA research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedFunctionA.c"), "constructedFunctionA research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedEffectA.c"), "constructedEffectA research is not researched");
    ExpectFalse(member(Player.getConstructedResearch("/lib/tests/support/research/constructedRoot.c"), "Bolt of Doom"), "Bolt of Doom not present");

    destruct(Player);
    Player = clone_object("/lib/realizations/player.c");
    Player.restore("gorthaur");
    ExpectFalse(Player.memberOfGuild("blarg"), "Is not member of blarg");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testGrantedResearchItem.c"), "granted research is researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemA.c"), "A research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemB.c"), "B research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeResearchItemC.c"), "C research is not researched");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/compositeRoot.c"), "compositeRoot research is not researched");
    ExpectTrue(Player.isResearched("/lib/tests/support/research/testSustainedResearchItem.c"), "sustained research is researched");
    ExpectEq(({ "/lib/instances/research/domains/domainStewardship.c",
        "/lib/tests/support/research/testSecondResearchTree.c" }),
        Player.availableResearchTrees());

    ExpectFalse(member(Player.getCompositeResearch("/lib/tests/support/research/compositeRoot.c"), "Song of the Weasels"));

    ExpectFalse(Player.memberOfGuild("blarg"), "Is not member of blarg after restore");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedRoot.c"), "constructedRoot research is not researched after restore");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedFormA.c"), "constructedFormA research is not researched after restore");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedFunctionA.c"), "constructedFunctionA research is not researched after restore");
    ExpectFalse(Player.isResearched("/lib/tests/support/research/constructedEffectA.c"), "constructedEffectA research is not researched after restore");
    ExpectFalse(member(Player.getConstructedResearch("/lib/tests/support/research/constructedRoot.c"), "Bolt of Doom"), "Bolt of Doom not present after restore");
}
