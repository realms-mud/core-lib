//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
void Route04RoomsAreIndividuallyAuthoredAndConnected()
{
    string regionPath =
        "/areas/eledhel/south-rural-route-04/region.c";
    string roomRoot = "/areas/eledhel/south-rural-route-04/";
    object region = load_object(regionPath);
    object validator = clone_object(
        "/lib/tests/support/environment/authoredRegionValidator.c");

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(({}), validator->validateRegions(({ regionPath })));

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("%s%dx2.c", roomRoot, x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];

        ExpectTrue(member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c") < 0, path);
        ExpectTrue(room->isEnvironmentalElement("road"), path);
        if (x == 0)
        {
            ExpectEq(2, sizeof(exits), path);
            ExpectEq(roomRoot + "1x2.c", exits["east"], path);
            ExpectEq("/areas/eledhel/southwest-rural-three/17x4.c",
                exits["north"], path);
        }
        else if (x == 24)
        {
            ExpectEq(2, sizeof(exits), path);
            ExpectEq(roomRoot + "23x2.c", exits["west"], path);
            ExpectEq("/areas/eledhel/south-rural-route-05/0x2.c",
                exits["east"], path);
        }
        else
        {
            ExpectEq(2, sizeof(exits), path);
            ExpectEq(sprintf("%s%dx2.c", roomRoot, x + 1),
                exits["east"], path);
            ExpectEq(sprintf("%s%dx2.c", roomRoot, x - 1),
                exits["west"], path);
        }
    }

    object damagedCart = load_object(roomRoot + "14x2.c");
    object neighboringRoute = load_object(
        "/areas/eledhel/southwest-rural-three/17x4.c");
    ExpectTrue(damagedCart->isEnvironmentalElement("broken cart"));
    ExpectTrue(load_object(roomRoot + "15x2.c")->isEnvironmentalElement(
        "muddy hoofprints"));
    ExpectTrue(load_object(roomRoot + "12x2.c")->isEnvironmentalElement(
        "cider press"));
    ExpectTrue(load_object(roomRoot + "6x2.c")->isEnvironmentalElement(
        "blackberry bramble"));
    ExpectEq(roomRoot + "0x2.c",
        neighboringRoute->getExitDirections()["default"]["south"]);
    destruct(validator);
}
