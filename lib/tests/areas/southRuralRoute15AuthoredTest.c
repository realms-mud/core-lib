//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "EveryRoomIsHandAuthoredAndRoadLinksRemainReciprocal"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void EveryRoomIsHandAuthoredAndRoadLinksRemainReciprocal()
{
    string regionPath = "/areas/eledhel/south-rural-route-15/region.c";
    object region = load_object(regionPath);
    string *rooms = ({});

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());

    for (int x = 0; x < 25; x++)
    {
        string roomPath = sprintf(
            "/areas/eledhel/south-rural-route-15/%dx2.c", x);
        mapping cell = region->coordinateToMapping(x, 2);
        object room = load_object(roomPath);
        mapping exits = room->getExitDirections()["default"];
        string west = x ?
            sprintf("/areas/eledhel/south-rural-route-15/%dx2.c", x - 1) :
            "/areas/eledhel/south-rural-route-14/24x2.c";
        string east = x < 24 ?
            sprintf("/areas/eledhel/south-rural-route-15/%dx2.c", x + 1) :
            "/areas/eledhel/south-rural-route-16/0x2.c";

        ExpectTrue(mappingp(cell) && cell["is placed"],
            "registered route coordinate: " + roomPath);
        ExpectEq(roomPath, cell["name"], "coordinate path: " + roomPath);
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0,
            "direct environment inheritance: " + roomPath);
        ExpectTrue(member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c") < 0,
            "shared road helper removed: " + roomPath);
        ExpectEq(2, sizeof(exits), "two road exits: " + roomPath);
        ExpectEq(west, exits["west"], "west link: " + roomPath);
        ExpectEq(east, exits["east"], "east link: " + roomPath);
        ExpectEq("village east-west road", room->decoratorType(0),
            "road decorator: " + roomPath);
        ExpectTrue(room->id("road"), "road is identifiable: " + roomPath);
        rooms += ({ roomPath });
    }

    ExpectTrue(load_object(rooms[8])->id("scots pine stand"),
        "Scots pine stand landmark exists");
    object shrine = load_object(rooms[10]);
    ExpectTrue(shrine->id("spring"), "shrine spring exists");
    ExpectTrue(shrine->id("spring votive stones"),
        "shrine votive stones exist");
    ExpectTrue(function_exists("investigateVotiveStones", shrine),
        "votive stones have an investigation");
    ExpectTrue(load_object(rooms[16])->id("boundary stone"),
        "boundary stone exists");
    ExpectTrue(load_object(rooms[21])->id("common grain strips"),
        "grain strips exist");

    object validator = clone_object(
        "/lib/tests/support/environment/authoredRegionValidator.c");
    ExpectEq(({}), validator->validateRegions(({ regionPath })));
    destruct(validator);
}
