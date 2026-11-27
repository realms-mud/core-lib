//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string QuestPath =
    "/areas/eledhel/southern-city/church-of-ilyrth/quests/"
    "cistern-morning-measure.c";

void Init()
{
    selectTestMethods(({
        "ChurchAndCisternConnectToTheCityAndPublicDrains",
        "CisternMeasureRequiresAnObservedGaugeReading"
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

private object findResident(object room, string name)
{
    object found = 0;

    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant != Player && inhabitant->id(name))
        {
            found = inhabitant;
        }
    }

    return found;
}

void ChurchAndCisternConnectToTheCityAndPublicDrains()
{
    object church = load_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/church-of-ilyrth.c");
    object nave = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/0x3.c");
    object bellTower = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/0x2.c");
    object hospice = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
    object street = clone_object("/areas/eledhel/southern-city/12x5.c");
    object namingWall = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/1x2.c");
    object cistern = load_object(
        "/areas/eledhel/under-city/southern-cistern/region.c");
    object stair = cistern->getEnvironment("0x2");
    object gauge = cistern->getEnvironment("0x1");
    object spill = cistern->getEnvironment("0x0");
    object drains = load_object(
        "/areas/eledhel/under-city/southern-drains/12x6.c");
    object oldStreet = clone_object("/areas/eledhel/southern-city/5x2.c");
    object ca = findResident(hospice, "Sister Caelwen");
    object sileth = findResident(nave, "Sileth");

    ExpectEq(1, church->regionLevel());
    ExpectTrue(objectp(church->getEnvironment("0x3")), "Church nave exists");
    ExpectTrue(objectp(church->getEnvironment("0x2")),
        "Church bell tower exists");
    ExpectTrue(objectp(church->getEnvironment("1x2")),
        "Church naming wall exists");
    ExpectTrue(objectp(church->getEnvironment("1x3")),
        "Church hospice exists");
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/0x3.c",
        street->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/12x5.c",
        nave->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/0x2.c",
        nave->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/1x3.c",
        nave->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/0x3.c",
        bellTower->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/0x2.c",
        namingWall->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/1x3.c",
        namingWall->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/under-city/southern-cistern/0x2.c",
        hospice->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/southern-city/church-of-ilyrth/1x3.c",
        stair->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/under-city/southern-cistern/0x1.c",
        stair->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/under-city/southern-cistern/0x0.c",
        gauge->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/under-city/southern-cistern/0x1.c",
        spill->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/12x6.c",
        spill->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/under-city/southern-cistern/0x0.c",
        drains->getExitDirections()["default"]["west"]);
    ExpectEq("ruined interior north-south hallway east-west entry",
        drains->decoratorType(0));
    ExpectTrue(objectp(ca), "Sister Caelwen is in the hospice");
    ExpectTrue(ca->hasTopic("cistern reading") > -1,
        "Caelwen offers the cistern reading");
    ExpectTrue(objectp(sileth), "Sileth is in the nave");
    ExpectTrue(sileth->hasTopic("harbor lamps") > -1,
        "Sileth discusses harbor lamps");
    ExpectTrue(nave->isEnvironmentalElement("water altar"),
        "Nave has its water altar");
    ExpectTrue(bellTower->isEnvironmentalElement("cracked sea-bell"),
        "Bell tower has its bell");
    ExpectTrue(namingWall->isEnvironmentalElement("names"),
        "Naming wall is present");
    ExpectFalse(objectp(findResident(oldStreet, "Sileth")),
        "Sileth was removed from his old street");
    Harvested += ({
        church, nave, bellTower, hospice, namingWall, cistern, drains,
        oldStreet, street
    });
    Spawned += ({ ca, sileth });
}

void CisternMeasureRequiresAnObservedGaugeReading()
{
    object hospice = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
    object gauge = clone_object(
        "/areas/eledhel/under-city/southern-cistern/0x1.c");
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object events = load_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/quests/"
        "resident-events.c");
    object ca = findResident(hospice, "Sister Caelwen");

    ExpectTrue(objectp(ca));
    set_this_player(Player);
    move_object(Player, hospice);
    ExpectTrue(events->receiveEvent(ca, "beginCisternMeasure", Player));
    ExpectEq("started", Player->questState(QuestPath));
    ExpectTrue(events->receiveEvent(ca, "fileCisternMeasure", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, gauge);
    command("investigate cistern gauge", Player);
    ExpectEq("ready", Player->questState(QuestPath));
    move_object(Player, hospice);
    ExpectTrue(events->receiveEvent(ca, "fileCisternMeasure", Player));
    ExpectEq("reading filed", Player->questState(QuestPath));

    ExpectTrue(otherPlayer->beginQuest(QuestPath));
    ExpectEq("started", otherPlayer->questState(QuestPath));
    ExpectEq("reading filed", Player->questState(QuestPath));
    ExpectTrue(gauge->isEnvironmentalElement("cistern gauge"));
    ExpectFalse(member(gauge->getExitDirections()["default"], "down"));
    destruct(otherPlayer);
    Harvested += ({ hospice, gauge });
    Spawned += ({ ca });
}
