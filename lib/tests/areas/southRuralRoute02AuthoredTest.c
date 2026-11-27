//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string Route = "/areas/eledhel/south-rural-route-02/";
private string RouteOne = "/areas/eledhel/south-rural-route-01/";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "RhaedhenRoadHasTwentyFiveAuthoredRoomsAndMatchingRoadIcons",
        "RhaedhenRoadSupportsForageAndTheBrokenCartDiscovery"
    }));
}

void RhaedhenRoadHasTwentyFiveAuthoredRoomsAndMatchingRoadIcons()
{
    Region = load_object(Route + "region.c");
    ExpectEq(25, Region->xDimension());
    ExpectEq(5, Region->yDimension());
    ExpectEq(2, Region->regionLevel());

    int rooms = 0;
    for (int x = 0; x < Region->xDimension(); x++)
    {
        mapping cell = Region->coordinateToMapping(x, 2);
        string path = sprintf("%s%dx2.c", Route, x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];
        mapping expected = ([]);

        ExpectTrue(mappingp(cell) && cell["is placed"], path);
        ExpectEq(path, cell["name"], path);
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0, path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq(-1, member(inherit_list(room),
            "/lib/environment/generatedEnvironment.c"), path);
        ExpectTrue(room->isEnvironmentalElement("road"), path);
        ExpectTrue(sizeof(room->buildRoomSnapshot()["features"]) > 0, path);

        expected["west"] = x ?
            sprintf("%s%dx2.c", Route, x - 1) : RouteOne + "24x2.c";
        if (x < 24)
        {
            expected["east"] = sprintf("%s%dx2.c", Route, x + 1);
        }
        else
        {
            expected["south"] =
                "/areas/eledhel/south-rural-route-03/24x2.c";
            ExpectEq("village road corner SW", room->decoratorType(0), path);
        }
        if (x == 12)
        {
            expected["south"] =
                "/areas/eledhel/estates/llenwych/grounds/0x2.c";
            ExpectEq("village road T-south", room->decoratorType(0), path);
        }
        ExpectEq(sizeof(expected), sizeof(exits), path);
        foreach (string direction, string target in expected)
        {
            ExpectEq(target, exits[direction], path);
            string returnDirection = direction == "east" ? "west" :
                (direction == "west" ? "east" : "north");
            ExpectEq(path,
                load_object(target)->getExitDirections()["default"]
                    [returnDirection], target);
        }

        string **icon = getService("region")->getMapIcon(Region,
            room->decoratorType(0), "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ", path);
        rooms++;
    }

    int placedCells = 0;
    for (int x = 0; x < Region->xDimension(); x++)
    {
        for (int y = 0; y < Region->yDimension(); y++)
        {
            mapping cell = Region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                placedCells++;
            }
        }
    }
    ExpectEq(25, rooms);
    ExpectEq(25, placedCells);
}

void RhaedhenRoadSupportsForageAndTheBrokenCartDiscovery()
{
    object ashStand = load_object(Route + "4x2.c");
    object brook = load_object(Route + "5x2.c");
    object croft = load_object(Route + "8x2.c");
    object gardens = load_object(Route + "18x2.c");
    object cart = load_object(Route + "20x2.c");

    move_object(Player, ashStand);
    ExpectTrue(ashStand->isEnvironmentalElement("ash stand"));
    ExpectTrue(strstr(lower_case(ashStand->harvestStatistics(Player, "ash")),
        "ash") >= 0);
    move_object(Player, brook);
    ExpectTrue(brook->isEnvironmentalElement("willow stand"));
    ExpectTrue(strstr(lower_case(brook->harvestStatistics(Player, "willow")),
        "willow") >= 0);
    ExpectTrue(croft->isEnvironmentalElement("common pulse rows"));
    ExpectTrue(gardens->isEnvironmentalElement("common root beds"));
    ExpectTrue(cart->isEnvironmentalElement("broken cart"));
    ExpectTrue(cart->investigate("broken cart"));
    ExpectFalse(cart->investigate("unmarked track"));
}
