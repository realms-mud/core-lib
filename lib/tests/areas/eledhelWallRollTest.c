//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string QuestPath =
    "/areas/eledhel/central-city/quests/struck-from-the-roll.c";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "WallRollOfficeConnectsTheStreetAndItsRooms",
        "WallRollEvidenceIsRequiredBeforeAResolution"
    }));
}

private object findResident(object room, string residentName)
{
    object ret = 0;
    if (objectp(room) && stringp(residentName))
    {
        foreach (object resident in all_inventory(room))
        {
            if (resident != Player && resident->id(residentName))
            {
                ret = resident;
            }
        }
    }
    return ret;
}

void WallRollOfficeConnectsTheStreetAndItsRooms()
{
    object street = clone_object("/areas/eledhel/central-city/8x4.c");
    object lane = clone_object("/areas/eledhel/central-city/8x3.c");
    object foyer = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/0x0.c");
    object copyRoom = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/0x1.c");
    object archive = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/1x1.c");
    object deadLetters = clone_object(
        "/areas/eledhel/central-city/12x3.c");
    object registrar = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/1x2.c");

    ExpectEq("/areas/eledhel/central-city/wall-roll-office/0x0.c",
        street->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/central-city/8x4.c",
        lane->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/central-city/8x4.c",
        foyer->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/central-city/wall-roll-office/1x1.c",
        copyRoom->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/central-city/wall-roll-office/0x1.c",
        archive->getExitDirections()["default"]["west"]);
    ExpectTrue(copyRoom->isEnvironmentalElement("book shelf"));
    ExpectTrue(registrar->isEnvironmentalElement("ledger desk"));

    Harvested += ({
        street, lane, foyer, copyRoom, archive, deadLetters, registrar
    });
}

void WallRollEvidenceIsRequiredBeforeAResolution()
{
    object street = clone_object("/areas/eledhel/central-city/8x3.c");
    object copyRoom = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/0x1.c");
    object archive = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/1x1.c");
    object deadLetters = clone_object(
        "/areas/eledhel/central-city/12x3.c");
    object registrar = clone_object(
        "/areas/eledhel/central-city/wall-roll-office/1x2.c");
    object events = load_object(
        "/areas/eledhel/central-city/quests/resident-events.c");
    object quest = load_object(QuestPath);
    object tessaly;
    object haldis;

    move_object(Player, street);
    tessaly = findResident(street, "Widow Tessaly");
    ExpectTrue(objectp(tessaly));
    if (objectp(tessaly))
    {
        Spawned += ({ tessaly });
        ExpectTrue(events->receiveEvent(tessaly, "centralCityBeginRoll",
            Player));
        ExpectEq("started", Player->questState(QuestPath));
    }

    move_object(Player, registrar);
    haldis = findResident(registrar, "Registrar Haldis Venn");
    ExpectTrue(objectp(haldis));
    if (objectp(haldis))
    {
        Spawned += ({ haldis });
        ExpectTrue(events->receiveEvent(haldis, "restoreWallRollPlace",
            Player));
        ExpectEq("started", Player->questState(QuestPath));
    }

    set_this_player(Player);
    move_object(Player, copyRoom);
    ExpectTrue(copyRoom->investigate("roll page"));
    ExpectEq("page checked", Player->questState(QuestPath));
    ExpectTrue(copyRoom->investigate("copying slip"));
    ExpectEq("copy slip found", Player->questState(QuestPath));

    move_object(Player, deadLetters);
    ExpectTrue(deadLetters->investigate("marriage letter"));
    ExpectEq("proof found", Player->questState(QuestPath));
    move_object(Player, archive);
    ExpectTrue(archive->investigate("claim notice"));
    ExpectEq("ready", Player->questState(QuestPath));
    ExpectFalse(quest->receiveEvent(Player, "unknownResolution"));

    move_object(Player, registrar);
    if (objectp(haldis))
    {
        ExpectTrue(events->receiveEvent(haldis, "restoreWallRollPlace",
            Player));
        ExpectEq("restored", Player->questState(QuestPath));
        ExpectTrue(Player->questIsCompleted(QuestPath));
    }

    Harvested += ({ street, copyRoom, archive, deadLetters, registrar });
}
