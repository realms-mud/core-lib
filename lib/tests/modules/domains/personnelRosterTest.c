//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "createWorker" });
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
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
}

/////////////////////////////////////////////////////////////////////////////
object createWorker()
{
    return Player.addHenchman("argalach castle", ([
        "name": "Mira",
        "gender": "female",
        "type": "architect",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
}

/////////////////////////////////////////////////////////////////////////////
void BasicTasksResearchIsRequiredForDutyAssignment()
{
    object worker = createWorker();
    string researchTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string tasksResearch =
        "/lib/instances/research/domains/tasks/basicTasks.c";
    object service = getService("domain");

    Player->removeResearchBySource("domains");
    ExpectFalse(service->assignHenchmanToDutyForPlayer(Player,
        worker->rosterId(), "domain duty", "argalach castle"));
    ExpectTrue(Player->addResearchTree(researchTree));
    ExpectTrue(Player->initiateResearch(tasksResearch));
    ExpectTrue(service->assignHenchmanToDutyForPlayer(Player,
        worker->rosterId(), "domain duty", "argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void DuplicateNamesHaveDistinctStableRosterIds()
{
    object first = createWorker();
    object second = createWorker();

    ExpectTrue(objectp(first));
    ExpectTrue(objectp(second));
    ExpectTrue(stringp(first->rosterId()));
    ExpectTrue(stringp(second->rosterId()));
    ExpectTrue(first->rosterId() != second->rosterId());
    mapping roster = Player->getHenchmenAtLocation("argalach castle");
    ExpectTrue(member(roster, first->rosterId()));
    ExpectTrue(member(roster, second->rosterId()));
    ExpectFalse(member(roster, "Mira"));
    ExpectEq(first, Player->getHenchmanById(first->rosterId()));
    ExpectEq(second, Player->getHenchmanById(second->rosterId()));
    ExpectFalse(Player->getHenchman("Mira", "argalach castle"));
    ExpectFalse(getService("domain")->removeHenchmanForPlayer(Player,
        "argalach castle", "Mira"));
    ExpectEq(2, sizeof(Player->getHenchmenAtLocation("argalach castle")));
}

/////////////////////////////////////////////////////////////////////////////
void WorkerCannotBeAssignedToConflictingDuties()
{
    object worker = createWorker();
    string rosterId = worker->rosterId();
    object service = getService("domain");

    ExpectTrue(service->assignHenchmanToDutyForPlayer(Player, rosterId,
        "pending project", "argalach castle:keep:1"));
    ExpectFalse(service->assignHenchmanToDutyForPlayer(Player, rosterId,
        "pending project", "argalach castle:tower:2"));
    ExpectFalse(service->assignHenchmanToDutyForPlayer(Player, rosterId,
        "vehicle crew", "vehicle:captain"));
    mapping assignment = worker->dutyAssignment();
    ExpectEq("argalach castle:keep:1", assignment["reference"]);
}

/////////////////////////////////////////////////////////////////////////////
void RemovalReleasesAssignmentWithoutRemovingSameNameWorker()
{
    object first = createWorker();
    object second = createWorker();
    string firstId = first->rosterId();
    string secondId = second->rosterId();

    ExpectTrue(getService("domain")->assignHenchmanToDutyForPlayer(Player,
        firstId,
        "pending project", "argalach castle:keep:1"));
    ExpectTrue(getService("domain")->removeHenchmanForPlayer(Player,
        "argalach castle", firstId));

    ExpectFalse(Player->getHenchmanById(firstId));
    ExpectFalse(first->dutyAssignment());
    ExpectEq(second, Player->getHenchmanById(secondId));
    ExpectEq(second, Player->getHenchman("Mira", "argalach castle"));
}
