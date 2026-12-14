//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object Wagon;
string JourneyId;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "findOptionByText",
        "setupWagon",
        "learnVehicleCombatBasics",
        "createEventSelector",
        "onSelectorCompleted"
    });
}

/////////////////////////////////////////////////////////////////////////////
public void onSelectorCompleted(object caller)
{
    if (objectp(caller))
    {
        caller->cleanUp();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupWagon()
{
    Wagon = Player->addVehicle("wagon", "eledhel");
    if (objectp(Wagon))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint =
            vehicleService->queryVehicleBlueprint("wagon");
        Wagon->initializeVehicle(blueprint);
        Wagon->addCargo("grain", 3);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int learnVehicleCombatBasics()
{
    int ret = Player->addSkillPoints(20) &&
        Player->addResearchPoints(2);

    if (ret)
    {
        ret = Player->advanceSkill("carpentry", 2) &&
            Player->advanceSkill("nautical skills", 1) &&
            Player->initiateResearch(
                "/lib/instances/research/crafting/materials/"
                "craftCommonWood.c") &&
            Player->addResearchTree(
                "/lib/instances/research/vehicles/vehicleConstruction.c") &&
            Player->isResearched(
                "/lib/instances/research/vehicles/craftVehicles.c");
    }
    if (ret)
    {
        ret = Player->advanceSkill("weapon smithing", 3) &&
            Player->advanceSkill("tactics", 2) &&
            Player->addResearchTree(
                "/lib/instances/research/vehicles/vehicleCombat.c");
    }
    return ret && Player->isResearched(
        "/lib/instances/research/vehicles/vehicleCombatBasics.c");
}

/////////////////////////////////////////////////////////////////////////////
private void createEventSelector(mapping routeInfo, string eventType)
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    Selector->setVehicle(Wagon);
    Selector->setRouteInfo(routeInfo);
    Selector->setDestination("Hillgarath");
    Selector->setEventTypeForTesting(eventType);
    JourneyId = sprintf("event-test-%d-%d", time(), random(1000000000));
    mapping eventData = Selector->getJourneyEventData();
    Player->setCurrentLocation("eledhel");
    getService("travel")->beginJourney(Player, JourneyId, "eledhel",
        "Hillgarath", routeInfo, 0, Wagon, eventData);
    Selector->setJourneyId(JourneyId);
    Selector->setJourneyEventData(eventData);
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("eventtest%d%d", time(),
        random(1000000000)));
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("eledhel");

    setupWagon();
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
private void resetPlayerMessages()
{
    if (Player && function_exists("resetCatchList", Player))
    {
        Player->resetCatchList();
    }
}

/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string result = "0";
    string message = Player->caughtMessage();
    if (!message || message == "")
    {
        return result;
    }
    string *lines = explode(message, "\n");

    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), searchText)))
        {
            result = regreplace(line,
                "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
void EventSelectorDisplaysEventDescription()
{
    createEventSelector(([
        "type": "overland",
        "days": 5,
        "danger": 50
    ]), "pirates");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Event", message);
}

/////////////////////////////////////////////////////////////////////////////
void EventSelectorPresentsTacticalOrders()
{
    createEventSelector(([
        "type": "overland",
        "days": 5,
        "danger": 50
    ]), "pirates");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    int hasEngage = sizeof(regexp(({ message }), "Engage"));
    int hasGuard = sizeof(regexp(({ message }), "Guard"));
    int hasRetreat = sizeof(regexp(({ message }), "Retreat"));
    int hasBribe = sizeof(regexp(({ message }), "Bribe"));
    ExpectTrue(hasEngage && hasGuard && hasRetreat && hasBribe,
        "NPC encounters should show all legal tactical orders");
}

/////////////////////////////////////////////////////////////////////////////
void EngageCommitsItsResultBeforeApplyingVehicleDamage()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    Selector->setEncounterRollsForTesting(([
        "enemy power": 4,
        "attack": 0,
        "enemy defense": 0
    ]));
    int cashBefore = Player->getCash();
    int structureBefore = Wagon->getCurrentStructure();
    int expectedDamage = 7 - Wagon->getDefense();
    if (Wagon->getWeaponPower() > 1)
    {
        expectedDamage--;
    }
    if (expectedDamage < 1)
    {
        expectedDamage = 1;
    }
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command(findOptionByText("Engage"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];

    ExpectEq("engage", result["order"]);
    ExpectTrue(mappingp(result["rolls"]),
        "The random inputs must be stored with the order result");
    ExpectEq(0, result["loot"],
        "NPC encounters must not create an unbounded cash reward");
    ExpectEq(expectedDamage, result["damage"]);
    ExpectEq(result["structure after"], Wagon->getCurrentStructure());
    ExpectTrue(Wagon->getCurrentStructure() < structureBefore);
    ExpectEq(cashBefore, Player->getCash(),
        "Engaging must not mint cash or rewards");
}

/////////////////////////////////////////////////////////////////////////////
void VehicleCombatResearchImprovesOverlandEngagement()
{
    ExpectTrue(learnVehicleCombatBasics());
    ExpectEq(1, Player->researchBonusTo("overland warfare"));
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    Selector->setEncounterRollsForTesting(([
        "enemy power": 4,
        "attack": 0,
        "enemy defense": 0
    ]));
    resetPlayerMessages();
    Selector->initiateSelector(Player);
    command(findOptionByText("Engage"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];
    int enemyDamage = Wagon->getWeaponPower() + 1 - 1;
    if (enemyDamage < 1)
    {
        enemyDamage = 1;
    }
    ExpectEq(1, result["rolls"]["research warfare bonus"]);
    ExpectEq(0, result["rolls"]["research attack bonus"]);
    ExpectEq(0, result["rolls"]["research defense bonus"]);
    ExpectEq(5 - enemyDamage, result["enemy strength after"]);
}

/////////////////////////////////////////////////////////////////////////////
void EngagementRequiresAndPersistsEveryCombatRound()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    Selector->setEncounterRollsForTesting(([
        "enemy power": 0,
        "attack": 4,
        "enemy defense": 0
    ]));
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command("1", Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    int rounds = sizeof(journey["encounter rounds"]);
    mapping firstRound = journey["encounter rounds"][0];
    ExpectEq(0, getService("travel")->commitJourneyEncounterResult(Player,
        JourneyId, "pirates", firstRound["order"], firstRound),
        "A previous round's order cannot be replayed against current forces");

    while (journey["status"] == "encounter" && rounds < 10)
    {
        command("1", Player);
        journey = getService("travel")->getPendingJourney(Player);
        rounds = sizeof(journey["encounter rounds"]);
    }

    ExpectEq("event resolved", journey["status"],
        "Combat remains active until enemy strength reaches zero");
    ExpectTrue(rounds > 1, "The encounter must require multiple rounds");
    ExpectEq(rounds, sizeof(journey["encounter rounds"]),
        "Every applied round is recorded once");
    ExpectEq(0, journey["enemy strength"],
        "Victory persists zero remaining enemy strength");
    ExpectEq("victory",
        journey["encounter rounds"][rounds - 1]["outcome"]);
}

/////////////////////////////////////////////////////////////////////////////
void GuardOrderUsesThePersistedTacticalResult()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    Selector->setEncounterRollsForTesting(([
        "enemy power": 4
    ]));
    int expectedDamage = 7 - Wagon->getDefense() - 3;
    if (expectedDamage < 0)
    {
        expectedDamage = 0;
    }
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command(findOptionByText("Guard"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];
    ExpectEq("guard", result["order"]);
    ExpectEq(expectedDamage, result["damage"]);
    ExpectEq(result["structure after"], Wagon->getCurrentStructure());
    ExpectEq(0, result["loot"]);
}

/////////////////////////////////////////////////////////////////////////////
void RetreatRecordsEscapeOrLossBeforeApplyingIt()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    Selector->setEncounterRollsForTesting(([
        "retreat": 99,
        "retreat damage": 0,
        "cargo index": 0,
        "cargo loss": 0
    ]));
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command(findOptionByText("Retreat"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];
    ExpectEq("retreat", result["order"]);
    ExpectTrue(intp(result["rolls"]["retreat"]) &&
        result["rolls"]["retreat"] >= 0 &&
        result["rolls"]["retreat"] < 100);
    ExpectEq(0, result["continues"],
        "A failed retreat ends this journey");
    ExpectEq(2, Wagon->getCargoQuantity("grain"),
        "A failed retreat applies its snapshotted cargo loss once");
    ExpectEq(result["structure after"], Wagon->getCurrentStructure());
    if (sizeof(result["cargo item"]))
    {
        ExpectEq(result["cargo after"],
            Wagon->getCargoQuantity(result["cargo item"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void SuccessfulRetreatEscapesWithoutDamageOrCargoLoss()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    Selector->setEncounterRollsForTesting(([ "retreat": 0 ]));
    int structureBefore = Wagon->getCurrentStructure();
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command(findOptionByText("Retreat"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];
    ExpectEq("escaped", result["outcome"]);
    ExpectEq(1, result["continues"]);
    ExpectEq(structureBefore, Wagon->getCurrentStructure());
    ExpectEq(3, Wagon->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void StaleOrderDoesNotChangeTheVehicle()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string engage = findOptionByText("Engage");
    int structureBefore = Wagon->getCurrentStructure();
    mapping result = ([
        "order": "guard",
        "rolls": ([ "enemy power": 0 ]),
        "damage": 0,
        "structure after": structureBefore,
        "cargo item": "",
        "cargo after": 0,
        "continues": 1,
        "outcome": "guarded",
        "loot": 0
    ]);
    ExpectEq(1, getService("travel")->commitJourneyEncounterResult(Player,
        JourneyId, "pirates", "guard", result));
    ExpectEq(1,
        getService("travel")->applyJourneyEncounterResult(Player, JourneyId));
    command(engage, Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(structureBefore, Wagon->getCurrentStructure());
    ExpectEq("guard", journey["encounter order"]);
    ExpectSubStringMatch("no longer active",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidTacticalOrderIsRejected()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    int structureBefore = Wagon->getCurrentStructure();
    mapping invalidResult = ([
        "order": "plunder",
        "rolls": ([]),
        "damage": 0,
        "structure after": structureBefore,
        "cargo item": "",
        "cargo after": 0,
        "continues": 1,
        "outcome": "plunder",
        "loot": 0
    ]);

    ExpectEq(0, getService("travel")->commitJourneyEncounterResult(Player,
        JourneyId, "pirates", "plunder", invalidResult));
    ExpectEq("encounter",
        getService("travel")->getPendingJourney(Player)["status"]);
    ExpectEq(structureBefore, Wagon->getCurrentStructure());
}

/////////////////////////////////////////////////////////////////////////////
void EngagingCanDestroyTheVehicleAndStopTheJourney()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "pirates");
    Wagon->takeDamage(Wagon->getMaxStructure() - 1);
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    command(findOptionByText("Engage"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectTrue(Wagon->isDestroyed());
    ExpectEq(0, journey["continues"]);
    ExpectEq("destroyed", journey["encounter result"]["outcome"]);
}

/////////////////////////////////////////////////////////////////////////////
void BribeOptionDeductsCash()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    int cashBefore = Player->getCash();
    string bribeOption = findOptionByText("Bribe");
    if (bribeOption != "0")
    {
        resetPlayerMessages();
        command(bribeOption, Player);
        ExpectTrue(Player->getCash() < cashBefore,
            "Bribe should cost gold");
    }
}

/////////////////////////////////////////////////////////////////////////////
void BribeRevalidatesCashAtSelectionTime()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string bribeOption = findOptionByText("Bribe");
    ExpectTrue(bribeOption != "0",
        "A bribe should be offered when the player can afford it");
    Player->addCash(-Player->getCash());
    resetPlayerMessages();
    command(bribeOption, Player);

    ExpectEq(0, Player->getCash(),
        "A stale bribe option must not make cash negative");
    ExpectSubStringMatch("can no longer afford the bribe",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void ContinueOptionArrivesAtDestination()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 10
    ]), "merchant");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string continueOption = findOptionByText("Continue");
    if (continueOption != "0")
    {
        resetPlayerMessages();
        command(continueOption, Player);
        string message = implode(Player->caughtMessages(), "\n");
        ExpectSubStringMatch("arrive", message);
    }
}

/////////////////////////////////////////////////////////////////////////////
void StormDamageIsAppliedOnlyWhenTheEventIsResolved()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "storm");
    int initialStructure = Wagon->getCurrentStructure();

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    ExpectEq(initialStructure, Wagon->getCurrentStructure(),
        "Displaying a storm must not damage the vehicle");

    string continueOption = findOptionByText("Continue Journey");
    command(continueOption, Player);
    ExpectSubStringMatch("press onward",
        implode(Player->caughtMessages(), "\n"));
    ExpectTrue(Wagon->getCurrentStructure() < initialStructure,
        "Continuing through a storm should apply its damage");
}

/////////////////////////////////////////////////////////////////////////////
void FlotsamRewardIsAppliedOnlyWhenTheEventIsResolved()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "flotsam");
    int initialCash = Player->getCash();

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    ExpectEq(initialCash, Player->getCash(),
        "Displaying flotsam must not grant its reward");

    string continueOption = findOptionByText("Continue Journey");
    command(continueOption, Player);
    ExpectSubStringMatch("recover goods",
        implode(Player->caughtMessages(), "\n"));
    ExpectTrue(Player->getCash() > initialCash,
        "Resolving flotsam should grant its reward");
}

/////////////////////////////////////////////////////////////////////////////
void MaritimeRouteCanTriggerPirates()
{
    createEventSelector(([
        "type": "maritime",
        "days": 5,
        "danger": 50
    ]), "pirates");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Event", message);
}
