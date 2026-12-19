//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object DomainService;
mapping Roster;
mapping HomeProvider;
mapping Station;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    DomainService = getService("domain");
    Roster = DomainService->createDomainUnitRoster();
    HomeProvider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    Station = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "east tower",
        "blueprint": "Tall Square Stone Keep"
    ]);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
}

/////////////////////////////////////////////////////////////////////////////
void OnlyCompleteCatalogDefinitionsAreEnabled()
{
    mapping knight = DomainService->getTroopBlueprint("knight");
    mapping menAtArms =
        DomainService->getTroopBlueprint("man-at-arms");
    mapping spearman = DomainService->getTroopBlueprint("spearman");
    mapping swordsman = DomainService->getTroopBlueprint("swordsman");
    mapping lightInfantry =
        DomainService->getTroopBlueprint("light infantry");
    mapping archer = DomainService->getTroopBlueprint("archer");
    mapping axeman = DomainService->getTroopBlueprint("axeman");
    mapping crossbowman = DomainService->getTroopBlueprint("crossbowman");
    mapping cavalry = DomainService->getTroopBlueprint("cavalry");
    mapping emplacement =
        DomainService->getFixedEmplacementBlueprint("Oxybeles Platform");
    mapping trebuchetPlatform =
        DomainService->getFixedEmplacementBlueprint("Trebuchet Platform");
    mapping platformMenu = DomainService->getBuildSectionMenu(0,
        "argalach castle", ([
            "selected section": "trebuchet platform",
            "trebuchet platform": ([
                "stone": 350,
                "wood": 100,
                "metal": 25,
                "textile": 0
            ]),
            "selected materials": ([])
        ]));
    mapping platformConstruction = ([
        "chosen section": "Trebuchet Platform",
        "selected section": "trebuchet platform",
        "trebuchet platform": ([
            "stone": 350,
            "wood": 100,
            "metal": 25,
            "textile": 0
        ]),
        "selected materials": ([
            "stone": "granite",
            "wood": "oak",
            "metal": "iron",
            "textile": "silk"
        ])
    ]);
    int platformIsSelectable = 0;
    foreach (string key, mapping option in platformMenu)
    {
        if (option["type"] == "Trebuchet Platform" &&
            !option["is disabled"])
        {
            platformIsSelectable = 1;
        }
    }
    mapping report =
        DomainService->getTroopProviderGrantReport(
            "Tall Square Stone Keep");

    ExpectTrue(mappingp(knight));
    ExpectEq("ground", knight["unit type"]);
    ExpectEq(10, knight["maximum strength"]);
    ExpectTrue(mappingp(menAtArms));
    ExpectEq(15, menAtArms["maximum strength"]);
    ExpectTrue(mappingp(spearman));
    ExpectEq(40, spearman["maximum strength"]);
    ExpectTrue(mappingp(swordsman));
    ExpectEq("ground", swordsman["unit type"]);
    ExpectEq(25, swordsman["maximum strength"]);
    ExpectTrue(mappingp(lightInfantry));
    ExpectEq("ground", lightInfantry["unit type"]);
    ExpectEq(25, lightInfantry["maximum strength"]);
    ExpectTrue(mappingp(archer));
    ExpectEq(3, archer["range"]);
    ExpectTrue(mappingp(axeman));
    ExpectEq(1, axeman["range"]);
    ExpectTrue(mappingp(crossbowman));
    ExpectEq(4, crossbowman["range"]);
    ExpectTrue(mappingp(cavalry));
    ExpectEq(5, cavalry["move"]);
    mapping battlementReport =
        DomainService->getTroopProviderGrantReport("Simple Stone Battlement");
    ExpectTrue(battlementReport["complete"]);
    ExpectEq(20, battlementReport["grants"]["archer"]);
    ExpectTrue(mappingp(report["grants"]));
    ExpectEq(15, report["grants"]["man-at-arms"]);
    ExpectEq(5, report["grants"]["knight"]);
    ExpectEq(40, report["grants"]["spearman"]);
    ExpectEq(40, report["grants"]["light infantry"]);
    ExpectTrue(report["complete"]);
    ExpectTrue(mappingp(DomainService->getTroopProviderGrants(
        "Tall Square Stone Keep")));
    ExpectTrue(mappingp(emplacement));
    ExpectEq("fixed", emplacement["type"]);
    ExpectEq(2, emplacement["ground attack"]);
    ExpectTrue(mappingp(trebuchetPlatform));
    ExpectEq("fixed", trebuchetPlatform["type"]);
    ExpectEq("trebuchet platform", trebuchetPlatform["class"]);
    ExpectTrue(platformIsSelectable,
        "The fixed platform is selectable in a tower construction menu");
    ExpectTrue(DomainService->beginConstructionIsEnabled(
        platformConstruction),
        "A fixed platform enables its normal construction action");
    ExpectEq(0, sizeof(DomainService->getTroopProviderGrants(
        "Trebuchet Platform")),
        "A fixed platform is a construction asset, not a free mobile unit");
    ExpectEq(0, sizeof(DomainService->getTroopProviderGrants(
        "Oxybeles Platform")));
    ExpectFalse(DomainService->getTroopBlueprint("archers"));
    ExpectTrue(mappingp(DomainService->getTroopBlueprint("spearman")));
    ExpectTrue(mappingp(DomainService->getTroopBlueprint("oxybeles")));

    string *catalogTypes = ({
        "aegis guard", "aeromancer", "aquamancer", "cryomancer",
        "geomancer", "heavy cavalry", "light cavalry", "mage",
        "men-at-arms", "necromancer", "oneiromancer", "phaedra",
        "pyromancer", "scion of dhuras", "auxiliary", "bombadier",
        "ballistae", "cannon", "catapult", "cheiroballistra",
        "couillard", "katapeltikon", "mangonel", "onager",
        "oxybeles", "petrartia arcatinus", "polybolos", "scorpion",
        "trebuchet", "henchman"
    });
    foreach (string troopType in catalogTypes)
    {
        ExpectTrue(mappingp(DomainService->getTroopBlueprint(troopType)));
    }
}

/////////////////////////////////////////////////////////////////////////////
void ProviderGrantIsIdempotentForAConstructionIdentity()
{
    mapping provider = HomeProvider + ([]);
    provider["blueprint"] = "Stone Observatory";
    string constructionId =
        "argalach castle:keep:123:central stone tower";

    ExpectTrue(DomainService->grantDomainUnitProvider(Roster,
        constructionId, provider));
    int revision = Roster["revision"];
    ExpectTrue(DomainService->grantDomainUnitProvider(Roster,
        constructionId, provider));

    int knightStrength = 0;
    int infantryStrength = 0;
    foreach (string unitId, mapping unit in Roster["units"])
    {
        if (unit["troop type"] == "knight")
        {
            knightStrength += unit["strength"];
        }
        else if (unit["troop type"] == "light infantry")
        {
            infantryStrength += unit["strength"];
        }
    }

    ExpectEq(3, knightStrength);
    ExpectEq(0, infantryStrength);
    ExpectEq(1, sizeof(Roster["units"]));
    ExpectEq(revision, Roster["revision"]);
    ExpectEq(1, sizeof(Roster["provider grants"]));
}

/////////////////////////////////////////////////////////////////////////////
void CompletedProviderClearsAStaleIssueAndGrantsUnits()
{
    string constructionId = "argalach castle:keep:123:main stone keep";
    Roster["provider grant issues"][constructionId] = ([
        "provider": HomeProvider + ([]),
        "unresolved types": ({ "man-at-arms", "spearman" })
    ]);

    ExpectTrue(DomainService->grantDomainUnitProvider(Roster,
        constructionId, HomeProvider));
    ExpectFalse(member(Roster["provider grant issues"], constructionId));
    ExpectTrue(member(Roster["provider grants"], constructionId));

    int totalStrength = 0;
    foreach (string unitId, mapping unit in Roster["units"])
    {
        totalStrength += unit["strength"];
    }
    ExpectEq(100, totalStrength);
}

/////////////////////////////////////////////////////////////////////////////
void ProviderGrantRejectsAnInvalidProvider()
{
    mapping invalidProvider = HomeProvider + ([]);
    invalidProvider["blueprint"] = "Uncatalogued Platform";

    ExpectFalse(DomainService->grantDomainUnitProvider(Roster,
        "invalid-construction", invalidProvider));
    ExpectEq(0, Roster["revision"]);
    ExpectEq(([]), Roster["units"]);
    ExpectEq(([]), Roster["provider grants"]);
}

/////////////////////////////////////////////////////////////////////////////
void AddsUnitsWithTypedHomeProviderAndBoundedGrantStrength()
{
    ExpectTrue(DomainService->addDomainUnit(Roster, "keep-knights",
        "knight", HomeProvider, 3));
    ExpectFalse(DomainService->addDomainUnit(Roster, "extra-knights",
        "knight", HomeProvider, 3));
    ExpectTrue(DomainService->addDomainUnit(Roster, "remaining-knights",
        "knight", HomeProvider, 2));
    ExpectFalse(DomainService->addDomainUnit(Roster, "duplicate",
        "knight", HomeProvider, 1));

    mapping unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("knight", unit["troop type"]);
    ExpectEq(3, unit["strength"]);
    ExpectEq("domain section", unit["home provider"]["type"]);
    ExpectEq("argalach castle", unit["home provider"]["holding"]);
    ExpectEq("keep", unit["home provider"]["section"]);
    ExpectEq(HomeProvider, unit["station"]);
    ExpectEq("stationed", unit["status"]);
    ExpectEq(2, Roster["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void AddDomainUnitRespectsCurrentStationCapacity()
{
    mapping originatingProvider = HomeProvider + ([
        "section": "west tower"
    ]);

    ExpectTrue(DomainService->addDomainUnit(Roster, "posted-knights",
        "knight", originatingProvider, 3));
    ExpectTrue(DomainService->stationDomainUnit(Roster, "posted-knights",
        HomeProvider));
    ExpectFalse(DomainService->addDomainUnit(Roster, "keep-knights",
        "knight", HomeProvider, 3));
    ExpectEq(2, Roster["revision"]);
    ExpectFalse(member(Roster["units"], "keep-knights"));
}

/////////////////////////////////////////////////////////////////////////////
void EmptyUnknownAndNonGrantingProvidersAreRejected()
{
    mapping invalidProvider = HomeProvider + ([]);
    invalidProvider["blueprint"] = "Simple Square Stone Keep";

    ExpectFalse(DomainService->addDomainUnit(Roster, "empty-definition",
        "archers", HomeProvider, 1));
    ExpectFalse(DomainService->addDomainUnit(Roster, "unknown-definition",
        "archer", HomeProvider, 1));
    ExpectFalse(DomainService->addDomainUnit(Roster, "wrong-provider",
        "knight", invalidProvider, 1));
    ExpectFalse(DomainService->addDomainUnit(Roster, "bad-provenance",
        "knight", (["type": "unknown", "holding": "argalach castle",
            "section": "keep", "blueprint": "Tall Square Stone Keep"]), 1));
    ExpectEq(0, Roster["revision"]);
    ExpectEq(([]), Roster["units"]);
}

/////////////////////////////////////////////////////////////////////////////
void StationMusterAndRecallAreExclusiveAndPreserveProvenance()
{
    ExpectTrue(DomainService->addDomainUnit(Roster, "keep-knights",
        "knight", HomeProvider, 5));
    ExpectTrue(DomainService->stationDomainUnit(Roster, "keep-knights",
        Station));

    mapping unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq(Station, unit["station"]);
    ExpectEq(HomeProvider, unit["home provider"]);

    ExpectTrue(DomainService->musterDomainUnit(Roster, "keep-knights",
        "expedition-1"));
    ExpectFalse(DomainService->musterDomainUnit(Roster, "keep-knights",
        "expedition-2"));
    ExpectFalse(DomainService->stationDomainUnit(Roster, "keep-knights",
        HomeProvider));

    unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("mustered", unit["status"]);
    ExpectEq("expedition-1", unit["deployment"]);
    ExpectFalse(unit["station"]);
    ExpectEq(Station, unit["return station"]);
    ExpectEq(HomeProvider, unit["home provider"]);

    ExpectFalse(DomainService->recallDomainUnit(Roster, "keep-knights",
        "expedition-2"));
    ExpectTrue(DomainService->recallDomainUnit(Roster, "keep-knights",
        "expedition-1"));
    ExpectFalse(DomainService->recallDomainUnit(Roster, "keep-knights",
        "expedition-1"));

    unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("stationed", unit["status"]);
    ExpectEq(Station, unit["station"]);
    ExpectFalse(unit["deployment"]);
    ExpectFalse(unit["return station"]);
    ExpectEq(HomeProvider, unit["home provider"]);
    ExpectEq(4, Roster["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void StationCannotMoveAUnitToAnotherHolding()
{
    mapping unit;
    mapping foreignStation = ([
        "type": "domain section",
        "holding": "durthan castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);

    ExpectFalse(DomainService->stationDomainUnit(Roster, "keep-knights",
        foreignStation));
    unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq(HomeProvider, unit["station"]);
    ExpectEq(1, Roster["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void StationsEnforceTroopSpecificDefaultUnitCapacity()
{
    mapping secondProvider = HomeProvider + ([
        "section": "west tower"
    ]);
    mapping secondStation = Station + ([
        "section": "south tower"
    ]);

    ExpectTrue(DomainService->addDomainUnit(Roster, "first-knights",
        "knight", HomeProvider, 3));
    ExpectTrue(DomainService->addDomainUnit(Roster, "second-knights",
        "knight", secondProvider, 3));
    ExpectTrue(DomainService->stationDomainUnit(Roster, "first-knights",
        Station));

    ExpectFalse(DomainService->stationDomainUnit(Roster, "second-knights",
        Station));
    ExpectTrue(DomainService->stationDomainUnit(Roster, "second-knights",
        secondStation));
    ExpectEq(4, Roster["revision"]);
    ExpectEq(secondProvider,
        DomainService->getDomainUnit(Roster, "second-knights")
            ["home provider"]);
}

/////////////////////////////////////////////////////////////////////////////
void AvailableStationsExcludeIncompleteAndOverCapacityBuildings()
{
    mapping secondProvider = HomeProvider + ([
        "section": "west tower"
    ]);
    mapping holdings = ([
        "argalach castle": ([
            "upgrades": ([
                "keep": ([
                    "construction completion": time() - 1,
                    "selected sections": ([
                        "keep": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ]),
                "east tower": ([
                    "construction completion": time() - 1,
                    "selected sections": ([
                        "tower": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ]),
                "south tower": ([
                    "construction completion": time() - 1,
                    "selected sections": ([
                        "tower": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ]),
                "unfinished tower": ([
                    "construction completion": time() + 60,
                    "selected sections": ([
                        "tower": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ]),
                "damaged tower": ([
                    "construction completion": time() - 1,
                    "condition": 0,
                    "selected sections": ([
                        "tower": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ])
            ])
        ])
    ]);

    DomainService->addDomainUnit(Roster, "first-knights", "knight",
        HomeProvider, 3);
    DomainService->addDomainUnit(Roster, "second-knights", "knight",
        secondProvider, 3);
    DomainService->stationDomainUnit(Roster, "first-knights", Station);

    mapping *choices = DomainService->getAvailableDomainUnitStations(
        holdings, Roster, "argalach castle", "second-knights");
    string *sections = ({});
    foreach (mapping choice in choices)
    {
        sections += ({ choice["station"]["section"] });
    }

    ExpectTrue(member(sections, "keep") >= 0);
    ExpectTrue(member(sections, "south tower") >= 0);
    ExpectFalse(member(sections, "east tower") >= 0);
    ExpectFalse(member(sections, "unfinished tower") >= 0);
    ExpectFalse(member(sections, "damaged tower") >= 0);
}

/////////////////////////////////////////////////////////////////////////////
void RecallCannotOverfillAStationThatFilledDuringDeployment()
{
    mapping secondProvider = HomeProvider + ([
        "section": "west tower"
    ]);
    mapping thirdProvider = HomeProvider + ([
        "section": "north tower"
    ]);
    mapping replacementStation = Station + ([
        "section": "east tower"
    ]);

    ExpectTrue(DomainService->addDomainUnit(Roster, "deployed-knights",
        "knight", HomeProvider, 3));
    ExpectTrue(DomainService->addDomainUnit(Roster, "posted-knights",
        "knight", secondProvider, 2));
    ExpectTrue(DomainService->addDomainUnit(Roster, "reinforcement-knights",
        "knight", thirdProvider, 3));
    ExpectTrue(DomainService->stationDomainUnit(Roster, "posted-knights",
        HomeProvider));
    ExpectTrue(DomainService->musterDomainUnit(Roster, "deployed-knights",
        "expedition-capacity"));
    ExpectTrue(DomainService->stationDomainUnit(Roster,
        "reinforcement-knights", HomeProvider));

    int revisionBeforeBlockedRecall = Roster["revision"];
    ExpectFalse(DomainService->recallDomainUnit(Roster, "deployed-knights",
        "expedition-capacity"));
    ExpectEq("mustered",
        DomainService->getDomainUnit(Roster, "deployed-knights")["status"]);
    ExpectEq(revisionBeforeBlockedRecall, Roster["revision"]);

    ExpectTrue(DomainService->stationDomainUnit(Roster,
        "reinforcement-knights", replacementStation));
    ExpectTrue(DomainService->recallDomainUnit(Roster, "deployed-knights",
        "expedition-capacity"));
    ExpectEq(HomeProvider,
        DomainService->getDomainUnit(Roster, "deployed-knights")["station"]);
}

/////////////////////////////////////////////////////////////////////////////
void ReplacedProviderMakesItsStationedUnitsUnavailable()
{
    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);

    ExpectTrue(DomainService->updateDomainUnitProvider(Roster,
        "argalach castle", "keep", ({})));

    mapping unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("unavailable", unit["status"]);
    ExpectFalse(unit["provider active"]);
    ExpectFalse(unit["station"]);
    ExpectEq(HomeProvider, unit["home provider"]);
    ExpectEq(5, unit["strength"]);
    ExpectFalse(DomainService->musterDomainUnit(Roster, "keep-knights",
        "expedition-1"));
}

/////////////////////////////////////////////////////////////////////////////
void RetiredProviderCanBeRecalledWithoutRestoringItsOldStation()
{
    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);
    DomainService->musterDomainUnit(Roster, "keep-knights", "expedition-1");

    ExpectTrue(DomainService->updateDomainUnitProvider(Roster,
        "argalach castle", "keep", ({})));
    ExpectTrue(DomainService->recallDomainUnit(Roster, "keep-knights",
        "expedition-1"));

    mapping unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("unavailable", unit["status"]);
    ExpectFalse(unit["station"]);
    ExpectFalse(unit["deployment"]);
    ExpectEq(HomeProvider, unit["home provider"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignValidatesOrdersAndAppliesCasualtiesOnlyOnce()
{
    mapping campaign;
    mapping result;
    mapping duplicate;
    int revisionAfterResolution;

    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);
    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "campaign-1"));

    campaign = DomainService->getActiveDomainCampaign(Roster);
    ExpectEq("campaign-1", campaign["id"]);
    ExpectEq("orders", campaign["status"]);
    ExpectEq("mustered", Roster["units"]["keep-knights"]["status"]);
    ExpectFalse(DomainService->recallDomainUnit(Roster, "keep-knights",
        "campaign-1"));
    ExpectFalse(DomainService->commitNpcDomainCampaignOrder(Roster,
        "campaign-1", "unknown-unit", "attack"));
    ExpectFalse(DomainService->commitNpcDomainCampaignOrder(Roster,
        "campaign-1", "keep-knights", "charge"));
    ExpectFalse(DomainService->resolveNpcDomainCampaignRound(Roster,
        "campaign-1", campaign["round id"]));

    ExpectTrue(DomainService->commitNpcDomainCampaignOrder(Roster,
        "campaign-1", "keep-knights", "attack"));
    ExpectFalse(DomainService->commitNpcDomainCampaignOrder(Roster,
        "campaign-1", "keep-knights", "guard"));

    result = DomainService->resolveNpcDomainCampaignRound(Roster,
        "campaign-1", campaign["round id"]);
    ExpectTrue(mappingp(result));
    ExpectTrue(result["success"]);
    ExpectEq("The raider blockade is cleared.", result["objective"]);
    ExpectEq(5, result["enemy casualties"]);
    ExpectEq(1, result["casualties"]["keep-knights"]);
    ExpectEq(4, Roster["units"]["keep-knights"]["strength"]);
    ExpectEq("stationed", Roster["units"]["keep-knights"]["status"]);

    revisionAfterResolution = Roster["revision"];
    duplicate = DomainService->resolveNpcDomainCampaignRound(Roster,
        "campaign-1", campaign["round id"]);
    ExpectEq(result["objective"], duplicate["objective"]);
    ExpectEq(4, Roster["units"]["keep-knights"]["strength"]);
    ExpectEq(revisionAfterResolution, Roster["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void EnclaveCampaignPersistsAndReplaysEachCombatRound()
{
    DomainService->addDomainUnit(Roster, "enclave-knights", "knight",
        HomeProvider, 5);
    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "enclave-campaign"));
    Roster["campaigns"]["enclave-campaign"]["enemy force"] = 24;

    for (int round = 1; round <= 5; round++)
    {
        mapping campaign =
            DomainService->getActiveDomainCampaign(Roster);
        string roundId = campaign["round id"];
        ExpectEq(round, campaign["round"]);
        ExpectTrue(DomainService->commitNpcDomainCampaignOrder(Roster,
            "enclave-campaign", "enclave-knights", "attack"));

        mapping result = DomainService->resolveNpcDomainCampaignRound(
            Roster, "enclave-campaign", roundId, 1);
        ExpectTrue(mappingp(result));
        ExpectEq(round, result["round"]);
        ExpectEq(max(({ 0, 24 - (round * 5) })),
            result["remaining enemy force"]);
        ExpectEq(min(({ 24, round * 5 })), result["enemy casualties"]);
        ExpectEq(round < 5, !result["campaign complete"]);

        int revision = Roster["revision"];
        mapping repeated = DomainService->resolveNpcDomainCampaignRound(
            Roster, "enclave-campaign", roundId, 1);
        ExpectEq(result["remaining enemy force"],
            repeated["remaining enemy force"]);
        ExpectEq(revision, Roster["revision"],
            "Retrying a resolved round cannot reapply its outcome");
    }

    mapping completed =
        DomainService->getActiveDomainCampaign(Roster);
    ExpectEq("resolved", completed["status"]);
    ExpectTrue(completed["result"]["success"]);
    ExpectEq(24, completed["result"]["enemy casualties"]);
    ExpectEq(5, Roster["units"]["enclave-knights"]["strength"]);
    ExpectEq("stationed",
        Roster["units"]["enclave-knights"]["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignMustUseItsDurableRoundIdentifier()
{
    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);
    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "campaign-2"));
    ExpectFalse(DomainService->resolveNpcDomainCampaignRound(Roster,
        "campaign-2", "campaign-2:round:2"));
    ExpectEq("orders",
        DomainService->getActiveDomainCampaign(Roster)["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignGuardOrderProtectsTheForceButDoesNotSecureTheRoad()
{
    mapping campaign;
    mapping result;

    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);
    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "guard-campaign"));
    campaign = DomainService->getActiveDomainCampaign(Roster);
    ExpectTrue(DomainService->commitNpcDomainCampaignOrder(Roster,
        "guard-campaign", "keep-knights", "guard"));

    result = DomainService->resolveNpcDomainCampaignRound(Roster,
        "guard-campaign", campaign["round id"]);
    ExpectFalse(result["success"]);
    ExpectEq("The raider blockade holds.",
        result["objective"]);
    ExpectEq(0, result["enemy casualties"]);
    ExpectEq(5, Roster["units"]["keep-knights"]["strength"]);
    ExpectEq("stationed", Roster["units"]["keep-knights"]["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignRetreatReturnsUnitsWithoutCasualties()
{
    mapping campaign;
    mapping result;

    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);
    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "retreat-campaign"));
    campaign = DomainService->getActiveDomainCampaign(Roster);
    ExpectTrue(DomainService->commitNpcDomainCampaignOrder(Roster,
        "retreat-campaign", "keep-knights", "retreat"));

    result = DomainService->resolveNpcDomainCampaignRound(Roster,
        "retreat-campaign", campaign["round id"]);
    ExpectTrue(mappingp(result));
    ExpectFalse(result["success"]);
    ExpectEq(0, sizeof(result["casualties"]));
    ExpectEq(1, sizeof(result["retreated units"]));
    ExpectEq("keep-knights", result["retreated units"][0]);
    ExpectEq(5, Roster["units"]["keep-knights"]["strength"]);
    ExpectEq("stationed", Roster["units"]["keep-knights"]["status"]);
    ExpectEq(HomeProvider["section"],
        Roster["units"]["keep-knights"]["station"]["section"]);
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignIsBoundedToThreeUnitsAndOneActiveRound()
{
    DomainService->addDomainUnit(Roster, "unit-1", "knight", HomeProvider, 1);
    DomainService->addDomainUnit(Roster, "unit-2", "knight", HomeProvider, 1);
    DomainService->addDomainUnit(Roster, "unit-3", "knight", HomeProvider, 1);
    DomainService->addDomainUnit(Roster, "unit-4", "knight", HomeProvider, 1);

    ExpectTrue(DomainService->startNpcDomainCampaign(Roster,
        "bounded-campaign"));
    ExpectFalse(DomainService->startNpcDomainCampaign(Roster,
        "second-campaign"));
    ExpectEq(3, sizeof(DomainService->getActiveDomainCampaign(Roster)
        ["participating units"]));
    ExpectEq("stationed", Roster["units"]["unit-4"]["status"]);
    ExpectFalse(DomainService->musterDomainUnit(Roster, "unit-4",
        "other-expedition"));
}

/////////////////////////////////////////////////////////////////////////////
void RosterReadReturnsIndependentUnitRecords()
{
    mapping unit;
    DomainService->addDomainUnit(Roster, "keep-knights", "knight",
        HomeProvider, 5);

    mapping snapshot = DomainService->getDomainUnitRoster(Roster);
    snapshot["keep-knights"]["home provider"]["section"] = "changed";

    unit = DomainService->getDomainUnit(Roster, "keep-knights");
    ExpectEq("keep", unit["home provider"]["section"]);
}
