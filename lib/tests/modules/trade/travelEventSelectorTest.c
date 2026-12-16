//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object ControlPlayer;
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
        "learnAllVehicleCombatResearch",
        "vehicleCombatResearchPaths",
        "vehicleCombatEffects",
        "calculateCombatProbe",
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
private string *vehicleCombatResearchPaths()
{
    return ({
        "/lib/instances/research/vehicles/combat/basic-vehicle-tactics.c",
        "/lib/instances/research/vehicles/combat/vehicle-formations.c",
        "/lib/instances/research/vehicles/combat/ramming-techniques.c",
        "/lib/instances/research/vehicles/combat/naval-tactics.c",
        "/lib/instances/research/vehicles/combat/boarding-actions.c",
        "/lib/instances/research/vehicles/combat/ship-to-ship-combat.c",
        "/lib/instances/research/vehicles/combat/fleet-tactics.c",
        "/lib/instances/research/vehicles/combat/siege-warfare.c",
        "/lib/instances/research/vehicles/combat/fortification-assault.c",
        "/lib/instances/research/vehicles/combat/mobile-artillery.c",
        "/lib/instances/research/vehicles/combat/arcane-vehicle-combat.c",
        "/lib/instances/research/vehicles/combat/mystical-defenses.c",
        "/lib/instances/research/vehicles/combat/elemental-warfare.c",
        "/lib/instances/research/vehicles/combat/planar-combat.c"
    });
}

/////////////////////////////////////////////////////////////////////////////
private mapping vehicleCombatEffects()
{
    return ([
        "/lib/instances/research/vehicles/combat/basic-vehicle-tactics.c":
            (["bonus": "attack", "route": "both", "amount": 1]),
        "/lib/instances/research/vehicles/combat/vehicle-formations.c":
            (["bonus": "overland warfare", "route": "overland",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/ramming-techniques.c":
            (["bonus": "attack", "route": "both", "amount": 1]),
        "/lib/instances/research/vehicles/combat/naval-tactics.c":
            (["bonus": "nautical warfare", "route": "maritime",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/boarding-actions.c":
            (["bonus": "nautical warfare", "route": "maritime",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/ship-to-ship-combat.c":
            (["bonus": "attack", "route": "both", "amount": 3]),
        "/lib/instances/research/vehicles/combat/fleet-tactics.c":
            (["bonus": "nautical warfare", "route": "maritime",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/siege-warfare.c":
            (["bonus": "overland warfare", "route": "overland",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/fortification-assault.c":
            (["bonus": "overland warfare", "route": "overland",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/mobile-artillery.c":
            (["bonus": "overland warfare", "route": "overland",
                "amount": 1]),
        "/lib/instances/research/vehicles/combat/arcane-vehicle-combat.c":
            (["bonus": "defense", "route": "both", "amount": 2]),
        "/lib/instances/research/vehicles/combat/mystical-defenses.c":
            (["bonus": "defense", "route": "both", "amount": 1]),
        "/lib/instances/research/vehicles/combat/elemental-warfare.c":
            (["bonus": "attack", "route": "both", "amount": 1]),
        "/lib/instances/research/vehicles/combat/planar-combat.c":
            (["bonus": "attack", "route": "both", "amount": 1])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping calculateCombatProbe(object user, string routeType)
{
    return getService("travel")->calculateTravelEncounterResult(user, Wagon,
        ([
            "type": routeType,
            "days": 1,
            "danger": 80
        ]), "engage", 1, 50, ([
            "enemy power": 20,
            "attack": 4,
            "enemy defense": 0
        ]));
}

/////////////////////////////////////////////////////////////////////////////
private string combatProbeKey(string bonus)
{
    string ret = "";
    if (bonus == "overland warfare" || bonus == "nautical warfare")
    {
        ret = "research warfare bonus";
    }
    else if (bonus == "attack")
    {
        ret = "research attack bonus";
    }
    else if (bonus == "defense")
    {
        ret = "research defense bonus";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int learnAllVehicleCombatResearch()
{
    int ret = Player->addSkillPoints(1000) &&
        Player->addResearchPoints(30) &&
        Player->addAttributePointsToSpend(5) &&
        Player->spendAttributePoints("intelligence", 5);
    string *prerequisiteSkills = ({
        "carpentry", "weapon smithing", "tactics", "nautical skills",
        "engineering", "spellcraft", "elemental air", "elemental earth"
    });
    int *prerequisiteLevels = ({ 2, 10, 10, 10, 10, 15, 6, 6 });

    if (ret)
    {
        for (int index = 0;
            index < sizeof(prerequisiteSkills) && ret; index++)
        {
            ret = Player->advanceSkill(prerequisiteSkills[index],
                prerequisiteLevels[index]);
            ExpectTrue(ret, sprintf("Could not advance %s to %d",
                prerequisiteSkills[index], prerequisiteLevels[index]));
        }
    }
    ExpectTrue(ret, "Vehicle combat prerequisite skills were not available");

    if (ret)
    {
        ret = Player->initiateResearch(
            "/lib/instances/research/crafting/materials/"
            "craftCommonWood.c") &&
            Player->addResearchTree(
                "/lib/instances/research/vehicles/vehicleConstruction.c") &&
            Player->isResearched(
                "/lib/instances/research/vehicles/craftVehicles.c") &&
            Player->addResearchTree(
                "/lib/instances/research/vehicles/vehicleCombat.c") &&
            Player->isResearched(
                "/lib/instances/research/vehicles/vehicleCombatBasics.c");
    }
    ExpectTrue(ret,
        "Vehicle combat research roots could not be discovered and learned");

    if (ret)
    {
        mapping overland = calculateCombatProbe(Player, "overland");
        mapping maritime = calculateCombatProbe(Player, "maritime");
        mapping unrelatedOverland =
            calculateCombatProbe(ControlPlayer, "overland");
        mapping unrelatedMaritime =
            calculateCombatProbe(ControlPlayer, "maritime");

        ExpectEq(1, overland["rolls"]["research warfare bonus"]);
        ExpectEq(1, maritime["rolls"]["research warfare bonus"]);
        ExpectEq(0, unrelatedOverland["rolls"]["research warfare bonus"]);
        ExpectEq(0, unrelatedMaritime["rolls"]["research warfare bonus"]);
        ExpectTrue(overland["enemy strength after"] <
            unrelatedOverland["enemy strength after"]);
        ExpectTrue(maritime["enemy strength after"] <
            unrelatedMaritime["enemy strength after"]);

        string *paths = vehicleCombatResearchPaths();
        mapping effects = vehicleCombatEffects();
        object combatTree = getService("research")->researchTree(
            "/lib/instances/research/vehicles/vehicleCombat.c");
        string *declaredPaths = combatTree->getResearchPaths();

        ExpectEq(sizeof(paths) + 1, sizeof(declaredPaths),
            "The expected effects must cover every declared combat node");
        foreach (string declaredPath in declaredPaths)
        {
            ExpectTrue(declaredPath ==
                "/lib/instances/research/vehicles/vehicleCombatBasics.c" ||
                member(effects, declaredPath),
                sprintf("Combat node lacks an encounter-effect assertion: %s",
                    declaredPath));
        }

        for (int index = 0; index < sizeof(paths) && ret; index++)
        {
            string path = paths[index];
            mapping effect = effects[path];
            string *parents = combatTree->getParents(path);
            mapping beforeOverland =
                calculateCombatProbe(Player, "overland");
            mapping beforeMaritime =
                calculateCombatProbe(Player, "maritime");

            ret = mappingp(effect) && sizeof(parents) &&
                Player->isResearched(parents[0]) &&
                Player->canResearch(path);
            ExpectTrue(ret, sprintf("Combat research is unreachable: %s",
                path));

            if (ret)
            {
                ret = Player->initiateResearch(path) &&
                    Player->isResearched(path);
                ExpectTrue(ret, sprintf(
                    "Combat research did not complete: %s", path));
            }

            if (ret)
            {
                mapping afterOverland =
                    calculateCombatProbe(Player, "overland");
                mapping afterMaritime =
                    calculateCombatProbe(Player, "maritime");
                string resultKey = combatProbeKey(effect["bonus"]);
                int amount = effect["amount"];

                if (effect["route"] == "overland")
                {
                    ExpectEq(beforeOverland["rolls"][resultKey] + amount,
                        afterOverland["rolls"][resultKey], path);
                    ExpectEq(beforeMaritime["rolls"][resultKey],
                        afterMaritime["rolls"][resultKey], path);
                    if (effect["bonus"] == "defense")
                    {
                        ExpectEq(beforeOverland["damage"] - amount,
                            afterOverland["damage"], path);
                    }
                    else
                    {
                        ExpectEq(beforeOverland["enemy strength after"] -
                            amount, afterOverland["enemy strength after"],
                            path);
                    }
                    ExpectEq(beforeMaritime["enemy strength after"],
                        afterMaritime["enemy strength after"], path);
                    ExpectEq(beforeMaritime["damage"],
                        afterMaritime["damage"], path);
                }
                else if (effect["route"] == "maritime")
                {
                    ExpectEq(beforeMaritime["rolls"][resultKey] + amount,
                        afterMaritime["rolls"][resultKey], path);
                    ExpectEq(beforeOverland["rolls"][resultKey],
                        afterOverland["rolls"][resultKey], path);
                    if (effect["bonus"] == "defense")
                    {
                        ExpectEq(beforeMaritime["damage"] - amount,
                            afterMaritime["damage"], path);
                    }
                    else
                    {
                        ExpectEq(beforeMaritime["enemy strength after"] -
                            amount, afterMaritime["enemy strength after"],
                            path);
                    }
                    ExpectEq(beforeOverland["enemy strength after"],
                        afterOverland["enemy strength after"], path);
                    ExpectEq(beforeOverland["damage"],
                        afterOverland["damage"], path);
                }
                else
                {
                    ExpectEq(beforeOverland["rolls"][resultKey] + amount,
                        afterOverland["rolls"][resultKey], path);
                    ExpectEq(beforeMaritime["rolls"][resultKey] + amount,
                        afterMaritime["rolls"][resultKey], path);
                    if (effect["bonus"] == "defense")
                    {
                        ExpectEq(beforeOverland["damage"] - amount,
                            afterOverland["damage"], path);
                        ExpectEq(beforeMaritime["damage"] - amount,
                            afterMaritime["damage"], path);
                    }
                    else
                    {
                        ExpectEq(beforeOverland["enemy strength after"] -
                            amount, afterOverland["enemy strength after"],
                            path);
                        ExpectEq(beforeMaritime["enemy strength after"] -
                            amount, afterMaritime["enemy strength after"],
                            path);
                    }
                }
            }
        }

        if (ret)
        {
            mapping finalOverland =
                calculateCombatProbe(Player, "overland");
            mapping finalMaritime =
                calculateCombatProbe(Player, "maritime");
            mapping finalRiver = calculateCombatProbe(Player, "river");
            mapping finalControlOverland =
                calculateCombatProbe(ControlPlayer, "overland");
            mapping finalControlMaritime =
                calculateCombatProbe(ControlPlayer, "maritime");

            ExpectEq(5, finalOverland["rolls"]["research warfare bonus"]);
            ExpectEq(4, finalMaritime["rolls"]["research warfare bonus"]);
            ExpectEq(finalMaritime["rolls"]["research warfare bonus"],
                finalRiver["rolls"]["research warfare bonus"]);
            ExpectEq(0,
                finalControlOverland["rolls"]["research warfare bonus"]);
            ExpectEq(0,
                finalControlMaritime["rolls"]["research warfare bonus"]);
            ExpectEq(0,
                finalControlOverland["rolls"]["research attack bonus"]);
            ExpectEq(0,
                finalControlMaritime["rolls"]["research attack bonus"]);
            ExpectEq(0,
                finalControlOverland["rolls"]["research defense bonus"]);
            ExpectEq(0,
                finalControlMaritime["rolls"]["research defense bonus"]);
        }
    }
    return ret;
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
    Selector->setEncounterUser(Player);
    Selector->setRouteInfo(routeInfo);
    Selector->setDestination("Hillgarath");
    Player->setTravelEncounterCooldowns(([]));
    Selector->setEventTypeForTesting(eventType);
    JourneyId = sprintf("event-test-%d-%d", time(), random(1000000000));
    mapping eventData = Selector->getJourneyEventData();
    Player->setCurrentLocation("eledhel");
    getService("travel")->beginJourney(Player, JourneyId, "eledhel",
        "Hillgarath", routeInfo, 0, Wagon, eventData);
    if (stringp(eventData["cooldown key"]) &&
        sizeof(eventData["cooldown key"]) > 0 &&
        eventData["cooldown minutes"] > 0)
    {
        ExpectTrue(Player->getTravelEncounterCooldowns()[
            eventData["cooldown key"]] > getService("environment")->
                worldMinute(),
            "Committed journey persists its event cooldown");
    }
    Selector->setJourneyId(JourneyId);
    Selector->setJourneyEventData(eventData);
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void EventDataSetterEnforcesCombatEventRouteEligibility()
{
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    mapping pirates = ([
        "type": "pirates",
        "damage": 0,
        "loot": 0,
        "bribe cost": 100
    ]);
    mapping bandits = ([
        "type": "bandits",
        "damage": 0,
        "loot": 0,
        "bribe cost": 100
    ]);

    Selector->setRouteInfo(([ "type": "overland" ]));
    ExpectFalse(Selector->setJourneyEventData(pirates),
        "Pirates must not be accepted for an overland route");
    ExpectTrue(Selector->setJourneyEventData(bandits),
        "Bandits are valid on overland routes");
    Selector->setRouteInfo(([
        "type": "overland",
        "combat events configured": 1,
        "pirates present": 0,
        "bandits present": 0
    ]));
    ExpectFalse(Selector->setJourneyEventData(bandits),
        "A route without bandit presence must reject a bandit event");
    Selector->setRouteInfo(([
        "type": "overland",
        "combat events configured": 1,
        "pirates present": 0,
        "bandits present": 1
    ]));
    ExpectTrue(Selector->setJourneyEventData(bandits),
        "A route with bandit presence may select a bandit event");

    Selector->setRouteInfo(([ "type": "river" ]));
    ExpectTrue(Selector->setJourneyEventData(bandits),
        "Bandits are valid on river routes");

    Selector->setRouteInfo(([ "type": "maritime" ]));
    ExpectTrue(Selector->setJourneyEventData(pirates),
        "Pirates are valid on maritime routes");
    ExpectFalse(Selector->setJourneyEventData(bandits),
        "Bandits must not be accepted for a maritime route");
}

/////////////////////////////////////////////////////////////////////////////
void EncounterCatalogSelectsOnlyHostileConfiguredFactionPatrols()
{
    string factionPath = "/lib/modules/factions/portAuthorities.c";
    object patrolPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    patrolPlayer->Name(sprintf("patroltest%d", random(1000000000)));
    patrolPlayer->initializeTrader();
    mapping routeInfo = ([
        "type": "maritime",
        "days": 6,
        "danger": 40,
        "combat events configured": 1,
        "pirates present": 1,
        "bandits present": 0,
        "faction patrol": factionPath
    ]);
    patrolPlayer->setTravelEncounterCooldowns(([]));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    Selector->setVehicle(Wagon);
    Selector->setEncounterUser(patrolPlayer);
    Selector->setRouteInfo(routeInfo);
    Selector->setEventTypeForTesting("faction patrol");
    mapping eventData = Selector->getJourneyEventData();
    ExpectEq("none", eventData["type"],
        "Neutral faction standing does not create an attacking patrol");

    patrolPlayer->updateFactionDisposition(factionPath, 5, 1);
    patrolPlayer->setTravelEncounterCooldowns(([]));
    Selector->setEventTypeForTesting("faction patrol");
    eventData = Selector->getJourneyEventData();
    ExpectEq("pirates", eventData["type"],
        "A maritime faction patrol uses the route's tactical rules");
    ExpectEq("faction patrol", eventData["provider"]);
    ExpectEq(factionPath, eventData["faction path"]);
    ExpectEq(factionPath, eventData["opponent provider"]);
    ExpectEq("hostile", eventData["faction disposition"]);
    ExpectTrue(getService("travel")->validTravelEventForUser(patrolPlayer,
        routeInfo, eventData));

    int currentMinute = getService("environment")->worldMinute();
    string cooldownKey = "travel-event:faction:" + factionPath;
    patrolPlayer->setTravelEncounterCooldowns(
        ([ cooldownKey: currentMinute + 60 ]));
    Selector->setEventTypeForTesting("faction patrol");
    eventData = Selector->getJourneyEventData();
    ExpectEq("none", eventData["type"],
        "An active faction cooldown prevents an immediate repeat patrol");
    destruct(Selector);
    Selector = 0;
    destruct(patrolPlayer);
}

/////////////////////////////////////////////////////////////////////////////
void EncounterCatalogPreservesConfiguredWeightsWithoutCombatPresence()
{
    Player->setTravelEncounterCooldowns(([]));
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    Selector->setVehicle(Wagon);
    Selector->setEncounterUser(Player);
    Selector->setRouteInfo(([
        "type": "maritime",
        "danger": 20,
        "combat events configured": 1,
        "pirates present": 0,
        "bandits present": 0
    ]));
    Selector->setEncounterRollsForTesting((["event selection": 0]));

    mapping eventData = Selector->getJourneyEventData();
    ExpectEq("storm", eventData["type"],
        "Removing pirate presence redistributes its encounter weight");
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

    ControlPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    ControlPlayer->Name(sprintf("eventcontrol%d%d", time(),
        random(1000000000)));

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
    if (objectp(ControlPlayer))
    {
        destruct(ControlPlayer);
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
    ]), "bandits");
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
    ]), "bandits");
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
    ]), "bandits");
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
    ]), "bandits");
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
void VehicleCombatBranchesAreLearnableAndConsumedByMatchingEncounters()
{
    ExpectTrue(learnAllVehicleCombatResearch(),
        "Every combat node should be learned through its declared tree");
}

/////////////////////////////////////////////////////////////////////////////
void EngagementRequiresAndPersistsEveryCombatRound()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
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
        JourneyId, "bandits", firstRound["order"], firstRound),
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
    ]), "bandits");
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
void SurrenderOffersOnlyCargoOutsideActiveContractReservations()
{
    Wagon->removeCargo("grain", 3);
    string *grainItems =
        getService("trading")->getItemListForType("grain");
    ExpectTrue(sizeof(grainItems) > 0,
        "The grain contract must have a valid cargo blueprint");
    string grainItem = sizeof(grainItems) ? grainItems[0] : "grain";
    if (sizeof(grainItems))
    {
        Wagon->addCargo(grainItem, 2);
    }
    Wagon->addCargo("unreserved cargo", 2);
    Player->acceptContract("surrender-grain", ([
        "item type": "grain",
        "quantity": 2,
        "delivered": 0
    ]));
    ExpectTrue(Player->assignVehicleToTradeRun("surrender-grain", Wagon));

    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string surrenderOption = findOptionByText("Surrender 1 unit");
    ExpectTrue(surrenderOption != "0",
        "Surrender is offered when permitted cargo is available");
    if (surrenderOption != "0")
    {
        command(surrenderOption, Player);
    }

    mapping journey = getService("travel")->getPendingJourney(Player);
    mapping result = journey["encounter result"];
    ExpectEq("surrender", result["order"]);
    ExpectEq("unreserved cargo", result["cargo item"]);
    ExpectEq(1, result["cargo lost"]);
    ExpectEq(2, Wagon->getCargoQuantity(grainItem),
        "Cargo reserved for the assigned contract is protected");
    ExpectEq(1, Wagon->getCargoQuantity("unreserved cargo"),
        "Surrender removes exactly one unit of permitted cargo");
    ExpectSubStringMatch("surrender one unit of unreserved cargo",
        implode(Player->caughtMessages(), "\n"));
    ExpectEq(1, journey["continues"],
        "Surrender ends the encounter but allows the journey to continue");
}

/////////////////////////////////////////////////////////////////////////////
void SurrenderIsHiddenWhenAllCargoIsContractReserved()
{
    Wagon->removeCargo("grain", 3);
    string *grainItems =
        getService("trading")->getItemListForType("grain");
    ExpectTrue(sizeof(grainItems) > 0);
    string grainItem = sizeof(grainItems) ? grainItems[0] : "grain";
    if (sizeof(grainItems))
    {
        Wagon->addCargo(grainItem, 2);
    }
    Player->acceptContract("surrender-grain-only", ([
        "item type": "grain",
        "quantity": 2,
        "delivered": 0
    ]));
    Player->assignVehicleToTradeRun("surrender-grain-only", Wagon);

    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    ExpectEq("0", findOptionByText("Surrender 1 unit"),
        "Reserved cargo is never offered as surrender tribute");
    mapping journey = getService("travel")->getPendingJourney(Player);
    int currentCargo = Wagon->getCargoQuantity(grainItem);
    int enemyStrength = 3 + journey["route info"]["danger"] / 40;
    mapping reservedCargoSurrender = ([
        "order": "surrender",
        "round": 1,
        "rolls": ([ "cargo lost": 1 ]),
        "damage": 0,
        "structure after": Wagon->getCurrentStructure(),
        "cargo item": grainItem,
        "cargo after": currentCargo - 1,
        "cargo lost": 1,
        "continues": 1,
        "outcome": "surrendered",
        "enemy strength before": enemyStrength,
        "enemy strength after": enemyStrength,
        "loot": 0
    ]);
    ExpectEq(0, getService("travel")->commitJourneyEncounterResult(Player,
        JourneyId, "bandits", "surrender", reservedCargoSurrender),
        "The persisted resolver must also reject reserved cargo loss");
    ExpectEq(currentCargo, Wagon->getCargoQuantity(grainItem));
}

/////////////////////////////////////////////////////////////////////////////
void SurrenderPreservesCargoReservedByTheJourneyHaulingOrder()
{
    mapping routeInfo = ([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]);
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    Selector->setVehicle(Wagon);
    Selector->setEncounterUser(Player);
    Selector->setRouteInfo(routeInfo);
    Selector->setDestination("Hillgarath");
    Selector->setEventTypeForTesting("bandits");
    JourneyId = sprintf("haul-surrender-%d-%d", time(),
        random(1000000000));
    mapping eventData = Selector->getJourneyEventData();
    Player->setCurrentLocation("eledhel");
    ExpectEq(1, getService("travel")->beginHaulingJourney(Player, JourneyId,
        "eledhel", "Hillgarath", routeInfo, 0, Wagon, eventData, ([
            "item": "grain",
            "max batch": 2,
            "reserve floor": 1,
            "minimum sell price": 0,
            "allow partial fill": 0,
            "failure policy": "pause"
        ])));
    Selector->setJourneyId(JourneyId);
    Selector->setJourneyEventData(eventData);
    move_object(Selector, Player);
    Selector->registerEvent(this_object());

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    command(findOptionByText("Surrender 1 unit"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(2, journey["hauling order"]["quantity"]);
    ExpectEq("grain", journey["encounter result"]["cargo item"]);
    ExpectEq(1, journey["encounter result"]["cargo lost"]);
    ExpectEq(2, Wagon->getCargoQuantity("grain"),
        "The committed hauling quantity remains aboard after surrender");
}

/////////////////////////////////////////////////////////////////////////////
void StaleOrderDoesNotChangeTheVehicle()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "bandits");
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
        JourneyId, "bandits", "guard", result));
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
    ]), "bandits");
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
        JourneyId, "bandits", "plunder", invalidResult));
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
    ]), "bandits");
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
void NoneEventContinuesWithoutChangingVehicleOrCash()
{
    createEventSelector(([
        "type": "overland",
        "days": 3,
        "danger": 80
    ]), "none");
    int initialCash = Player->getCash();
    int initialStructure = Wagon->getCurrentStructure();
    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq("none", journey["event data"]["type"],
        "The selected no-incident event must be saved with the journey");

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    ExpectSubStringMatch("route is quiet",
        implode(Player->caughtMessages(), "\n"));
    ExpectEq(initialCash, Player->getCash(),
        "Displaying a quiet route must not change cash");
    ExpectEq(initialStructure, Wagon->getCurrentStructure(),
        "Displaying a quiet route must not damage the vehicle");

    string continueOption = findOptionByText("Continue Journey");
    command(continueOption, Player);
    ExpectSubStringMatch("arrive",
        implode(Player->caughtMessages(), "\n"));
    ExpectEq(initialCash, Player->getCash(),
        "A quiet route must not grant or deduct cash");
    ExpectEq(initialStructure, Wagon->getCurrentStructure(),
        "A quiet route must not damage the vehicle");
}

/////////////////////////////////////////////////////////////////////////////
void RouteWithoutCombatPresenceCannotRollACombatEvent()
{
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");
    Selector->setVehicle(Wagon);
    Selector->setRouteInfo(([
        "type": "overland",
        "days": 3,
        "danger": 80,
        "combat events configured": 1,
        "pirates present": 0,
        "bandits present": 0
    ]));

    mapping eventData = Selector->getJourneyEventData();
    ExpectFalse(member(({ "pirates", "bandits" }), eventData["type"]) >= 0,
        "Combat events require an explicitly present opponent");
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
