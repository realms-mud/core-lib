//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/environment/eledhelCountrysideTest.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

/////////////////////////////////////////////////////////////////////////////
void RunSelectedTests()
{
    runSelectedTests(({
        "ArgalenKeepHasAccessibleGatedEntry",
        "ArgalenFarmsteadHasATenantAndWorkingFeatures",
        "ArgalenVillageResidentsHaveWorkingConversations",
        "ArgalenPatrolWoodsConnectsTheOpeningRoute",
        "ArgalenPatrolCoastConnectsTheSouthernRoad",
        "BuildingInteriorsHaveReciprocalDoorsAndLighting",
        "ArgalenKeepLibraryContainsEledhelHistory",
        "ArgalenVillageShopsHaveReciprocalPlankDoors",
        "ArgalenKeepHouseholdAndRavenQuestArePlayable",
        "ArgalenDataFixesPreserveTheExistingFootprints",
        "ArgalenKeepIsReachedThroughAuthoredMovement",
        "HoldingProjectionUsesAuthoredEntryAndReturnExits",
        "LockedAuthoredDoorBlocksDomainProjectionRedirect",
        "LockedAuthoredDoorBlocksProjectedDomainSegment"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void LockedAuthoredDoorBlocksProjectedDomainSegment()
{
    string targetPath =
        "/areas/argalen-keep/keep-interior/5x6.c";
    Player->addPlayerHolding("argalen keep");
    object region = Player->getDomainRegion("argalen keep");
    object room = clone_object(
        "/lib/tests/support/environment/lockedDomainRoom.c");

    room->configureAuthoredDomainSegment(region, 4, 6,
        room->getExitDirections(), ([ targetPath: "5x6" ]),
        region->domainProjectionOwner());
    move_object(Player, room);
    command("east", Player);

    ExpectEq(room, environment(Player),
        "A locked door remains effective after its authored exit is "
        "remapped to a domain-region coordinate");

    move_object(Player, load_object(
        "/areas/argalen-keep/surrounding/12x8.c"));
    destruct(room);
    Player->removePlayerHolding("argalen keep");
}

/////////////////////////////////////////////////////////////////////////////
void LockedAuthoredDoorBlocksDomainProjectionRedirect()
{
    object gate = clone_object(
        "/lib/tests/support/environment/lockedDomainEntry.c");
    Player->addPlayerHolding("argalen keep");
    move_object(Player, gate);

    command("north", Player);

    ExpectEq(gate, environment(Player),
        "A locked authored door must block movement before the holding "
        "projection redirect");

    move_object(Player, load_object(
        "/areas/argalen-keep/surrounding/12x7.c"));
    destruct(gate);
}

/////////////////////////////////////////////////////////////////////////////
void HoldingProjectionUsesAuthoredEntryAndReturnExits()
{
    string location = "argalen keep";
    string exterior = "/areas/argalen-keep/surrounding/12x8.c";
    object secondOwner =
        clone_object("/lib/tests/support/services/mockPlayer.c");

    Player->addPlayerHolding(location);
    Player->move("/areas/argalen-keep/surrounding/12x7.c");
    secondOwner->Name("alice");
    secondOwner->addCommands();
    secondOwner->colorConfiguration("none");
    secondOwner->charsetConfiguration("ascii");
    secondOwner->addPlayerHolding(location);
    secondOwner->move("/areas/argalen-keep/surrounding/12x7.c");

    command("north", Player);
    command("north", secondOwner);
    ExpectEq(exterior, program_name(environment(Player)));
    ExpectEq(exterior, program_name(environment(secondOwner)));

    command("north", Player);
    object firstEntry = environment(Player);
    object firstRegion = Player->getDomainRegion(location);
    ExpectEq("/lib/environment/domainRegion.c",
        program_name(firstRegion));
    ExpectFalse(member(inherit_list(firstRegion),
        "/lib/environment/modules/regions/generate-region.c") >= 0,
        "Domain projections do not inherit procedural region generation");
    ExpectEq(firstRegion->getEnvironment("5x0"), firstEntry,
        "The authored gate exit enters the owner's projected entry room");

    command("north", secondOwner);
    object secondEntry = environment(secondOwner);
    object secondRegion = secondOwner->getDomainRegion(location);
    ExpectEq(secondRegion->getEnvironment("5x0"), secondEntry);
    ExpectTrue(firstRegion != secondRegion);
    ExpectTrue(firstEntry != secondEntry);
    object firstStateMachine = firstEntry->stateMachine();
    object secondStateMachine = secondEntry->stateMachine();
    ExpectTrue(objectp(firstStateMachine));
    ExpectTrue(objectp(secondStateMachine));
    ExpectTrue(firstStateMachine != secondStateMachine);
    ExpectEq(firstEntry, environment(Player),
        "Entering the second owner's holding does not move the first");

    command("out", Player);
    ExpectEq(exterior, program_name(environment(Player)),
        "The projected room returns through its out exit");
    ExpectEq(secondEntry, environment(secondOwner));

    command("out", secondOwner);
    ExpectEq(exterior, program_name(environment(secondOwner)));
    destruct(secondOwner);
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenKeepIsReachedThroughAuthoredMovement()
{
    object service = getService("domain");
    string location = "argalen keep";
    string questPath =
        "/areas/argalen-keep/state-machine/argalen-keep-quest.c";

    ExpectTrue(mappingp(service->getPlayerHolding(Player, location)),
        "Argalen Keep uses its domain definition before the fall");

    ExpectTrue(Player->beginQuest(questPath));
    ExpectTrue(member(Player->getPlayerHoldingLocations(), location) >= 0);
    ExpectEq("peaceful", Player->questState(questPath));
    object quest = getService("quests")->questObject(questPath);
    Player.colorConfiguration("none");
    mapping holding = service->getPlayerHolding(Player, location);
    object gate = load_object(holding["entry point"]);
    move_object(Player, gate);

    command("north", Player);
    ExpectEq("/areas/argalen-keep/keep-interior/5x0.c",
        program_name(environment(Player)));
    ExpectEq("peaceful", environment(Player)->currentState());

    ExpectTrue(quest->receiveEvent(Player, "startPatrol"));
    ExpectEq("on patrol", Player->questState(questPath));
    ExpectEq("peaceful", environment(Player)->currentState());
    ExpectTrue(quest->receiveEvent(Player, "returnToKeep"));
    ExpectEq("returning", Player->questState(questPath));
    ExpectEq("peaceful", environment(Player)->currentState());
    ExpectTrue(quest->receiveEvent(Player, "keepRavaged"));
    ExpectEq("ravaged", Player->questState(questPath));
    ExpectEq("peaceful", environment(Player)->currentState());

    ExpectTrue(mappingp(holding),
        "The same domain remains available after the Keep falls");
    ExpectEq("Argalen Keep", holding["name"]);
    ExpectEq("castle", holding["type"]);
    ExpectEq("/areas/argalen-keep/surrounding/12x8.c",
        holding["entry point"]);

    command("south", Player);
    ExpectEq(gate, environment(Player));
    ExpectTrue(Player->removePlayerHolding(location));
}

void ArgalenKeepHouseholdAndRavenQuestArePlayable()
{
    mapping residentsByRoom = ([
        "/areas/argalen-keep/keep-interior/3x5.c":"Alana Argalen",
        "/areas/argalen-keep/keep-interior/4x6.c":"Lady Ysmay Argalen",
        "/areas/argalen-keep/keep-interior/7x5.c":"Elena Argalen"
    ]);
    object *rooms = ({});

    foreach (string path, string name in residentsByRoom)
    {
        object room = clone_object(path);
        rooms += ({ room });
        move_object(Player, room);
        int found = 0;
        foreach (object resident in all_inventory(room))
        {
            if (resident != Player &&
                function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc() && resident->id(name))
            {
                found++;
                Spawned += ({ resident });
            }
        }
        ExpectEq(1, found, path);
    }

    object ravenRoom = clone_object(
        "/areas/argalen-keep/keep-interior/3x5.c");
    rooms += ({ ravenRoom });
    move_object(Player, ravenRoom);
    object alana = 0;
    foreach (object resident in all_inventory(ravenRoom))
    {
        if (resident != Player && resident->id("Alana Argalen"))
        {
            alana = resident;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(objectp(alana));
    if (objectp(alana))
    {
        ExpectTrue(alana->isRealizationOfNpc());
        ExpectEq(1, load_object(
            "/areas/argalen-keep/quests/resident-events.c")->receiveEvent(
                alana, "beginRavenMissing", Player));
    }

    string questPath = "/areas/argalen-keep/quests/raven-is-missing.c";
    object quest = load_object(questPath);
    ExpectEq("started", Player->questState(questPath));
    ExpectTrue(quest->receiveEvent(Player, "findRaven"));
    ExpectEq("raven found", Player->questState(questPath));
    ExpectTrue(quest->receiveEvent(Player, "askHalgaladh"));
    ExpectEq("recarve asked", Player->questState(questPath));
    ExpectTrue(Player->questIsCompleted(questPath));
    ExpectTrue(load_object(
        "/areas/argalen-keep/keep-interior/6x1.c")->
            isEnvironmentalElement("pet bed"));
    foreach (object roomToDestruct in rooms)
    {
        destruct(roomToDestruct);
    }
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenDataFixesPreserveTheExistingFootprints()
{
    object keep = load_object(
        "/areas/argalen-keep/keep-interior/region.c");
    object surroundings = load_object(
        "/areas/argalen-keep/surrounding/region.c");
    object lord = clone_object(
        "/areas/argalen-keep/characters/lord-argalen/lord-argalen.c");

    int keepRooms = 0;
    int surroundingRooms = 0;
    for (int x = 0; x < keep->xDimension(); x++)
    {
        for (int y = 0; y < keep->yDimension(); y++)
        {
            mapping cell = keep->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                keepRooms++;
            }
        }
    }
    for (int x = 0; x < surroundings->xDimension(); x++)
    {
        for (int y = 0; y < surroundings->yDimension(); y++)
        {
            mapping cell = surroundings->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                surroundingRooms++;
            }
        }
    }
    ExpectEq(29, keepRooms);
    ExpectEq(27, surroundingRooms);
    ExpectEq(1, surroundings->regionLevel());
    ExpectEq("maegenstryd", lord->Race());
    ExpectTrue(lord->isTraitOf(
        "/lib/instances/traits/background/human/eledhelean/noble/argalen.c"));

    object market = load_object(
        "/areas/argalen-keep/surrounding/market/0x0.c");
    object dispensary = load_object(
        "/areas/argalen-keep/surrounding/13x6.c");
    ExpectTrue(dispensary->isEnvironmentalElement("herb drying rack"));
    ExpectEq("/areas/argalen-keep/surrounding/13x6.c",
        load_object("/areas/argalen-keep/surrounding/13x5.c")->
            getExitDirections()["default"]["east"]);
    ExpectEq("/areas/argalen-keep/surrounding/13x5.c",
        dispensary->getExitDirections()["default"]["west"]);
    ExpectTrue(market->isEnvironmentalElement("counter"));

    destruct(lord);
}
