//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string Route = "/areas/eledhel/south-rural-route-01/";
private string RouteTwo = "/areas/eledhel/south-rural-route-02/";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "KingsRoad01HasTwentyFiveAuthoredRoomsAndMatchingRoadIcons",
        "KingsRoad01OffersForageAndAFieldBoundaryInvestigation",
        "SouthernRoadRegionsValidate",
        "SouthernCoastRegionsValidate",
        "SouthernRoadConnectsTheCountrysideAndItsManorBranches",
        "EledhelLinwaethRouteMeasuresAtLeastOneThousandFeetPerRoadRoom"
    }));
}

void KingsRoad01HasTwentyFiveAuthoredRoomsAndMatchingRoadIcons()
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
        mapping expected = ([]);
        mapping exits = room->getExitDirections()["default"];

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
            sprintf("%s%dx2.c", Route, x - 1) :
            "/areas/eledhel/southwest-rural-two/0x2.c";
        expected["east"] = x < 24 ?
            sprintf("%s%dx2.c", Route, x + 1) : RouteTwo + "0x2.c";
        ExpectEq(2, sizeof(exits), path);
        foreach (string direction, string target in expected)
        {
            ExpectEq(target, exits[direction], path);
            ExpectEq(path,
                load_object(target)->getExitDirections()["default"]
                    [direction == "east" ? "west" : "east"], target);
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

void KingsRoad01OffersForageAndAFieldBoundaryInvestigation()
{
    object thicket = load_object(Route + "8x2.c");
    object hedge = load_object(Route + "13x2.c");
    object pasture = load_object(Route + "14x2.c");
    object commons = load_object(Route + "15x2.c");

    move_object(Player, thicket);
    ExpectTrue(thicket->isEnvironmentalElement("hazel stand"));
    ExpectTrue(thicket->isEnvironmentalElement("blackberry bramble"));
    ExpectTrue(strstr(lower_case(thicket->harvestStatistics(Player,
        "hazelnut")), "hazelnut") >= 0);
    move_object(Player, hedge);
    ExpectTrue(strstr(lower_case(hedge->harvestStatistics(Player,
        "blackberry")), "blackberry") >= 0);
    ExpectTrue(commons->isEnvironmentalElement("common pulse rows"));
    ExpectTrue(pasture->isEnvironmentalElement("boundary stone"));
    ExpectTrue(pasture->investigate("boundary stone"));
    ExpectFalse(pasture->investigate("unmarked track"));
}
