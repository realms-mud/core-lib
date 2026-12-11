//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object Wagon;
object Restored;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "findOptionByText",
        "setupWagon",
        "setupHenchmen",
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
    Wagon = Player->addVehicle("wagon", "eledhel trading post");
    if (objectp(Wagon))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint =
            vehicleService->queryVehicleBlueprint("wagon");
        Wagon->initializeVehicle(blueprint);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupHenchmen()
{
    Player->addHenchman("eledhel trading post", ([
        "name": "Gareth",
        "type": "sailor",
        "persona": "swordsman",
        "level": 10,
        "activity": "idle"
    ]));

    Player->addHenchman("eledhel trading post", ([
        "name": "Marcus",
        "type": "marine",
        "persona": "man-at-arms",
        "level": 10,
        "activity": "idle"
    ]));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("crewtest");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->addCash(10000);

    setupHenchmen();
    setupWagon();

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/vehicleCrewSelector.c");
    Selector->setLocation("eledhel trading post");
    Selector->setVehicle(Wagon);
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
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
    if (objectp(Restored))
    {
        destruct(Restored);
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
void CrewMenuDisplaysViewAndReturn()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Assign Crew", message);
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void CrewMenuShowsCrewSlots()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("View Current Crew", message);
}

/////////////////////////////////////////////////////////////////////////////
void ReturnOptionExitsCrewMenu()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string exitOption = findOptionByText("Return to Vehicle Menu");
    command(exitOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void HenchmenAtLocationAreAvailable()
{
    mapping localHenchmen = Player->getHenchmenAtLocation("eledhel trading post");
    object gareth = Player->getHenchman("Gareth", "eledhel trading post");
    object marcus = Player->getHenchman("Marcus", "eledhel trading post");
    ExpectTrue(sizeof(localHenchmen) >= 2,
        "Should have at least 2 henchmen at eledhel trading post");
    ExpectTrue(member(localHenchmen, gareth->rosterId()),
        "Gareth should be at eledhel trading post");
    ExpectTrue(member(localHenchmen, marcus->rosterId()),
        "Marcus should be at eledhel trading post");
}

/////////////////////////////////////////////////////////////////////////////
void SetHenchmanActivityUpdatesState()
{
    mapping localHenchmen = Player->getHenchmenAtLocation("eledhel trading post");
    object gareth = Player->getHenchman("Gareth", "eledhel trading post");
    if (sizeof(localHenchmen) && objectp(gareth))
    {
        ExpectEq("idle", localHenchmen[gareth->rosterId()]->activity());
    }
}

/////////////////////////////////////////////////////////////////////////////
void CrewSlotCanHireAssignAndReleaseAWorker()
{
    int initialCash = Player->getCash();
    mapping initialHenchmen =
        Player->getHenchmenAtLocation("eledhel trading post");
    int initialCrew = sizeof(initialHenchmen);

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    string slotOption = findOptionByText("Manage Henchman Position");
    ExpectTrue(to_int(slotOption) > 0,
        "A vehicle crew slot should be selectable");
    command(slotOption, Player);

    string hireOption = findOptionByText("Hire Sailor");
    ExpectTrue(to_int(hireOption) > 0, "Hiring should be available");
    command(hireOption, Player);

    mapping localHenchmen =
        Player->getHenchmenAtLocation("eledhel trading post");
    object hiredWorker = 0;
    foreach (string workerId, object worker in localHenchmen)
    {
        if (objectp(worker) && worker->type() == "sailor" &&
            !member(initialHenchmen, workerId))
        {
            hiredWorker = worker;
        }
    }

    ExpectTrue(objectp(hiredWorker),
        "The hire action should create a valid sailor");
    ExpectEq(initialCrew + 1, sizeof(localHenchmen));
    ExpectEq(initialCash - 1000, Player->getCash());

    if (objectp(hiredWorker))
    {
        string assignOption = findOptionByText(
            "Assign " + hiredWorker->short());
        ExpectTrue(to_int(assignOption) > 0,
            "The hired sailor should be available for assignment");
        command(assignOption, Player);

        ExpectEq(hiredWorker->rosterId(),
            Wagon->getCrew()["henchman"]);
        ExpectEq("vehicle crew", hiredWorker->activity());

        string unassignOption = findOptionByText("Unassign");
        ExpectTrue(to_int(unassignOption) > 0,
            "The assigned sailor should be releasable");
        command(unassignOption, Player);
        ExpectFalse(member(Wagon->getCrew(), "henchman"));
        ExpectEq("idle", hiredWorker->activity());
    }
}

/////////////////////////////////////////////////////////////////////////////
void ViewCrewDisplaysCurrentAssignments()
{
    object worker =
        Player->getHenchman("Gareth", "eledhel trading post");
    object vehicleManagement = getService("vehicleManagement");

    ExpectTrue(vehicleManagement->assignCrewMember(Player, Wagon,
        "henchman", worker->rosterId(), "eledhel trading post"));

    resetPlayerMessages();
    Selector->initiateSelector(Player);
    string viewOption = findOptionByText("View Current Crew");
    command(viewOption, Player);

    ExpectSubStringMatch("Gareth",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidCrewHireDoesNotChangeCashOrRoster()
{
    int initialCash = Player->getCash();
    int initialCrew = sizeof(
        Player->getHenchmenAtLocation("eledhel trading post"));
    object vehicleManagement = getService("vehicleManagement");

    ExpectFalse(vehicleManagement->hireCrewMember(
        Player, "unowned location", "sailor", 1000));
    ExpectFalse(vehicleManagement->hireCrewMember(
        Player, "eledhel trading post", "sailor", -1000));
    ExpectEq(initialCash, Player->getCash());
    ExpectEq(initialCrew, sizeof(
        Player->getHenchmenAtLocation("eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void UnassignClearsUnavailableCrewReference()
{
    Wagon->assignHenchman("henchman", "retired-worker");

    ExpectTrue(getService("vehicleManagement")->unassignCrewMember(
        Player, Wagon, "henchman", "eledhel trading post"));
    ExpectFalse(member(Wagon->getCrew(), "henchman"));
}

/////////////////////////////////////////////////////////////////////////////
void SnapshotRemovesInvalidCrewWithoutLosingEligibleCrew()
{
    object coveredWagon =
        Player->addVehicle("covered wagon", "eledhel trading post");
    coveredWagon->initializeVehicle(coveredWagon->getBlueprint());
    object worker =
        Player->getHenchman("Gareth", "eledhel trading post");
    object vehicleManagement = getService("vehicleManagement");

    ExpectTrue(vehicleManagement->assignCrewMember(Player, coveredWagon,
        "henchman1", worker->rosterId(), "eledhel trading post"));
    coveredWagon->assignHenchman("henchman2", "missing-worker");
    mapping malformedCrew = coveredWagon->getCrew();
    malformedCrew["invalid-slot"] = 42;
    coveredWagon->set("crew", malformedCrew);

    mapping snapshot = Player->snapshotTraderForTest();
    mapping crew = coveredWagon->getCrew();

    ExpectTrue(mappingp(snapshot["trader"]),
        "A repaired crew snapshot should be saved");
    ExpectEq(worker->rosterId(), crew["henchman1"],
        "A valid crew assignment must remain assigned");
    ExpectFalse(member(crew, "henchman2"),
        "A missing worker reference must be cleared");
    ExpectFalse(member(crew, "invalid-slot"),
        "Malformed crew entries must be cleared");
    ExpectEq("vehicle crew", worker->activity(),
        "Valid crew must retain its duty");
}

/////////////////////////////////////////////////////////////////////////////
void DuplicateCrewReferencesKeepOnlyOneEligibleAssignment()
{
    object firstVehicle =
        Player->addVehicle("covered wagon", "eledhel trading post");
    object secondVehicle =
        Player->addVehicle("covered wagon", "eledhel trading post");
    firstVehicle->initializeVehicle(firstVehicle->getBlueprint());
    secondVehicle->initializeVehicle(secondVehicle->getBlueprint());
    object worker =
        Player->getHenchman("Gareth", "eledhel trading post");
    object vehicleManagement = getService("vehicleManagement");

    ExpectTrue(vehicleManagement->assignCrewMember(Player, firstVehicle,
        "henchman1", worker->rosterId(), "eledhel trading post"));
    secondVehicle->assignHenchman("henchman1", worker->rosterId());

    mapping snapshot = Player->snapshotTraderForTest();

    ExpectTrue(mappingp(snapshot["trader"]),
        "Duplicate references should be safely reconciled before saving");
    ExpectEq(worker->rosterId(),
        firstVehicle->getCrew()["henchman1"]);
    ExpectFalse(member(secondVehicle->getCrew(), "henchman1"));
    ExpectEq("vehicle crew", worker->activity(),
        "Removing the duplicate must not release the retained worker");
}

/////////////////////////////////////////////////////////////////////////////
void SnapshotClearsCrewWhoseWorkerHasAnotherDuty()
{
    object coveredWagon =
        Player->addVehicle("covered wagon", "eledhel trading post");
    coveredWagon->initializeVehicle(coveredWagon->getBlueprint());
    object worker =
        Player->getHenchman("Gareth", "eledhel trading post");
    object vehicleManagement = getService("vehicleManagement");

    ExpectTrue(vehicleManagement->assignCrewMember(Player, coveredWagon,
        "henchman1", worker->rosterId(), "eledhel trading post"));
    ExpectTrue(worker->releaseDuty("vehicle crew",
        "vehicle crew:" + worker->rosterId()));
    ExpectTrue(worker->assignDuty("general duties", "argalach castle"));

    mapping snapshot = Player->snapshotTraderForTest();
    mapping duty = worker->dutyAssignment();

    ExpectTrue(mappingp(snapshot["trader"]),
        "A stale crew reference should not block a valid save");
    ExpectFalse(member(coveredWagon->getCrew(), "henchman1"));
    ExpectEq("general duties", duty["duty"],
        "Reconciliation must not release a different duty");
    ExpectEq("argalach castle", duty["reference"]);
}

/////////////////////////////////////////////////////////////////////////////
void UnresolvedCrewObjectFailsWithoutDeletingTheReference()
{
    object coveredWagon =
        Player->addVehicle("covered wagon", "eledhel trading post");
    coveredWagon->initializeVehicle(coveredWagon->getBlueprint());
    coveredWagon->assignCrew("henchman1", this_object());

    mapping result = getService("vehicleManagement")->
        reconcileVehicleCrew(Player, ({ coveredWagon }));

    ExpectFalse(result["success"],
        "An unresolvable object reference must fail closed");
    ExpectTrue(sizeof(result["issues"]) > 0,
        "A failed reconciliation must explain the unresolved reference");
    ExpectTrue(coveredWagon->getCrew()["henchman1"] == this_object(),
        "A failed reconciliation must not discard the reference");
}

/////////////////////////////////////////////////////////////////////////////
void RestoreReconcilesStaleCrewAndPreservesValidAssignments()
{
    object coveredWagon =
        Player->addVehicle("covered wagon", "eledhel trading post");
    coveredWagon->initializeVehicle(coveredWagon->getBlueprint());
    object worker =
        Player->getHenchman("Gareth", "eledhel trading post");
    object vehicleManagement = getService("vehicleManagement");

    ExpectTrue(vehicleManagement->assignCrewMember(Player, coveredWagon,
        "henchman1", worker->rosterId(), "eledhel trading post"));
    mapping savedTrader = Player->snapshotTraderForTest();
    mapping savedDomains = Player->snapshotDomainsForTest();
    mapping vehicleRecord = savedTrader["trader"]["vehicles"][1];
    object savedVehicle = clone_object("/lib/items/vehicle.c");
    savedVehicle->set("all", vehicleRecord["item data"]);
    savedVehicle->assignHenchman("henchman2", "removed-before-restore");
    vehicleRecord["item data"] = savedVehicle->query("all");
    destruct(savedVehicle);

    Restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    Restored->addPlayerHolding("eledhel trading post");
    Restored->restoreDomainsForTest(savedDomains);
    Restored->restoreTraderForTest(savedTrader);

    object restoredWagon = Restored->getVehicles()[1];
    mapping restoredCrew = restoredWagon->getCrew();
    object restoredWorker = Restored->getHenchmanById(worker->rosterId());

    ExpectEq(worker->rosterId(), restoredCrew["henchman1"],
        "Restore must preserve eligible crew");
    ExpectFalse(member(restoredCrew, "henchman2"),
        "Restore must clear a missing crew reference");
    ExpectEq("vehicle crew", restoredWorker->activity());
}
