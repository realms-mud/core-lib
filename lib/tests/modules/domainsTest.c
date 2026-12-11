//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");
}

/////////////////////////////////////////////////////////////////////////////
void LegacySeneschalTypeCreatesCanonicalHenchman()
{
    object service = getService("domain");
    Player.addPlayerHolding("argalach castle");

    mapping legacyData = service->getRandomHenchman("senechal",
        "apprentice", 1, 100);
    mapping canonicalData = service->getRandomHenchman("seneschal",
        "apprentice", 1, 100);
    ExpectEq("seneschal", legacyData["type"]);
    ExpectEq("seneschal", canonicalData["type"]);
    ExpectEq("/lib/instances/traits/domains/apprentice-seneschal.c",
        legacyData["traits"][0]);

    object worker = Player.addHenchman("argalach castle", legacyData);
    ExpectTrue(objectp(worker));
    ExpectEq("seneschal", worker->type());
    ExpectTrue(worker->hasTraitOfRoot("seneschal"));

    mapping journeymanData = service->getRandomHenchman("senechal",
        "journeyman", 1, 100);
    object experiencedWorker = Player.addHenchman("argalach castle",
        journeymanData);
    ExpectTrue(objectp(experiencedWorker));
    ExpectEq("average worker",
        service->getBenefitLevel(experiencedWorker, "senechal"));
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteAssignmentLivesInDomainService()
{
    object service = getService("domain");
    object dueWork = getService("dueWork");

    ExpectTrue(function_exists("assignHenchmanToResourceSiteForPlayer",
        service));
    ExpectTrue(function_exists("releaseHenchmanFromResourceSiteForPlayer",
        service));
    ExpectTrue(function_exists(
        "assignHenchmanToFacilityWorkOrderForPlayer", service));
    ExpectTrue(function_exists(
        "releaseHenchmanFromFacilityWorkOrderForPlayer", service));
    ExpectTrue(function_exists("assignHenchmanToDutyForPlayer", service));
    ExpectTrue(function_exists("releaseHenchmanDutyForPlayer", service));
    ExpectTrue(function_exists("removeHenchmanForPlayer", service));
    ExpectTrue(function_exists("reconcileDomainProductionForPlayer",
        dueWork));
    ExpectFalse(function_exists("assignHenchmanToResourceSite", Player));
    ExpectFalse(function_exists("releaseHenchmanFromResourceSite", Player));
    ExpectFalse(function_exists("assignHenchmanToFacilityWorkOrder", Player));
    ExpectFalse(function_exists("releaseHenchmanFromFacilityWorkOrder",
        Player));
    ExpectFalse(function_exists("assignHenchmanToDuty", Player));
    ExpectFalse(function_exists("releaseHenchmanDuty", Player));
    ExpectFalse(function_exists("removeHenchman", Player));
    ExpectFalse(function_exists("reconcileDomainFacilityProduction", Player));
}

/////////////////////////////////////////////////////////////////////////////
private int startDomainUpgrade(string location, string element, string upgrade,
    mapping componentData)
{
    return getService("domain")->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), location, element, upgrade,
        componentData);
}

/////////////////////////////////////////////////////////////////////////////
void DomainConstructionIsOwnedByTheDomainService()
{
    object service = getService("domain");

    ExpectTrue(function_exists("startDomainUpgrade", service));
    ExpectFalse(function_exists("buildDomainUpgrade", Player));
}

/////////////////////////////////////////////////////////////////////////////
void GetDomainTypeReturnsCorrectValue()
{
    ExpectFalse(Player.getDomainType("argalach castle"));

    Player.addPlayerHolding("argalach castle");
    ExpectEq("castle", Player.getDomainType("argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void NoComponentDataCannotCreateAFreeUpgrade()
{
    Player.addPlayerHolding("argalach castle");

    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", 0));
    ExpectEq(([]), Player.getDomainUpgrades("argalach castle"));
    ExpectEq(([]), Player.getPendingDomainProjects("argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void GetDomainUpgradesReturnsCorrectValue()
{
    ExpectEq(([]), Player.getDomainUpgrades("argalach castle"));

    Player.addPlayerHolding("argalach castle");
    ExpectEq(([]), Player.getDomainUpgrades("argalach castle"));

    Player.seedDomainUpgradeForTest("argalach castle", "keep", "stone keep");
    Player.seedDomainUpgradeForTest("argalach castle", "northwest tower", "mage northwest tower");
    Player.seedDomainUpgradeForTest("argalach castle", "northeast tower", "mage northeast tower");
    Player.seedDomainUpgradeForTest("argalach castle", "southwest tower", "mage southwest tower");
    Player.seedDomainUpgradeForTest("argalach castle", "southeast tower", "mage southeast tower");
    Player.seedDomainUpgradeForTest("argalach castle", "northwest castle tower", "mage northwest castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "northeast castle tower", "mage northeast castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "southwest castle tower", "ballista southwest castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "north castle tower", "gate north castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "south castle tower", "gate south castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "west castle tower", "archer's west castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "east castle tower", "gate east castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "southeast castle tower", "mage southeast castle tower");
    Player.seedDomainUpgradeForTest("argalach castle", "north tower", "ballista north tower");
    Player.seedDomainUpgradeForTest("argalach castle", "south tower", "ballista south tower");
    Player.seedDomainUpgradeForTest("argalach castle", "west tower", "gate west tower");
    Player.seedDomainUpgradeForTest("argalach castle", "east tower", "ballista east tower");
    Player.seedDomainUpgradeForTest("argalach castle", "western north wall", "stone western north wall");
    Player.seedDomainUpgradeForTest("argalach castle", "eastern north wall", "stone eastern north wall");
    Player.seedDomainUpgradeForTest("argalach castle", "western south wall", "stone western south wall");
    Player.seedDomainUpgradeForTest("argalach castle", "eastern south wall", "stone eastern south wall");
    Player.seedDomainUpgradeForTest("argalach castle", "northern west wall", "stone northern west wall");
    Player.seedDomainUpgradeForTest("argalach castle", "southern west wall", "stone southern west wall");
    Player.seedDomainUpgradeForTest("argalach castle", "northern east wall", "stone northern east wall");
    Player.seedDomainUpgradeForTest("argalach castle", "southern east wall", "stone southern east wall");
    Player.seedDomainUpgradeForTest("argalach castle", "western north castle wall", "stone western north castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "western south castle wall", "stone western south castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "eastern north castle wall", "stone eastern north castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "eastern south castle wall", "stone eastern south castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "northern west castle wall", "stone northern west castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "northern east castle wall", "stone northern east castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "southern west castle wall", "stone southern west castle wall");
    Player.seedDomainUpgradeForTest("argalach castle", "southern east castle wall", "stone southern east castle wall");

    string *result = ({
        "south tower",
        "southern west castle wall",
        "southern west wall",
        "northern east wall",
        "keep",
        "east tower",
        "southeast castle tower",
        "northern west castle wall",
        "western south wall",
        "eastern north wall",
        "northwest castle tower",
        "south castle tower",
        "southern east castle wall",
        "southwest castle tower",
        "northwest tower",
        "east castle tower",
        "eastern north castle wall",
        "west castle tower",
        "western north wall",
        "eastern south castle wall",
        "eastern south wall",
        "north tower",
        "western north castle wall",
        "northeast castle tower",
        "southeast tower",
        "western south castle wall",
        "west tower",
        "northeast tower",
        "northern west wall",
        "southwest tower",
        "southern east wall",
        "north castle tower",
        "northern east castle wall"
    });

    mapping upgrades = Player.getDomainUpgrades("argalach castle");
    ExpectEq(result, m_indices(upgrades));

    ExpectTrue(member(upgrades["west tower"], "construction completion"));
    ExpectTrue(member(upgrades["west tower"], "construction started"));
    ExpectTrue(member(upgrades["west tower"], "name"));
}

/////////////////////////////////////////////////////////////////////////////
void DomainHiringRequiresResearchOwnershipAndPayment()
{
    string researchPath =
        "/lib/instances/research/domains/hiring/basicHiring.c";
    ExpectFalse(objectp(Player->hireDomainHenchman("argalach castle",
        "engineer", "apprentice")));

    Player.addPlayerHolding("argalach castle");
    Player.addMoney(250);
    ExpectFalse(objectp(Player->hireDomainHenchman("argalach castle",
        "engineer", "apprentice")));
    ExpectEq(250, Player.Money());
    ExpectTrue(Player.initiateResearch(researchPath));

    mapping hiringMenu = getService("domain")->getHiringMenu(Player,
        "argalach castle");
    string option = 0;
    foreach (string key, mapping entry in hiringMenu)
    {
        if (entry["profession"] == "engineer" &&
            entry["rating"] == "apprentice")
        {
            option = key;
            ExpectSubStringMatch("one-time recruitment fee",
                entry["description"]);
        }
    }

    object selector = clone_object(
        "/lib/modules/domains/hiringSelector.c");
    selector->setLocation("argalach castle");
    move_object(selector, Player);
    selector->initiateSelector(Player);
    command(option, Player);

    mapping henchmen = Player.getHenchmen("engineer", "argalach castle");
    ExpectEq(1, sizeof(henchmen));
    object worker = henchmen[m_indices(henchmen)[0]];
    ExpectEq("engineer", worker->type());
    ExpectEq("idle", worker->activity());
    ExpectFalse(worker->isHireling(),
        "Retained staff must not expire on an NPC-age timer");
    ExpectEq(0, Player.Money());
    ExpectSubStringMatch("You recruit .* as an apprentice engineer",
        implode(Player.caughtMessages(), "\n"));

    mapping domainSnapshot = Player.snapshotDomainsForTest();
    object restoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    restoredPlayer.restoreDomainsForTest(domainSnapshot);
    mapping restoredHenchmen = restoredPlayer.getHenchmen("engineer",
        "argalach castle");
    ExpectEq(1, sizeof(restoredHenchmen));
    object restoredWorker = restoredHenchmen[m_indices(restoredHenchmen)[0]];
    ExpectEq(worker->rosterId(), restoredWorker->rosterId());
    ExpectEq(worker->TraitNames(), restoredWorker->TraitNames());
    ExpectFalse(restoredWorker->isHireling());
    destruct(restoredPlayer);

    command("exit", Player);
    selector->cleanUp();

    object taskSelector = clone_object("/lib/modules/domains/taskSelector.c");
    taskSelector->setLocation("argalach castle");
    move_object(taskSelector, Player);
    taskSelector->initiateSelector(Player);
    command("1", Player);
    ExpectSubStringMatch("engineer.*idle",
        implode(Player.caughtMessages(), "\n"));
    command("exit", Player);
    taskSelector->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
void MinerStaffCanBeRecruitedForFacilityWork()
{
    Player.addPlayerHolding("argalach castle");
    Player.addMoney(250);
    ExpectTrue(Player.initiateResearch(
        "/lib/instances/research/domains/hiring/basicHiring.c"));

    mapping hiringMenu = getService("domain")->getHiringMenu(Player,
        "argalach castle");
    int hasMinerOffer = 0;
    foreach (string key, mapping entry in hiringMenu)
    {
        if (entry["profession"] == "miner" &&
            entry["rating"] == "apprentice")
        {
            hasMinerOffer = 1;
            ExpectEq(250, entry["cost"]);
        }
    }

    ExpectTrue(hasMinerOffer,
        "Mining facilities must have an ordinary miner recruitment path");
    object worker = Player->hireDomainHenchman("argalach castle", "miner",
        "apprentice");
    ExpectTrue(objectp(worker));
    ExpectEq("miner", worker->type());
    ExpectTrue(worker->hasTraitOfRoot("miner"));
    ExpectTrue(mappingp(getService("domain")->getBenefits(Player, worker,
        "miner", "argalach castle")));
    ExpectEq(0, Player.Money());
}

/////////////////////////////////////////////////////////////////////////////
void AdministrationShowsStatusOnlyForAnOwnedHolding()
{
    Player.addPlayerHolding("argalach castle");
    Player.seedDomainUpgradeForTest("argalach castle", "keep",
        "stone keep");

    mapping unauthorized = getService("domain")->getAdministrationMenu(
        Player, "hillgarath trading post");
    ExpectEq(([]), unauthorized,
        "The administration menu cannot expose another holding");

    object selector = clone_object(
        "/lib/modules/domains/administrationSelector.c");
    selector->setLocation("argalach castle");
    move_object(selector, Player);
    selector->initiateSelector(Player);

    ExpectSubStringMatch("Review Domain Project Status",
        implode(Player.caughtMessages(), "\n"));
    command("1", Player);
    ExpectSubStringMatch("Completed sections: 1",
        implode(Player.caughtMessages(), "\n"));
    ExpectSubStringMatch("Projects in progress: 0",
        implode(Player.caughtMessages(), "\n"));
    command("2", Player);
}

/////////////////////////////////////////////////////////////////////////////
void RemovePlayerHoldingRemovesHolding()
{
    Player.addPlayerHolding("argalach castle");
    Player.seedDomainUpgradeForTest("argalach castle", "keep", "stone keep");
    Player.seedDomainUpgradeForTest("argalach castle", "northwest tower",
        "mage northwest tower");

    mapping upgrades = Player.getDomainUpgrades("argalach castle");
    ExpectEq("castle", Player.getDomainType("argalach castle"));
    ExpectEq(({ "keep", "northwest tower" }), m_indices(upgrades));

    Player.removePlayerHolding("argalach castle");
    upgrades = Player.getDomainUpgrades("argalach castle");
    ExpectFalse(Player.getDomainType("argalach castle"));
    ExpectEq(({ }), m_indices(upgrades));
}

/////////////////////////////////////////////////////////////////////////////
void GetTitlesReturnsListOfTitles()
{
    ExpectEq(({ }), Player.getTitles());
    Player.addPlayerHolding("argalach castle");
    ExpectEq(({ "##Count## of Argalach" }), Player.getTitles());
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmenReturnsEmptyListWhenUnownedLocationUsed()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]);
    Player.addPlayerHolding("durthan castle");
    ExpectTrue(Player.addHenchman("durthan castle", henchman));

    ExpectEq(([]), Player.getHenchmen("all", "argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmenReturnsCorrectListForLocation()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]);

    ExpectFalse(Player.addHenchman("argalach castle", henchman));

    Player.addPlayerHolding("argalach castle");
    ExpectEq(([]), Player.getHenchmen("argalach castle"));

    ExpectFalse(Player.addHenchman("argalach castle"));
    ExpectFalse(Player.addHenchman("argalach castle", ([ "name": "Bob" ])));
    ExpectEq(([]), Player.getHenchmen("argalach castle"));

    Player.addPlayerHolding("durthan castle");
    ExpectTrue(Player.addHenchman("argalach castle", henchman));

    henchman["name"] = "Bob the Boorish";
    ExpectTrue(Player.addHenchman("durthan castle", henchman));

    mapping henchmen = Player.getHenchmen("all", "argalach castle");
    ExpectEq(1, sizeof(henchmen));
    object tantor = Player.getHenchman("Tantor the Unclean",
        "argalach castle");
    ExpectTrue(member(m_indices(henchmen), tantor->rosterId()) > -1);

    ExpectEq("Tantor the Unclean", tantor.short());
    ExpectEq("building", tantor.activity());
    ExpectEq("mage", tantor.persona());
    ExpectEq(10, tantor.effectiveLevel());
    ExpectEq("architect", tantor.type());
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmenReturnsAllHenchmenWhenNoLocationUsed()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]);

    Player.addPlayerHolding("argalach castle");
    Player.addPlayerHolding("durthan castle");

    ExpectTrue(Player.addHenchman("argalach castle", henchman));

    henchman["name"] = "Bob the Boorish";
    ExpectTrue(Player.addHenchman("durthan castle", henchman));

    mapping henchmen = Player.getHenchmen();
    ExpectEq(2, sizeof(henchmen));
    ExpectTrue(member(henchmen, Player.getHenchman(
        "Bob the Boorish")->rosterId()));
    ExpectTrue(member(henchmen, Player.getHenchman(
        "Tantor the Unclean")->rosterId()));
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmenReturnsCorrectTypeOfHenchmen()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type" : "carpenter",
        "persona" : "swordsman",
        "traits": ({ "/lib/instances/traits/domains/journeyman-carpenter.c" }),
        "level" : 10,
        "activity" : "building"
    ]);

    Player.addPlayerHolding("argalach castle");
    ExpectTrue(Player.addHenchman("argalach castle", henchman), "added henchman");

    mapping henchmen = Player.getHenchmen("carpenter");
    object tantor = Player.getHenchman("Tantor the Unclean");
    ExpectTrue(member(henchmen, tantor->rosterId()), "Tantor in list");

    ExpectEq("Tantor the Unclean", tantor.short());
    ExpectEq("building", tantor.activity());
    ExpectEq("swordsman", tantor.persona());
    ExpectEq(10, tantor.effectiveLevel());
    ExpectEq("carpenter", tantor.type());
    ExpectTrue(tantor.hasTraitOfRoot("carpenter"), "is a carpenter");
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmanReturnsCorrectHenchman()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]);

    Player.addPlayerHolding("argalach castle");
    object tantor = Player.addHenchman("argalach castle", henchman);

    ExpectEq(tantor, Player.getHenchman("Tantor the Unclean"));
    ExpectEq(tantor, Player.getHenchman("Tantor the Unclean",
        "argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void GetHenchmanRejectsAmbiguousNamesAcrossHoldings()
{
    mapping henchman = ([
        "name": "Tantor the Unclean",
        "type": "architect",
        "persona": "mage",
        "level": 10,
        "activity": "building"
    ]);

    Player.addPlayerHolding("argalach castle");
    Player.addPlayerHolding("durthan castle");
    object argalachWorker = Player.addHenchman("argalach castle", henchman);
    object durthanWorker = Player.addHenchman("durthan castle", henchman);

    ExpectTrue(argalachWorker);
    ExpectTrue(durthanWorker);
    ExpectFalse(Player.getHenchman("Tantor the Unclean"));
    ExpectEq(argalachWorker, Player.getHenchman("Tantor the Unclean",
        "argalach castle"));
    ExpectEq(durthanWorker, Player.getHenchman("Tantor the Unclean",
        "durthan castle"));
}
