//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "EvenholtManorRegistersItsArmoury",
        "EvenholtArmouryConnectsToTheExistingHouse" }));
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

void EvenholtManorRegistersItsArmoury()
{
    object region = clone_object("/areas/evenholt/manor/region.c");
    string *coordinates = ({
        "0x0", "1x0", "2x0", "3x0", "4x0", "0x1", "1x1", "2x1",
        "3x1", "0x2", "1x2", "2x2", "3x2"
    });
    int registeredRooms = 0;

    foreach (string coordinate in coordinates)
    {
        ExpectTrue(objectp(region->getEnvironment(coordinate)), coordinate);
        registeredRooms++;
    }

    ExpectEq(13, registeredRooms);
    ExpectEq(5, region->xDimension());
    ExpectEq(5, region->yDimension());
    destruct(region);
}

void EvenholtArmouryConnectsToTheExistingHouse()
{
    object region = clone_object("/areas/evenholt/manor/region.c");
    object classroom = region->getEnvironment("3x0");
    object armoury = region->getEnvironment("4x0");

    ExpectEq("/areas/evenholt/manor/4x0.c",
        classroom->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/evenholt/manor/3x0.c",
        armoury->getExitDirections()["default"]["west"]);
    ExpectTrue(classroom->isEnvironmentalElement("workbench"));
    ExpectTrue(classroom->isEnvironmentalElement("wood shavings"));
    ExpectTrue(armoury->isEnvironmentalElement("weapon rack"));
    ExpectTrue(armoury->isEnvironmentalElement("armor stand"));
    ExpectTrue(armoury->isEnvironmentalElement("chest"));

    destruct(region);
}
