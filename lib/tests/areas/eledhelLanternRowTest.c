//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string QuestPath =
    "/areas/eledhel/southern-city/quests/pier-three-lamp.c";

void Init()
{
    selectTestMethods(({
        "LanternRowResidentsLawBoardAndRoofRouteArePlaced",
        "PierLampChoicesRequireObservationAndStayPlayerSpecific"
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

void LanternRowResidentsLawBoardAndRoofRouteArePlaced()
{
    object boardRoom = clone_object("/areas/eledhel/southern-city/16x3.c");
    object watchRoom = clone_object("/areas/eledhel/southern-city/16x2.c");
    object row = clone_object("/areas/eledhel/southern-city/18x2.c");
    object bench = clone_object("/areas/eledhel/southern-city/17x5.c");
    object oldIrielleRoom =
        clone_object("/areas/eledhel/southern-city/2x1.c");
    object oldTarenRoom =
        clone_object("/areas/eledhel/southern-city/5x5.c");
    object roofRegion = load_object(
        "/areas/eledhel/southern-city/lantern-row-roofs/region.c");
    object roofEntry = roofRegion->getEnvironment("0x0");
    object roofEast = roofRegion->getEnvironment("1x0");
    object roofSouth = roofRegion->getEnvironment("0x1");
    object roofCorner = roofRegion->getEnvironment("1x1");
    object irielle = findResident(row, "Irielle");
    object taren = findResident(bench, "Taren");
    object fethil = findResident(watchRoom, "Fethil");

    ExpectTrue(boardRoom->isEnvironmentalElement("lamp board"),
        "Law board is on its street");
    ExpectTrue(row->isEnvironmentalElement("lamplighter's ladder"),
        "Ladder is on Lantern Row");
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/0x0.c",
        row->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/southern-city/18x2.c",
        roofEntry->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/1x0.c",
        roofEntry->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/0x1.c",
        roofEntry->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/0x0.c",
        roofEast->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/1x1.c",
        roofEast->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/0x1.c",
        roofCorner->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/southern-city/lantern-row-roofs/0x0.c",
        roofSouth->getExitDirections()["default"]["south"]);
    ExpectTrue(roofCorner->isEnvironmentalElement("roof slates"),
        "Roof corner has slates");
    ExpectTrue(objectp(irielle), "Irielle works on Lantern Row");
    ExpectTrue(irielle->hasTopic("pier three lamp") > -1,
        "Irielle has the lamp inquiry");
    ExpectTrue(objectp(taren), "Taren watches the quay");
    ExpectTrue(taren->hasTopic("old voyages") > -1,
        "Taren has his voyage topic");
    ExpectTrue(objectp(fethil), "Fethil guards the crossing");
    ExpectFalse(objectp(findResident(oldIrielleRoom, "Irielle")),
        "Irielle was removed from her old room");
    ExpectFalse(objectp(findResident(oldTarenRoom, "Taren")),
        "Taren was removed from his old room");

    Harvested += ({
        boardRoom, watchRoom, row, bench, oldIrielleRoom, oldTarenRoom,
        roofRegion
    });
    Spawned += ({ irielle, taren, fethil });
}

void PierLampChoicesRequireObservationAndStayPlayerSpecific()
{
    object events = load_object(
        "/areas/eledhel/southern-city/quests/pier-lamp-events.c");
    object quest = load_object(QuestPath);
    object row = clone_object("/areas/eledhel/southern-city/18x2.c");
    object pier = clone_object("/areas/eledhel/southern-city/24x4.c");
    object falerRoom = clone_object(
        "/areas/eledhel/southern-city/23x4.c");
    object churchRoom = clone_object(
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");
    object irielle = findResident(row, "Irielle");
    object faler = findResident(falerRoom, "Faler");
    object caelwen = findResident(churchRoom, "Sister Caelwen");
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    object secretPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    set_this_player(Player);
    move_object(Player, row);
    ExpectTrue(events->receiveEvent(irielle, "beginPierLampInquiry", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, falerRoom);
    ExpectTrue(events->receiveEvent(faler, "reportPierLamp", Player));
    ExpectEq("started", Player->questState(QuestPath));

    move_object(Player, pier);
    command("investigate pier three lamp", Player);
    ExpectEq("ready", Player->questState(QuestPath));
    move_object(Player, falerRoom);
    ExpectTrue(events->receiveEvent(faler, "reportPierLamp", Player));
    ExpectEq("lamp reported", Player->questState(QuestPath));

    ExpectTrue(otherPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(otherPlayer, "identifyTarenLamp"));
    move_object(otherPlayer, churchRoom);
    ExpectTrue(events->receiveEvent(caelwen,
        "makePierLampChurchLight", otherPlayer));
    ExpectEq("church lamp", otherPlayer->questState(QuestPath));

    ExpectTrue(secretPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(secretPlayer, "identifyTarenLamp"));
    move_object(secretPlayer, row);
    ExpectTrue(events->receiveEvent(irielle, "keepTarenSecret",
        secretPlayer));
    ExpectEq("secret kept", secretPlayer->questState(QuestPath));

    ExpectEq("lamp reported", Player->questState(QuestPath));
    ExpectEq("church lamp", otherPlayer->questState(QuestPath));
    ExpectEq("secret kept", secretPlayer->questState(QuestPath));
    ExpectTrue(pier->isEnvironmentalElement("pier three lamp"));
    ExpectTrue(faler->hasTopic("report pier lamp") > -1);
    ExpectTrue(caelwen->hasTopic("make pier lamp a church light") > -1);

    destruct(otherPlayer);
    destruct(secretPlayer);
    Harvested += ({ row, pier, falerRoom, churchRoom, quest });
    Spawned += ({ irielle, faler, caelwen });
}
