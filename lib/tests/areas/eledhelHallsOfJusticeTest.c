//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({
        "HallsOfJusticeConnectToTheSoutheastStreet",
        "JusticeResidentsHaveConversations",
        "HallsRegionRegistersPurposefulConnectedRooms",
        "PetitionBoardStartsTheBrokenWheelCase",
        "BrokenWheelResidentEventsRequireEvidence",
        "BrokenWheelRequiresEvidenceAndOffersFairResolutions",
        "SouthernCityRegionAndBoundariesAreRegistered",
        "EveryHallRoomLoads"
    }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

void HallsOfJusticeConnectToTheSoutheastStreet()
{
    object street = load_object("/areas/eledhel/southern-city/20x7.c");
    object hall = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c");
    object court = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x1.c");
    object records = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c");
    object petitioners = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c");
    object dining = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x1.c");
    object chambers = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x2.c");
    object study = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x2.c");
    object secondCourt = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x3.c");
    object judgesPassage = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x3.c");

    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x0.c",
        street->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/20x7.c",
        hall->getExitDirections()["default"]["north"]);
    ExpectTrue(street->isEnvironmentalElement("court house"));
    ExpectTrue(hall->isEnvironmentalElement("door"));
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x1.c",
        hall->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x0.c",
        hall->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/2x0.c",
        records->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x0.c",
        petitioners->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x2.c",
        court->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x1.c",
        court->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x2.c",
        chambers->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x2.c",
        study->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x3.c",
        chambers->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x2.c",
        secondCourt->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x3.c",
        study->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/1x2.c",
        judgesPassage->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x1.c",
        dining->getExitDirections()["default"]["west"]);
    Harvested += ({ street, hall });
}

void JusticeResidentsHaveConversations()
{
    string *rooms = ({
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x1.c",
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c"
    });
    string *residents = ({ "Melach", "Averin", "Ilyen", "Tobin" });
    string *topics = ({
        "judgment", "petitions", "acolytes", "the petition"
    });
    int index;

    for (index = 0; index < sizeof(rooms); index++)
    {
        object room = clone_object(rooms[index]);
        object resident = 0;

        move_object(Player, room);
        foreach (object inhabitant in all_inventory(room))
        {
            if (inhabitant != Player && inhabitant->id(residents[index]))
            {
                resident = inhabitant;
                Spawned += ({ inhabitant });
            }
        }

        ExpectTrue(objectp(resident), residents[index]);
        ExpectTrue(resident->hasTopic(topics[index]) > -1, residents[index]);
        Harvested += ({ room });
    }
}

void HallsRegionRegistersPurposefulConnectedRooms()
{
    object region = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/region.c");
    string *coordinates = ({
        "0x0", "0x1", "1x0", "1x1", "0x2", "1x2", "2x0", "2x1",
        "2x2", "2x3", "3x0", "3x1", "3x2", "3x3", "0x3", "1x3"
    });
    object street = load_object("/areas/eledhel/southern-city/20x7.c");

    ExpectTrue(objectp(region));
    ExpectEq(1, region->regionLevel());
    ExpectEq(16, sizeof(coordinates));
    foreach (string coordinate in coordinates)
    {
        ExpectTrue(objectp(region->getEnvironment(coordinate)), coordinate);
    }

    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/0x0.c",
        street->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/20x7.c",
        region->getEnvironment("0x0")->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/2x1.c",
        region->getEnvironment("2x0")->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/3x3.c",
        region->getEnvironment("2x3")->getExitDirections()["default"]["east"]);
    ExpectTrue(region->getEnvironment("2x1")->isEnvironmentalElement(
        "petition board"));
}

void PetitionBoardStartsTheBrokenWheelCase()
{
    string questPath =
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "broken-wheel.c";
    object room = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c");
    object petitioner = 0;
    object events = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "resident-events.c");

    move_object(Player, room);
    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant != Player && inhabitant->id("Tobin"))
        {
            petitioner = inhabitant;
            Spawned += ({ inhabitant });
        }
    }

    ExpectTrue(objectp(petitioner));
    ExpectTrue(petitioner->hasTopic("the petition") > -1);
    ExpectTrue(events->receiveEvent(petitioner, "beginBrokenWheel", Player));
    ExpectEq("started", Player->questState(questPath));
    Harvested += ({ room });
}

void BrokenWheelRequiresEvidenceAndOffersFairResolutions()
{
    string questPath =
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "broken-wheel.c";
    object quest = load_object(questPath);
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    ExpectTrue(Player->beginQuest(questPath));
    ExpectFalse(quest->receiveEvent(Player, "inspectWheelwrightMark"));
    ExpectTrue(quest->receiveEvent(Player, "inspectBrokenWheel"));
    ExpectTrue(quest->receiveEvent(Player, "inspectWheelwrightMark"));
    ExpectEq("ready", Player->questState(questPath));
    ExpectTrue(quest->receiveEvent(Player, "orderRepairWithoutDamages"));
    ExpectEq("repair ordered", Player->questState(questPath));

    ExpectTrue(otherPlayer->beginQuest(questPath));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectBrokenWheel"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectWheelwrightMark"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "settleSharedCosts"));
    ExpectEq("shared costs", otherPlayer->questState(questPath));
    ExpectEq("repair ordered", Player->questState(questPath));
    destruct(otherPlayer);
}

void BrokenWheelResidentEventsRequireEvidence()
{
    string questPath =
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "broken-wheel.c";
    object events = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/quests/"
        "resident-events.c");
    object petitionerRoom = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c");
    object petitioner = 0;
    object shop = clone_object(
        "/areas/eledhel/southern-city/wainwright/0x1.c");
    object wainwright = 0;
    object hall = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c");
    object melach = 0;

    move_object(Player, petitionerRoom);
    foreach (object inhabitant in all_inventory(petitionerRoom))
    {
        if (inhabitant != Player && inhabitant->id("Tobin"))
        {
            petitioner = inhabitant;
            Spawned += ({ inhabitant });
        }
    }

    ExpectTrue(events->receiveEvent(petitioner, "beginBrokenWheel", Player));
    ExpectEq("started", Player->questState(questPath));
    ExpectFalse(events->receiveEvent(
        petitioner, "inspectWheelwrightMark", Player));
    ExpectTrue(events->receiveEvent(
        petitioner, "inspectBrokenWheel", Player));
    ExpectEq("wheel inspected", Player->questState(questPath));

    move_object(Player, shop);
    foreach (object inhabitant in all_inventory(shop))
    {
        if (inhabitant != Player && inhabitant->id("Halwen"))
        {
            wainwright = inhabitant;
            Spawned += ({ inhabitant });
        }
    }

    ExpectTrue(events->receiveEvent(
        wainwright, "inspectWheelwrightMark", Player));
    ExpectEq("ready", Player->questState(questPath));

    move_object(Player, hall);
    foreach (object inhabitant in all_inventory(hall))
    {
        if (inhabitant != Player && inhabitant->id("Melach"))
        {
            melach = inhabitant;
            Spawned += ({ inhabitant });
        }
    }

    ExpectTrue(events->receiveEvent(
        melach, "orderRepairWithoutDamages", Player));
    ExpectEq("repair ordered", Player->questState(questPath));
    Harvested += ({ petitionerRoom, shop, hall });
}

void SouthernCityRegionAndBoundariesAreRegistered()
{
    object region = load_object(
        "/areas/eledhel/southern-city/southern-city.c");
    object shop = load_object("/areas/eledhel/southern-city/16x9.c");
    object street = load_object("/areas/eledhel/southern-city/17x9.c");
    object hall = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c");
    object justice = load_object(
        "/areas/eledhel/under-city/justice-branch/20x2.c");
    object undercroft = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/3x3.c");

    ExpectEq(2, region->regionLevel());
    ExpectEq("south", region->entryDirection());
    ExpectEq("/areas/eledhel/southern-rural/3x9.c",
        region->entryPoint());
    ExpectEq("/areas/eledhel/southern-city/17x9.c",
        shop->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/16x9.c",
        street->getExitDirections()["default"]["west"]);
    ExpectFalse(member(region->getEnvironment("1x9")->
        getExitDirections()["default"], "north"));
    ExpectFalse(member(region->getEnvironment("6x9")->
        getExitDirections()["default"], "north"));
    ExpectFalse(member(region->getEnvironment("9x9")->
        getExitDirections()["default"], "north"));
    ExpectFalse(undercroft->getExitDirections()["default"]["up"]);
    ExpectTrue(undercroft->isEnvironmentalElement("flood grille"));
    ExpectEq("/areas/eledhel/under-city/southern-drains/12x4.c",
        undercroft->getExitDirections()["default"]["down"]);

    move_object(Player, hall);
    ExpectFalse(hall->moveToIsAllowed(Player, justice));
    Harvested += ({ region, shop, street, hall, justice, undercroft });
}

void EveryHallRoomLoads()
{
    string *rooms = ({
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/0x1.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x1.c",
        "/areas/eledhel/southern-city/halls-of-justice/0x2.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x2.c",
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/2x1.c",
        "/areas/eledhel/southern-city/halls-of-justice/2x2.c",
        "/areas/eledhel/southern-city/halls-of-justice/2x3.c",
        "/areas/eledhel/southern-city/halls-of-justice/3x0.c",
        "/areas/eledhel/southern-city/halls-of-justice/3x1.c",
        "/areas/eledhel/southern-city/halls-of-justice/3x2.c",
        "/areas/eledhel/southern-city/halls-of-justice/3x3.c",
        "/areas/eledhel/southern-city/halls-of-justice/0x3.c",
        "/areas/eledhel/southern-city/halls-of-justice/1x3.c"
    });

    foreach (string roomPath in rooms)
    {
        ExpectTrue(objectp(load_object(roomPath)), roomPath);
    }
}
