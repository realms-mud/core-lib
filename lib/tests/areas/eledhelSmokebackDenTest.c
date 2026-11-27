//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

mapping OppositeDirection = ([
    "north":"south",
    "south":"north",
    "east":"west",
    "west":"east",
    "up":"down",
    "down":"up"
]);

string *DenRooms = ({
    "/areas/eledhel/west-rural/smokeback-den/0x0.c",
    "/areas/eledhel/west-rural/smokeback-den/1x0.c",
    "/areas/eledhel/west-rural/smokeback-den/1x1.c",
    "/areas/eledhel/west-rural/smokeback-den/2x1.c",
    "/areas/eledhel/west-rural/smokeback-den/2x0.c"
});

/////////////////////////////////////////////////////////////////////////////
private int registeredRoomCount(object region)
{
    int ret = 0;
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                ret++;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void SmokebackDenHasFiveHandPlacedRooms()
{
    object region = clone_object(
        "/areas/eledhel/west-rural/smokeback-den/region.c");

    ExpectEq(5, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(5, registeredRoomCount(region));

    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void SmokebackDenLinksAreReciprocal()
{
    string approachPath = "/areas/eledhel/west-rural/14x4.c";
    foreach (string roomPath in DenRooms)
    {
        object room = load_object(roomPath);
        mapping exits = room->getExitDirections()["default"];

        foreach (string direction in m_indices(exits))
        {
            string targetPath = exits[direction];
            if ((member(DenRooms, targetPath) >= 0) ||
                (targetPath == approachPath))
            {
                object target = load_object(targetPath);
                string reverseDirection = OppositeDirection[direction];
                ExpectEq(roomPath,
                    target->getExitDirections()["default"][reverseDirection]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void SmokebackApproachWarnsBeforeTheLevelTenEncounter()
{
    object approach = load_object("/areas/eledhel/west-rural/14x4.c");
    object mouth = clone_object(DenRooms[0]);
    object spring = load_object(DenRooms[3]);
    object oldDen = load_object(DenRooms[4]);
    object bear;
    string approachDescription = approach->long();
    string mouthDescription = mouth->long();

    foreach (object resident in all_inventory(mouth))
    {
        if (function_exists("isRealizationOfMonster", resident) &&
            resident->isRealizationOfMonster() &&
            (resident->persona() == "black bear"))
        {
            bear = resident;
        }
    }

    ExpectTrue(strstr(approachDescription, "warning board") >= 0,
        "approach warning board");
    ExpectTrue(strstr(approachDescription, "Singed fur") >= 0,
        "approach singed-fur clue");
    ExpectTrue(strstr(mouthDescription, "bear musk is fresh") >= 0,
        "den-mouth musk warning");
    string springDescription = lower_case(implode(
        explode(spring->long(), "\n"), " "));
    ExpectTrue(strstr(springDescription, "vanishes underground") >= 0,
        "Coldmouth stream detail");
    string oldDenDescription = lower_case(implode(
        explode(oldDen->long(), "\n"), " "));
    ExpectTrue(strstr(oldDenDescription, "burnt beech roots") >= 0,
        "old-den roots detail");
    ExpectTrue(objectp(bear), "named black bear is present");
    if (objectp(bear))
    {
        ExpectEq("Smokeback", bear->Name(), "Smokeback's name");
        ExpectEq(10, bear->effectiveLevel(), "Smokeback's level");
        ExpectTrue(strstr(bear->shortDescription(), "singed stripe") >= 0,
            "Smokeback's distinguishing mark");
    }

    foreach (object item in all_inventory(mouth))
    {
        destruct(item);
    }
    destruct(mouth);
}

/////////////////////////////////////////////////////////////////////////////
void SmokebackDenPreservesTheWestRuralFootprint()
{
    object region = clone_object("/areas/eledhel/west-rural/region.c");
    object approach = load_object("/areas/eledhel/west-rural/14x4.c");
    mapping exits = approach->getExitDirections()["default"];

    ExpectEq(124, registeredRoomCount(region));
    ExpectEq("/areas/eledhel/west-rural/13x4.c", exits["west"]);
    ExpectEq("/areas/eledhel/west-rural/15x4.c", exits["east"]);
    ExpectEq(DenRooms[0], exits["down"]);

    destruct(region);
}
