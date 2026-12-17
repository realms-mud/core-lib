//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Wainwright;
object Shipyard;
object YardRoom;
object Carpenter;
object Service;
mapping AssignedWorkers;
private object Database;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "findOptionByText" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    Service = getService("vehicleHull");
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("hulltest%d%d", time(), random(1000000000)));
    Player->addPlayerHolding("eledhel trading post");
    Player->addSkillPoints(10);
    Player->advanceSkill("carpentry", 2);
    Player->advanceSkill("nautical skills", 1);
    Player->addResearchPoints(3);
    Player->initializeTrader();
    Player->setCurrentLocation("eledhel trading post");
    Player->addCash(1000);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player,
        "eledhel trading post"));

    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"));
    ExpectTrue(Player->addResearchTree(
        "/lib/instances/research/vehicles/vehicleConstruction.c"));
    ExpectTrue(Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c"));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c"));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/wagons/"
            "basic-wagon-construction.c"));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/boats/basic-boatbuilding.c"));

    Carpenter = Player->addHenchman("eledhel trading post", ([
        "name": "Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    ExpectTrue(objectp(Carpenter));
    AssignedWorkers = ([
        "carpenter": ([
            Carpenter->rosterId(): ([ "object": Carpenter ])
        ])
    ]);
    Wainwright = clone_object(
        "/lib/environment/buildings/shops/wainwright.c");
    Shipyard = clone_object(
        "/lib/environment/buildings/trades/shipYard.c");
    YardRoom = clone_object(
        "/lib/tests/support/environment/authored-encounter-environment.c");
    move_object(Player, YardRoom);
    move_object(Wainwright, YardRoom);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player)) destruct(Player);
    if (objectp(Wainwright)) destruct(Wainwright);
    if (objectp(Shipyard)) destruct(Shipyard);
    if (objectp(YardRoom)) destruct(YardRoom);
    if (objectp(Database)) destruct(Database);
}

/////////////////////////////////////////////////////////////////////////////
private void stockHandcartMaterials(object user)
{
    user->initializeTrader();
    user->setCurrentLocation("eledhel trading post");
    if (!getService("warehouse")->hasWarehouseAtLocation(user,
        "eledhel trading post"))
    {
        user->addCash(200);
        getService("warehouse")->leaseWarehouse(user,
            "eledhel trading post");
    }
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/wood/oak.c", 3,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/metal/iron.c", 1,
        "eledhel trading post");
}

/////////////////////////////////////////////////////////////////////////////
private void stockRowboatMaterials(object user)
{
    user->initializeTrader();
    user->setCurrentLocation("eledhel trading post");
    if (!getService("warehouse")->hasWarehouseAtLocation(user,
        "eledhel trading post"))
    {
        user->addCash(200);
        getService("warehouse")->leaseWarehouse(user,
            "eledhel trading post");
    }
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/wood/oak.c", 8,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/metal/iron.c", 1,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/textile/linen.c", 1,
        "eledhel trading post");
}

/////////////////////////////////////////////////////////////////////////////
private void stockCaravelMaterials(object user)
{
    user->initializeTrader();
    user->setCurrentLocation("eledhel trading post");
    if (!getService("warehouse")->hasWarehouseAtLocation(user,
        "eledhel trading post"))
    {
        user->addCash(200);
        getService("warehouse")->leaseWarehouse(user,
            "eledhel trading post");
    }
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/wood/oak.c", 60,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/metal/iron.c", 10,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(user,
        "/lib/instances/items/materials/textile/linen.c", 16,
        "eledhel trading post");
}

/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string result = "0";
    string *lines = explode(Player->caughtMessage(), "\n");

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
void HullQuotesUseExactBlueprintAndEligibleYard()
{
    mapping quote = Service->getHullConstructionQuote(Player, "handcart",
        Wainwright, "eledhel trading post",
        ([ "wood": 3, "metal": 1 ]), AssignedWorkers);

    ExpectTrue(quote["requirements met"]);
    ExpectFalse(quote["committable"]);
    ExpectEq("handcart", quote["blueprint"]);
    ExpectEq(300, quote["duration"]);
    ExpectEq(1, quote["blueprint capacity"]);
    ExpectEq(1, quote["crew required"]);
    ExpectEq("not reserved", quote["yard slot"]);

    mapping invalidId = Service->getHullConstructionQuote(Player, "cart",
        Wainwright, "eledhel trading post",
        ([ "wood": 3, "metal": 1 ]), AssignedWorkers);
    ExpectFalse(invalidId["requirements met"]);
    ExpectTrue(member(invalidId["blockers"],
        "unknown hull blueprint ID") > -1);

    mapping wagon = Service->getHullConstructionQuote(Player, "wagon",
        Wainwright, "eledhel trading post",
        ([ "wood": 12, "metal": 2, "leather": 1 ]), AssignedWorkers);
    ExpectTrue(wagon["requirements met"]);
    ExpectEq(1200, wagon["duration"]);
    ExpectEq(8, wagon["blueprint capacity"]);

    mapping unsupportedSiegeAsset = Service->getHullConstructionQuote(Player,
        "catapult", Wainwright, "eledhel trading post",
        ([ "wood": 3, "metal": 1 ]), AssignedWorkers);
    ExpectFalse(unsupportedSiegeAsset["requirements met"]);
    ExpectTrue(member(unsupportedSiegeAsset["blockers"],
        "unknown hull blueprint ID") > -1);

    mapping lockedCoveredWagon = Service->getHullConstructionQuote(Player,
        "covered wagon", Wainwright, "eledhel trading post",
        ([ "wood": 14, "metal": 2, "leather": 2, "textile": 4 ]),
        AssignedWorkers);
    ExpectFalse(lockedCoveredWagon["requirements met"]);
    ExpectTrue(member(lockedCoveredWagon["blockers"],
        "/lib/instances/research/vehicles/wagons/covered-wagons.c") > -1);

    mapping wrongYard = Service->getHullConstructionQuote(Player, "handcart",
        Shipyard, "eledhel trading post",
        ([ "wood": 3, "metal": 1 ]), AssignedWorkers);
    ExpectFalse(wrongYard["requirements met"]);
}

/////////////////////////////////////////////////////////////////////////////
void AdvancedLandHullQuotesRequireTheirResearch()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 4);
    Player->advanceSkill("sewing", 2);
    Player->advanceSkill("leatherworking", 2);
    Player->addResearchPoints(10);

    string coveredWagonResearch =
        "/lib/instances/research/vehicles/wagons/covered-wagons.c";
    string stagecoachResearch =
        "/lib/instances/research/vehicles/wagons/stagecoaches.c";

    ExpectTrue(Player->initiateResearch(coveredWagonResearch),
        "Covered wagon research should unlock from Basic Wagon Construction");
    ExpectTrue(Player->canResearch(stagecoachResearch),
        "Stagecoach research should unlock after Covered Wagons");
    ExpectTrue(Player->initiateResearch(stagecoachResearch),
        "Stagecoach research should be learnable");

    mapping coveredWagon = Service->getHullConstructionQuote(Player,
        "covered wagon", Wainwright, "eledhel trading post",
        ([ "wood": 14, "metal": 2, "leather": 2, "textile": 4 ]),
        AssignedWorkers);
    ExpectTrue(coveredWagon["requirements met"],
        sprintf("Covered wagon quote blockers: %O",
            coveredWagon["blockers"]));
    ExpectEq("wainwright", coveredWagon["yard type"]);
    ExpectEq(1500, coveredWagon["duration"]);

    mapping stagecoach = Service->getHullConstructionQuote(Player,
        "stagecoach", Wainwright, "eledhel trading post",
        ([ "wood": 10, "metal": 2, "leather": 2, "textile": 2 ]),
        AssignedWorkers);
    ExpectTrue(stagecoach["requirements met"],
        sprintf("Stagecoach quote blockers: %O",
            stagecoach["blockers"]));
    ExpectEq("wainwright", stagecoach["yard type"]);
    ExpectEq(1800, stagecoach["duration"]);

    Player->advanceSkill("metal crafting", 3);
    Player->advanceSkill("engineering", 3);
    Player->addResearchPoints(10);
    string warWagonsResearch =
        "/lib/instances/research/vehicles/wagons/war-wagons.c";
    ExpectTrue(Player->initiateResearch(warWagonsResearch),
        "War Wagon research should follow Covered Wagons");

    mapping warWagon = Service->getHullConstructionQuote(Player,
        "war wagon", Wainwright, "eledhel trading post",
        ([ "wood": 18, "metal": 6, "leather": 2 ]), AssignedWorkers);
    ExpectTrue(warWagon["requirements met"],
        sprintf("War wagon quote blockers: %O", warWagon["blockers"]));
    ExpectEq("wainwright", warWagon["yard type"]);
    ExpectEq(2100, warWagon["duration"]);
}

/////////////////////////////////////////////////////////////////////////////
void RiverHullQuotesRequireRiverVesselResearch()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 5);
    Player->advanceSkill("nautical skills", 2);
    Player->addResearchPoints(10);

    string riverVesselsResearch =
        "/lib/instances/research/vehicles/boats/river-vessels.c";
    mapping lockedBarge = Service->getHullConstructionQuote(Player, "barge",
        Shipyard, "eledhel trading post",
        ([ "wood": 30, "metal": 4, "textile": 2 ]), AssignedWorkers);
    ExpectFalse(lockedBarge["requirements met"]);
    ExpectTrue(member(lockedBarge["blockers"], riverVesselsResearch) > -1);
    ExpectTrue(Player->initiateResearch(riverVesselsResearch),
        "River Vessels should be learnable after Basic Boatbuilding");

    mapping ferry = Service->getHullConstructionQuote(Player, "ferry",
        Shipyard, "eledhel trading post",
        ([ "wood": 20, "metal": 3, "textile": 2 ]), AssignedWorkers);
    ExpectTrue(ferry["requirements met"],
        sprintf("Ferry quote blockers: %O", ferry["blockers"]));
    ExpectEq("shipyard", ferry["yard type"]);
    ExpectEq(1800, ferry["duration"]);

    mapping barge = Service->getHullConstructionQuote(Player, "barge",
        Shipyard, "eledhel trading post",
        ([ "wood": 30, "metal": 4, "textile": 2 ]), AssignedWorkers);
    ExpectTrue(barge["requirements met"],
        sprintf("Barge quote blockers: %O", barge["blockers"]));
    ExpectEq("shipyard", barge["yard type"]);
    ExpectEq(2400, barge["duration"]);

    Player->advanceSkill("carpentry", 5);
    Player->advanceSkill("nautical skills", 3);
    Player->advanceSkill("engineering", 2);
    Player->addResearchPoints(10);
    string multiHullResearch =
        "/lib/instances/research/vehicles/ships/multi-hull-vessel.c";
    ExpectTrue(Player->initiateResearch(multiHullResearch),
        "Multi-Hull Vessel research should follow River Vessels");

    mapping catamaran = Service->getHullConstructionQuote(Player,
        "river catamaran", Shipyard, "eledhel trading post",
        ([ "wood": 14, "metal": 2, "textile": 2 ]), AssignedWorkers);
    ExpectTrue(catamaran["requirements met"],
        sprintf("River catamaran quote blockers: %O",
            catamaran["blockers"]));
    ExpectEq("shipyard", catamaran["yard type"]);
    ExpectEq(1500, catamaran["duration"]);
}

/////////////////////////////////////////////////////////////////////////////
void LongshipQuoteRequiresReachableCoastalResearch()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 4);
    Player->advanceSkill("nautical skills", 3);
    Player->advanceSkill("sewing", 3);
    Player->advanceSkill("leatherworking", 2);
    Player->addResearchPoints(10);

    string riverVesselsResearch =
        "/lib/instances/research/vehicles/boats/river-vessels.c";
    string coastalSailingResearch =
        "/lib/instances/research/vehicles/ships/"
            "coastal-sailing-vessels.c";
    string longshipsResearch =
        "/lib/instances/research/vehicles/ships/longships.c";

    ExpectTrue(Player->initiateResearch(riverVesselsResearch));
    ExpectTrue(Player->initiateResearch(coastalSailingResearch));

    mapping lockedLongship = Service->getHullConstructionQuote(Player,
        "longship", Shipyard, "eledhel trading post",
        ([ "wood": 60, "metal": 8, "textile": 10, "leather": 2 ]),
        AssignedWorkers);
    ExpectFalse(lockedLongship["requirements met"]);
    ExpectTrue(member(lockedLongship["blockers"], longshipsResearch) > -1);
    ExpectTrue(Player->initiateResearch(longshipsResearch));

    mapping longship = Service->getHullConstructionQuote(Player, "longship",
        Shipyard, "eledhel trading post",
        ([ "wood": 60, "metal": 8, "textile": 10, "leather": 2 ]),
        AssignedWorkers);
    ExpectTrue(longship["requirements met"],
        sprintf("Longship quote blockers: %O", longship["blockers"]));
    ExpectEq("shipyard", longship["yard type"]);
    ExpectEq(4800, longship["duration"]);
    ExpectEq(40, longship["blueprint capacity"]);
}

/////////////////////////////////////////////////////////////////////////////
void CoastalAndLongshipHullRecipesUseExistingResearch()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 4);
    Player->advanceSkill("nautical skills", 3);
    Player->advanceSkill("sewing", 3);
    Player->advanceSkill("leatherworking", 2);
    Player->addResearchPoints(10);

    string riverVesselsResearch =
        "/lib/instances/research/vehicles/boats/river-vessels.c";
    string coastalSailingResearch =
        "/lib/instances/research/vehicles/ships/"
        "coastal-sailing-vessels.c";
    string longshipsResearch =
        "/lib/instances/research/vehicles/ships/longships.c";

    ExpectTrue(Player->initiateResearch(riverVesselsResearch));

    mapping lockedBalinger = Service->getHullConstructionQuote(Player,
        "balinger", Shipyard, "eledhel trading post",
        ([ "wood": 40, "metal": 6, "textile": 8 ]), AssignedWorkers);
    ExpectFalse(lockedBalinger["requirements met"]);
    ExpectTrue(member(lockedBalinger["blockers"],
        coastalSailingResearch) > -1);
    ExpectTrue(Player->canResearch(coastalSailingResearch));
    ExpectTrue(Player->initiateResearch(coastalSailingResearch));

    mapping lockedBirlinn = Service->getHullConstructionQuote(Player,
        "birlinn", Shipyard, "eledhel trading post",
        ([ "wood": 42, "metal": 6, "textile": 8 ]), AssignedWorkers);
    ExpectFalse(lockedBirlinn["requirements met"]);
    ExpectTrue(member(lockedBirlinn["blockers"], longshipsResearch) > -1);
    ExpectTrue(Player->canResearch(longshipsResearch));
    ExpectTrue(Player->initiateResearch(longshipsResearch));

    mapping recipes = ([
        "balinger": ([ "wood": 40, "metal": 6, "textile": 8 ]),
        "birlinn": ([ "wood": 42, "metal": 6, "textile": 8 ]),
        "cog": ([ "wood": 50, "metal": 8, "textile": 10 ]),
        "crayer": ([ "wood": 30, "metal": 4, "textile": 6 ]),
        "hoy": ([ "wood": 20, "metal": 3, "textile": 4 ]),
        "knarr": ([ "wood": 40, "metal": 6, "textile": 8 ]),
        "picard": ([ "wood": 15, "metal": 2, "textile": 2 ])
    ]);
    mapping durations = ([
        "balinger": 3600,
        "birlinn": 3600,
        "cog": 4200,
        "crayer": 2700,
        "hoy": 1800,
        "knarr": 3600,
        "picard": 1500
    ]);

    foreach (string vehicleType in m_indices(recipes))
    {
        mapping quote = Service->getHullConstructionQuote(Player,
            vehicleType, Shipyard, "eledhel trading post",
            recipes[vehicleType], AssignedWorkers);
        ExpectTrue(quote["requirements met"],
            sprintf("%s quote blockers: %O", vehicleType,
                quote["blockers"]));
        ExpectEq("shipyard", quote["yard type"]);
        ExpectEq(durations[vehicleType], quote["duration"]);
        ExpectEq(recipes[vehicleType], quote["materials"]);
        ExpectEq(([ "carpenter": 1 ]), quote["workers"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void LargeMaritimeHullQuotesExposeTheirRecipesAndLabor()
{
    mapping expected = ([
        "carrack": ([ "duration": 12000,
            "workers": ([ "carpenter": 3 ]) ]),
        "catamaran": ([ "duration": 4800,
            "workers": ([ "carpenter": 2 ]) ]),
        "dreadnought": ([ "duration": 36000,
            "workers": ([ "carpenter": 6 ]) ]),
        "galley": ([ "duration": 10800,
            "workers": ([ "carpenter": 3 ]) ]),
        "galleon": ([ "duration": 14400,
            "workers": ([ "carpenter": 4 ]) ]),
        "hulk": ([ "duration": 7200,
            "workers": ([ "carpenter": 2 ]) ]),
        "large frigate": ([ "duration": 16800,
            "workers": ([ "carpenter": 4 ]) ]),
        "man-of-war": ([ "duration": 21600,
            "workers": ([ "carpenter": 5 ]) ]),
        "small frigate": ([ "duration": 7200,
            "workers": ([ "carpenter": 2 ]) ]),
        "trireme": ([ "duration": 9600,
            "workers": ([ "carpenter": 3 ]) ])
    ]);

    foreach (string hull in m_indices(expected))
    {
        mapping blueprint =
            getService("vehicle")->queryVehicleBlueprint(hull);
        mapping quote = Service->getHullConstructionQuote(Player, hull,
            Shipyard, "eledhel trading post",
            blueprint["crafting materials"], AssignedWorkers);

        ExpectEq("shipyard", quote["yard type"]);
        ExpectEq(expected[hull]["duration"], quote["duration"]);
        ExpectEq(expected[hull]["workers"], quote["workers"]);
        ExpectEq(blueprint["crafting materials"], quote["materials"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void CaravelFabricationUsesReachableResearchAndEnforcesItsRecipe()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 8);
    Player->advanceSkill("nautical skills", 5);
    Player->advanceSkill("sewing", 4);
    Player->addResearchPoints(10);

    string riverVesselsResearch =
        "/lib/instances/research/vehicles/boats/river-vessels.c";
    string coastalSailingResearch =
        "/lib/instances/research/vehicles/ships/"
            "coastal-sailing-vessels.c";
    string lateenVesselsResearch =
        "/lib/instances/research/vehicles/ships/"
            "lateen-rigged-vessels.c";
    mapping materials = ([ "wood": 60, "metal": 10, "textile": 16 ]);

    ExpectTrue(Player->initiateResearch(riverVesselsResearch));
    ExpectTrue(Player->canResearch(coastalSailingResearch));
    ExpectTrue(Player->initiateResearch(coastalSailingResearch));
    ExpectTrue(Player->canResearch(lateenVesselsResearch));
    stockCaravelMaterials(Player);
    move_object(Shipyard, YardRoom);

    int blockedCommit = Service->beginHullConstructionProject(Player,
        "hull-caravel-missing-research", "caravel", "shipyard",
        "eledhel trading post", 6000, materials, AssignedWorkers);
    ExpectFalse(blockedCommit,
        "A caravel commit must require its lateen-vessel research");
    ExpectEq(60, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq("idle", Carpenter->activity());
    ExpectEq(0, sizeof(Player->getHullConstructionProjects(
        "eledhel trading post")));

    ExpectTrue(Player->initiateResearch(lateenVesselsResearch));
    mapping quote = Service->getHullConstructionQuote(Player, "caravel",
        Shipyard, "eledhel trading post", materials, AssignedWorkers);
    ExpectTrue(quote["requirements met"],
        sprintf("Caravel quote blockers: %O", quote["blockers"]));
    ExpectEq("shipyard", quote["yard type"]);
    ExpectEq(6000, quote["duration"]);
    ExpectEq(materials, quote["materials"]);
    ExpectEq(([ "carpenter": 1 ]), quote["workers"]);

    int missingMaterialCommit = Service->beginHullConstructionProject(
        Player, "hull-caravel-missing-material", "caravel", "shipyard",
        "eledhel trading post", 6000,
        ([ "wood": 59, "metal": 10, "textile": 16 ]), AssignedWorkers);
    ExpectFalse(missingMaterialCommit,
        "A caravel commit must include its complete material profile");

    int missingWorkerCommit = Service->beginHullConstructionProject(Player,
        "hull-caravel-missing-worker", "caravel", "shipyard",
        "eledhel trading post", 6000, materials, ([]));
    ExpectFalse(missingWorkerCommit,
        "A caravel commit must assign its required carpenter");

    mapping missingMaterials = Service->getHullConstructionQuote(Player,
        "caravel", Shipyard, "eledhel trading post",
        ([ "wood": 59, "metal": 10, "textile": 16 ]), AssignedWorkers);
    ExpectFalse(missingMaterials["requirements met"]);
    ExpectTrue(member(missingMaterials["blockers"], "wood") > -1);

    mapping missingWorker = Service->getHullConstructionQuote(Player,
        "caravel", Shipyard, "eledhel trading post", materials, ([]));
    ExpectFalse(missingWorker["requirements met"]);

    mapping wrongYard = Service->getHullConstructionQuote(Player, "caravel",
        Wainwright, "eledhel trading post", materials, AssignedWorkers);
    ExpectFalse(wrongYard["requirements met"]);

    int wrongDuration = Service->beginHullConstructionProject(Player,
        "hull-caravel-wrong-duration", "caravel", "shipyard",
        "eledhel trading post", 5999, materials, AssignedWorkers);
    ExpectFalse(wrongDuration,
        "A caravel commit must use the recipe's configured duration");
    ExpectEq(60, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);

    mapping result = Service->commissionHull(Player, "caravel", Shipyard,
        "eledhel trading post", "hull-caravel-enabled");
    ExpectTrue(result["success"],
        sprintf("Caravel commission failed: %O", result));
    ExpectEq(6000, result["project"]["duration"]);
    ExpectEq(0, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq("hull construction", Carpenter->activity());
}

/////////////////////////////////////////////////////////////////////////////
void WaterHullQuoteChecksRecipeMaterialsAndWorker()
{
    mapping quote = Service->getHullConstructionQuote(Player, "rowboat",
        Shipyard, "eledhel trading post",
        ([ "wood": 8, "metal": 1, "textile": 1 ]), AssignedWorkers);

    ExpectTrue(quote["requirements met"]);
    ExpectEq("shipyard", quote["yard type"]);
    ExpectEq(900, quote["duration"]);
    ExpectEq(4, quote["blueprint capacity"]);

    mapping missingInputs = Service->getHullConstructionQuote(Player,
        "rowboat", Shipyard, "eledhel trading post",
        ([ "wood": 7, "metal": 1 ]), AssignedWorkers);
    ExpectFalse(missingInputs["requirements met"]);
    ExpectTrue(member(missingInputs["blockers"], "wood") > -1);
    ExpectTrue(member(missingInputs["blockers"], "textile") > -1);

    mapping missingWorker = Service->getHullConstructionQuote(Player,
        "rowboat", Shipyard, "eledhel trading post",
        ([ "wood": 8, "metal": 1, "textile": 1 ]), ([]));
    ExpectFalse(missingWorker["requirements met"]);

    mapping canoe = Service->getHullConstructionQuote(Player, "canoe",
        Shipyard, "eledhel trading post",
        ([ "wood": 6, "textile": 1 ]), AssignedWorkers);
    ExpectTrue(canoe["requirements met"]);
    ExpectEq(600, canoe["duration"]);
    ExpectEq(3, canoe["blueprint capacity"]);

    mapping skiff = Service->getHullConstructionQuote(Player, "skiff",
        Shipyard, "eledhel trading post",
        ([ "wood": 10, "metal": 1, "textile": 2 ]), AssignedWorkers);
    ExpectTrue(skiff["requirements met"]);
    ExpectEq(720, skiff["duration"]);
    ExpectEq(4, skiff["blueprint capacity"]);
}

/////////////////////////////////////////////////////////////////////////////
void HullSelectorListsCatalogBlueprintsWithRecipes()
{
    object selector = clone_object(
        "/lib/modules/domains/trading/selectors/"
        "hullConstructionSelector.c");
    selector->setLocation("eledhel trading post");
    selector->setYard(Wainwright);
    move_object(selector, Player);
    selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Review Handcart Commission", message);
    ExpectSubStringMatch("Review Pushcart Commission", message);
    ExpectSubStringMatch("Review Wagon Commission", message);
    ExpectSubStringMatch("Review Rowboat Commission", message);
    ExpectSubStringMatch("Review Canoe Commission", message);
    ExpectSubStringMatch("Review Skiff Commission", message);
    ExpectSubStringMatch("Review Ferry Commission", message);
    ExpectSubStringMatch("Review Barge Commission", message);
    ExpectSubStringMatch("Review River Catamaran Commission", message);
    ExpectSubStringMatch("Review Balinger Commission", message);
    ExpectSubStringMatch("Review Birlinn Commission", message);
    ExpectSubStringMatch("Review Cog Commission", message);
    ExpectSubStringMatch("Review Crayer Commission", message);
    ExpectSubStringMatch("Review Hoy Commission", message);
    ExpectSubStringMatch("Review Knarr Commission", message);
    ExpectSubStringMatch("Review Picard Commission", message);
    ExpectSubStringMatch("Review War Wagon Commission", message);
    ExpectSubStringMatch("Review Siege Wagon Commission", message);
    ExpectSubStringMatch("Review Covered Wagon Commission", message);
    ExpectSubStringMatch("Review Stagecoach Commission", message);
    destruct(selector);
}

/////////////////////////////////////////////////////////////////////////////
void WorkshopSiegeEquipmentModifierProducesAMobileSiegeWagon()
{
    Player->addSkillPoints(100);
    Player->advanceSkill("carpentry", 8);
    Player->advanceSkill("metal crafting", 6);
    Player->advanceSkill("engineering", 8);
    Player->advanceSkill("sewing", 2);
    Player->addResearchPoints(10);
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/wagons/covered-wagons.c"),
        sprintf("Covered wagon research is available (carpentry %d, sewing "
            "%d, basic wagon %d)", Player->getSkill("carpentry"),
            Player->getSkill("sewing"),
            Player->isResearched(
                "/lib/instances/research/vehicles/wagons/"
                "basic-wagon-construction.c")));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/wagons/war-wagons.c"),
        sprintf("War wagon research is available (carpentry %d, metal "
            "crafting %d, engineering %d, covered %d)",
            Player->getSkill("carpentry"),
            Player->getSkill("metal crafting"),
            Player->getSkill("engineering"),
            Player->isResearched(
                "/lib/instances/research/vehicles/wagons/covered-wagons.c")));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/wagons/siege-wagons.c"),
        sprintf("Siege wagon research is available (carpentry %d, metal "
            "crafting %d, engineering %d, war %d)",
            Player->getSkill("carpentry"),
            Player->getSkill("metal crafting"),
            Player->getSkill("engineering"),
            Player->isResearched(
                "/lib/instances/research/vehicles/wagons/war-wagons.c")));

    ExpectTrue(Player->addPlayerHolding("argalach castle"),
        "The owner can access the workshop holding");
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/wood/oak.c", 30,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/metal/iron.c", 10,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/leather/cow-leather.c", 4,
        "eledhel trading post");

    mapping quote = Service->getHullConstructionQuoteForYard(Player,
        "siege wagon", Wainwright, "eledhel trading post");
    ExpectTrue(quote["requirements met"],
        sprintf("The base quote is blocked by: %O", quote["blockers"]));
    ExpectEq(1800, quote["duration"]);

    mapping holdings = Player->getDomainHoldingsForService();
    holdings["argalach castle"]["upgrades"]
        ["workshop northwest castle building"] = ([
            "construction completion": time() - 1,
            "selected sections": ([
                "workshop floorplan": ([ "selection": "workshop" ])
            ])
        ]);
    quote = Service->getHullConstructionQuoteForYard(Player,
        "siege wagon", Wainwright, "eledhel trading post");
    ExpectTrue(quote["requirements met"],
        sprintf("The workshop quote is blocked by: %O", quote["blockers"]));
    ExpectEq(1620, quote["duration"],
        "The completed workshop modifies the real siege-wagon recipe");
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")),
        "A quote does not create the mobile asset");

    Player->addCommands();
    object vehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    vehicleSelector->setLocation("eledhel trading post");
    move_object(vehicleSelector, Player);
    vehicleSelector->initiateSelector(Player);

    string fabricationOption = findOptionByText("Commission a Hull");
    ExpectTrue(fabricationOption != "0");
    command(fabricationOption, Player);
    string reviewOption = findOptionByText(
        "Review Siege Wagon Commission");
    ExpectTrue(reviewOption != "0",
        "Siege wagon should be offered through the hull selector");
    command(reviewOption, Player);
    string confirmOption = findOptionByText("Confirm Hull Commission");
    ExpectTrue(confirmOption != "0");
    command(confirmOption, Player);

    mapping projects =
        Player->getHullConstructionProjects("eledhel trading post");
    ExpectEq(1, sizeof(projects));
    string requestId = m_indices(projects)[0];
    mapping project = projects[requestId];
    ExpectEq("siege wagon", project["blueprint"]);
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")),
        "The mobile asset is unavailable until construction completes");
    ExpectEq(1620, project["duration"]);
    ExpectEq("hull construction", Carpenter->activity());
    mapping inventory =
        Player->getWarehouse("eledhel trading post")["inventory"];
    ExpectFalse(member(inventory,
        "/lib/instances/items/materials/wood/oak.c"));
    ExpectFalse(member(inventory,
        "/lib/instances/items/materials/metal/iron.c"));
    ExpectFalse(member(inventory,
        "/lib/instances/items/materials/leather/cow-leather.c"));

    int started = project["construction started"];
    project["construction completion"] = time() - 1;
    Player->updateHullConstructionProject(requestId, project);
    ExpectTrue(Service->completeHullConstruction(Player,
        requestId, started));
    ExpectFalse(Service->completeHullConstruction(Player,
        requestId, started));

    object *fleet = Player->getVehiclesAtLocation("eledhel trading post");
    ExpectEq(1, sizeof(fleet));
    ExpectEq("siege wagon", fleet[0]->query("vehicle type"));
    mapping vehicleBlueprint = fleet[0]->getBlueprint();
    ExpectEq("wagon", vehicleBlueprint["type"]);
    ExpectEq("overland", vehicleBlueprint["route type"]);
    ExpectEq(12, vehicleBlueprint["capacity"]);
    ExpectFalse(member(vehicleBlueprint, "emplacement type"));
    ExpectEq("complete",
        Player->getHullConstructionProject(requestId)["status"]);
    ExpectEq("idle", Carpenter->activity());

    mapping savedTrader = Player->snapshotTraderForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored->restoreTraderForTest(savedTrader);
    object *restoredFleet =
        restored->getVehiclesAtLocation("eledhel trading post");
    ExpectEq(1, sizeof(restoredFleet));
    ExpectEq("siege wagon", restoredFleet[0]->query("vehicle type"));
    ExpectEq("eledhel trading post", restoredFleet[0]->getLocation());
    ExpectEq("overland",
        restoredFleet[0]->getBlueprint()["route type"]);
    ExpectEq("complete",
        restored->getHullConstructionProject(requestId)["status"]);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void ZeroConditionWorkshopDoesNotProvideActionBonus()
{
    Player->addPlayerHolding("argalach castle");
    mapping holdings = Player->getDomainHoldingsForService();
    holdings["argalach castle"]["upgrades"]
        ["workshop northwest castle building"] = ([
            "construction completion": time() - 1,
            "condition": 0,
            "selected sections": ([
                "workshop floorplan": ([ "selection": "workshop" ])
            ])
        ]);

    ExpectEq(0, getService("domain")->
        getDomainFacilityActionDurationBonusForPlayer(Player,
            "craft siege equipment"));

    holdings["argalach castle"]["upgrades"]
        ["workshop northwest castle building"]["condition"] = 100;
    ExpectEq(10, getService("domain")->
        getDomainFacilityActionDurationBonusForPlayer(Player,
            "craft siege equipment"));
}

/////////////////////////////////////////////////////////////////////////////
void HullQuoteReportsMissingResearchAndSkill()
{
    object novice = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    mapping quote = Service->getHullConstructionQuote(novice, "handcart",
        Wainwright, "eledhel trading post",
        ([ "wood": 3, "metal": 1 ]), ([]));

    ExpectFalse(quote["requirements met"]);
    ExpectTrue(member(quote["blockers"],
        "/lib/instances/research/vehicles/wagons/"
            "basic-wagon-construction.c") > -1);
    ExpectTrue(member(quote["blockers"], "carpentry") > -1);

    destruct(novice);
}

/////////////////////////////////////////////////////////////////////////////
void QuoteDoesNotDebitOrCreateFleetAsset()
{
    int initialCash = Player->getCash();
    int initialVehicles =
        sizeof(Player->getVehiclesAtLocation("eledhel trading post"));

    Service->getHullConstructionQuote(Player, "handcart", Wainwright,
        "eledhel trading post", ([ "wood": 3, "metal": 1 ]),
        AssignedWorkers);

    ExpectEq(initialCash, Player->getCash());
    ExpectEq(initialVehicles,
        sizeof(Player->getVehiclesAtLocation("eledhel trading post")));
    ExpectEq("idle", Carpenter->activity());
}

/////////////////////////////////////////////////////////////////////////////
void EligibleYardAddsHullFabricationToVehicleMenu()
{
    mapping menu = getService("vehicleManagement")->getVehicleMenu(Player,
        "eledhel trading post");
    int found = 0;

    foreach (string key in m_indices(menu))
    {
        found ||= menu[key]["type"] == "hull fabrication" &&
            menu[key]["yard"] == Wainwright;
    }

    ExpectTrue(found);
}

/////////////////////////////////////////////////////////////////////////////
void HullSelectorDisplaysLockedBlueprints()
{
    object novice = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    novice->addPlayerHolding("eledhel trading post");
    novice->addSkillPoints(10);
    novice->advanceSkill("carpentry", 2);
    novice->colorConfiguration("web");
    novice->addCommands();
    stockHandcartMaterials(novice);
    novice->addHenchman("eledhel trading post", ([
        "name": "Novice Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object selector = clone_object(
        "/lib/modules/domains/trading/selectors/"
        "hullConstructionSelector.c");
    selector->setLocation("eledhel trading post");
    selector->setYard(Wainwright);
    move_object(selector, novice);
    selector->initiateSelector(novice);

    string message = novice->caughtMessage();
    ExpectSubStringMatch(
        "\x01selector.choice disabled\x02Review Handcart Commission",
        message);
    ExpectSubStringMatch(
        "\x01selector.choice disabled\x02Review Siege Wagon Commission",
        message);
    ExpectSubStringMatch(
        "\x01selector.choice disabled\x02Review Covered Wagon Commission",
        message);
    ExpectSubStringMatch(
        "\x01selector.choice disabled\x02Review Stagecoach Commission",
        message);
    ExpectFalse(sizeof(regexp(({ message }),
        "Review (Ballista|Catapult|Trebuchet) Commission")) > 0);
    command("1", novice);
    ExpectFalse(sizeof(regexp(({ novice->caughtMessage() }),
        "Confirm Hull Commission")) > 0);
    destruct(selector);
    destruct(novice);
}

/////////////////////////////////////////////////////////////////////////////
void FleetMenuCanCommissionHullThroughEligibleYard()
{
    stockHandcartMaterials(Player);
    Player->addCommands();
    object vehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    vehicleSelector->setLocation("eledhel trading post");
    move_object(vehicleSelector, Player);
    vehicleSelector->initiateSelector(Player);

    string fabricationOption = findOptionByText("Commission a Hull");
    ExpectTrue(fabricationOption != "0",
        "The eligible yard should expose hull fabrication in fleet management");
    command(fabricationOption, Player);

    string reviewOption = findOptionByText("Review Handcart Commission");
    ExpectTrue(reviewOption != "0",
        "The hull selector should offer the eligible handcart recipe");
    command(reviewOption, Player);

    string confirmOption = findOptionByText("Confirm Hull Commission");
    ExpectTrue(confirmOption != "0",
        "The hull selector should require explicit commission confirmation");
    command(confirmOption, Player);

    mapping projects =
        Player->getHullConstructionProjects("eledhel trading post");
    ExpectEq(1, sizeof(projects));
    string requestId = m_indices(projects)[0];
    mapping project = projects[requestId];
    mapping warehouse = Player->getWarehouse("eledhel trading post");
    ExpectEq("in progress", project["status"]);
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")));
    ExpectEq(0, warehouse["inventory"][
        "/lib/instances/items/materials/wood/oak.c"]);
    ExpectTrue(member(project["assigned workers"]["carpenter"],
        Carpenter->rosterId()) >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void FleetMenuCanCommissionWaterHullThroughEligibleShipyard()
{
    destruct(Wainwright);
    Wainwright = 0;
    move_object(Shipyard, YardRoom);
    stockRowboatMaterials(Player);
    Player->addCommands();
    object vehicleSelector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleSelector.c");
    vehicleSelector->setLocation("eledhel trading post");
    move_object(vehicleSelector, Player);
    vehicleSelector->initiateSelector(Player);

    string fabricationOption = findOptionByText("Commission a Hull");
    ExpectTrue(fabricationOption != "0",
        "The shipyard should expose hull fabrication in fleet management");
    command(fabricationOption, Player);

    string reviewOption = findOptionByText("Review Rowboat Commission");
    ExpectTrue(reviewOption != "0",
        "The hull selector should offer the eligible rowboat recipe");
    command(reviewOption, Player);

    string confirmOption = findOptionByText("Confirm Hull Commission");
    ExpectTrue(confirmOption != "0",
        "The rowboat commission should require explicit confirmation");
    command(confirmOption, Player);

    mapping projects =
        Player->getHullConstructionProjects("eledhel trading post");
    ExpectEq(1, sizeof(projects));
    mapping project = projects[m_indices(projects)[0]];
    ExpectEq("rowboat", project["blueprint"]);
    ExpectEq("in progress", project["status"]);
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")));
    ExpectTrue(member(project["assigned workers"]["carpenter"],
        Carpenter->rosterId()) >= 0);
    ExpectEq("hull construction", Carpenter->activity());
}

/////////////////////////////////////////////////////////////////////////////
void LandHullCommissionConsumesStockAndDeliversOnlyAtCompletion()
{
    stockHandcartMaterials(Player);
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/wood/oak.c", 2,
        "eledhel trading post");
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/metal/iron.c", 1,
        "eledhel trading post");
    int initialVehicles =
        sizeof(Player->getVehiclesAtLocation("eledhel trading post"));

    mapping result = Service->commissionHull(Player, "handcart", Wainwright,
        "eledhel trading post", "hull-handcart-success");

    ExpectTrue(result["success"], sprintf("Commission failed: %O", result));
    mapping project = result["project"];
    ExpectEq("in progress", project["status"]);
    ExpectEq(3, project["materials consumed"][
        "/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq(1, project["materials consumed"][
        "/lib/instances/items/materials/metal/iron.c"]);
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")) - initialVehicles);
    ExpectEq("hull construction", Carpenter->activity());

    mapping after = Player->getWarehouse("eledhel trading post");
    ExpectEq(2, after["inventory"][
        "/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq(1, after["inventory"][
        "/lib/instances/items/materials/metal/iron.c"]);

    ExpectTrue(Player->makeHullConstructionProjectDueForTest(
        "hull-handcart-success"));
    ExpectTrue(Service->completeHullConstruction(Player,
        "hull-handcart-success", project["construction started"]));
    ExpectEq(initialVehicles + 1,
        sizeof(Player->getVehiclesAtLocation("eledhel trading post")));
    ExpectEq("idle", Carpenter->activity());

    mapping retry = Service->commissionHull(Player, "handcart", Wainwright,
        "eledhel trading post", "hull-handcart-success");
    ExpectTrue(retry["success"]);
    ExpectEq(initialVehicles + 1,
        sizeof(Player->getVehiclesAtLocation("eledhel trading post")));
    ExpectEq("complete",
        Player->getHullConstructionProject(
            "hull-handcart-success")["status"]);
    ExpectFalse(Service->completeHullConstruction(Player,
        "hull-handcart-success", project["construction started"]));
}

/////////////////////////////////////////////////////////////////////////////
void WaterHullCommissionUsesShipyardMaterialsAndCompletion()
{
    move_object(Shipyard, YardRoom);
    stockRowboatMaterials(Player);
    int initialVehicles =
        sizeof(Player->getVehiclesAtLocation("eledhel trading post"));

    mapping result = Service->commissionHull(Player, "rowboat", Shipyard,
        "eledhel trading post", "hull-rowboat-success");
    ExpectTrue(result["success"], sprintf("Commission failed: %O", result));
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")) - initialVehicles);

    mapping project = result["project"];
    ExpectTrue(Player->makeHullConstructionProjectDueForTest(
        "hull-rowboat-success"));
    ExpectTrue(Service->completeHullConstruction(Player,
        "hull-rowboat-success", project["construction started"]));
    ExpectEq(initialVehicles + 1,
        sizeof(Player->getVehiclesAtLocation("eledhel trading post")));
    object rowboat = Player->getVehiclesAtLocation(
        "eledhel trading post")[<1];
    ExpectEq("rowboat", rowboat->query("vehicle type"));
}

/////////////////////////////////////////////////////////////////////////////
void HullCommissionRejectsWrongYardWithoutChangingResources()
{
    stockHandcartMaterials(Player);
    mapping before = Player->getWarehouse("eledhel trading post");
    mapping result = Service->commissionHull(Player, "rowboat", Wainwright,
        "eledhel trading post", "hull-wrong-yard");

    ExpectFalse(result["success"]);
    ExpectEq(before["inventory"],
        Player->getWarehouse("eledhel trading post")["inventory"]);
    ExpectEq("idle", Carpenter->activity());
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void HullCommissionRejectsMissingResearch()
{
    object novice = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    novice->addPlayerHolding("eledhel trading post");
    novice->addSkillPoints(10);
    novice->advanceSkill("carpentry", 2);
    object noviceWorker = novice->addHenchman("eledhel trading post", ([
        "name": "Novice Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    stockHandcartMaterials(novice);
    move_object(novice, YardRoom);

    mapping result = Service->commissionHull(novice, "handcart", Wainwright,
        "eledhel trading post", "hull-missing-research");

    ExpectFalse(result["success"]);
    ExpectTrue(member(result["quote"]["blockers"],
        "/lib/instances/research/vehicles/wagons/"
            "basic-wagon-construction.c") > -1);
    ExpectEq("idle", noviceWorker->activity());
    ExpectEq(3, novice->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq(0, sizeof(novice->getVehiclesAtLocation(
        "eledhel trading post")));
    destruct(novice);
}

/////////////////////////////////////////////////////////////////////////////
void HullProjectCommitRechecksMissingResearch()
{
    object novice = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    novice->addPlayerHolding("eledhel trading post");
    novice->addSkillPoints(10);
    novice->advanceSkill("carpentry", 2);
    stockHandcartMaterials(novice);
    object worker = novice->addHenchman("eledhel trading post", ([
        "name": "Novice Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    mapping workers = ([ "carpenter": ([
        worker->rosterId(): ([ "object": worker ])
    ]) ]);

    int committed = Service->beginHullConstructionProject(novice,
        "hull-direct-no-research", "handcart", "wainwright",
        "eledhel trading post", 300, ([ "wood": 3, "metal": 1 ]),
        workers);

    ExpectFalse(committed);
    ExpectEq("idle", worker->activity());
    ExpectEq(3, novice->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq(0, sizeof(novice->getHullConstructionProjects(
        "eledhel trading post")));
    destruct(novice);
}

/////////////////////////////////////////////////////////////////////////////
void HullCommissionRejectsMissingMaterialsAndWorkers()
{
    Player->initializeTrader();
    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/metal/iron.c", 1,
        "eledhel trading post");
    mapping missingMaterials = Service->commissionHull(Player, "handcart",
        Wainwright, "eledhel trading post", "hull-missing-materials");
    ExpectFalse(missingMaterials["success"]);
    ExpectEq(1, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/metal/iron.c"]);
    ExpectEq("idle", Carpenter->activity());

    stockHandcartMaterials(Player);
    Carpenter->assignDuty("vehicle crew", "occupied worker");
    mapping missingWorker = Service->commissionHull(Player, "handcart",
        Wainwright, "eledhel trading post", "hull-missing-worker");
    ExpectFalse(missingWorker["success"]);
    ExpectEq(3, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq("vehicle crew", Carpenter->activity());
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void HullCommissionRevalidatesQuotedMaterialsAndWorkers()
{
    stockHandcartMaterials(Player);
    mapping quote = Service->getHullConstructionQuoteForYard(Player,
        "handcart", Wainwright, "eledhel trading post");
    ExpectTrue(quote["requirements met"]);

    getService("warehouse")->removeFromWarehouse(Player,
        "/lib/instances/items/materials/wood/oak.c", 1,
        "eledhel trading post");
    mapping changedStock = Service->commissionHull(Player, "handcart",
        Wainwright, "eledhel trading post", "hull-stale-material-quote");
    ExpectFalse(changedStock["success"]);
    ExpectEq(2, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq("idle", Carpenter->activity());

    getService("warehouse")->storeInWarehouse(Player,
        "/lib/instances/items/materials/wood/oak.c", 1,
        "eledhel trading post");
    quote = Service->getHullConstructionQuoteForYard(Player, "handcart",
        Wainwright, "eledhel trading post");
    ExpectTrue(quote["requirements met"]);
    Carpenter->assignDuty("vehicle crew", "occupied after quote");
    mapping changedWorker = Service->commissionHull(Player, "handcart",
        Wainwright, "eledhel trading post", "hull-stale-worker-quote");
    ExpectFalse(changedWorker["success"]);
    ExpectEq(3, Player->getWarehouse("eledhel trading post")
        ["inventory"]["/lib/instances/items/materials/wood/oak.c"]);
    ExpectEq("vehicle crew", Carpenter->activity());
    ExpectEq(0, sizeof(Player->getVehiclesAtLocation(
        "eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void InProgressHullProjectRecoversFromSavedTraderState()
{
    stockHandcartMaterials(Player);
    mapping result = Service->commissionHull(Player, "handcart", Wainwright,
        "eledhel trading post", "hull-recovery");
    ExpectTrue(result["success"], sprintf("Commission failed: %O", result));
    mapping project = result["project"];
    mapping savedTrader = Player->snapshotTraderForTest();
    mapping savedDomains = Player->snapshotDomainsForTest();
    object recovered = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    recovered->addPlayerHolding("eledhel trading post");
    recovered->restoreDomainsForTest(savedDomains);
    recovered->restoreTraderForTest(savedTrader);

    ExpectEq("in progress",
        recovered->getHullConstructionProject("hull-recovery")["status"]);
    ExpectEq("hull construction",
        recovered->getHenchmanById(Carpenter->rosterId())->activity());
    ExpectEq(0, sizeof(recovered->getVehiclesAtLocation(
        "eledhel trading post")));

    recovered->makeHullConstructionProjectDueForTest("hull-recovery");
    ExpectTrue(Service->completeHullConstruction(recovered,
        "hull-recovery", project["construction started"]));
    ExpectEq(1, sizeof(recovered->getVehiclesAtLocation(
        "eledhel trading post")));
    ExpectEq("complete",
        recovered->getHullConstructionProject("hull-recovery")["status"]);
    destruct(recovered);
}
