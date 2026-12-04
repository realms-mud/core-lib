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
        "SouthRuralRoute17RoomsAreHandAuthoredAndMapAligned",
        "SouthRuralRoute17KeepsItsRouteAndNeighborLinks",
        "SouthRuralRoute17HasAWorkingLocalDiscovery"
    }));
}

void SouthRuralRoute17RoomsAreHandAuthoredAndMapAligned()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-17/region.c");
    object regionService = getService("region");
    string *roomPaths = ({
        "/areas/eledhel/south-rural-route-17/0x2.c",
        "/areas/eledhel/south-rural-route-17/1x2.c",
        "/areas/eledhel/south-rural-route-17/2x2.c",
        "/areas/eledhel/south-rural-route-17/3x2.c",
        "/areas/eledhel/south-rural-route-17/4x2.c",
        "/areas/eledhel/south-rural-route-17/5x2.c",
        "/areas/eledhel/south-rural-route-17/6x2.c",
        "/areas/eledhel/south-rural-route-17/7x2.c",
        "/areas/eledhel/south-rural-route-17/8x2.c",
        "/areas/eledhel/south-rural-route-17/9x2.c",
        "/areas/eledhel/south-rural-route-17/10x2.c",
        "/areas/eledhel/south-rural-route-17/11x2.c",
        "/areas/eledhel/south-rural-route-17/12x2.c",
        "/areas/eledhel/south-rural-route-17/13x2.c",
        "/areas/eledhel/south-rural-route-17/14x2.c",
        "/areas/eledhel/south-rural-route-17/15x2.c",
        "/areas/eledhel/south-rural-route-17/16x2.c",
        "/areas/eledhel/south-rural-route-17/17x2.c",
        "/areas/eledhel/south-rural-route-17/18x2.c",
        "/areas/eledhel/south-rural-route-17/19x2.c",
        "/areas/eledhel/south-rural-route-17/20x2.c",
        "/areas/eledhel/south-rural-route-17/21x2.c"
    });

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq("eledhel-headlands", region->weatherZoneId());
    ExpectEq(22, sizeof(roomPaths));

    for (int x = 0; x < sizeof(roomPaths); x++)
    {
        mapping coordinate = region->coordinateToMapping(x, 2);
        object room = load_object(roomPaths[x]);
        mapping snapshot = room->buildRoomSnapshot();

        ExpectTrue(mappingp(coordinate) && coordinate["is placed"],
            roomPaths[x]);
        ExpectEq(roomPaths[x], coordinate["name"]);
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0, roomPaths[x]);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), roomPaths[x]);
        ExpectEq(1, sizeof(snapshot["terrain"]) +
            sizeof(snapshot["interior"]), roomPaths[x]);
        ExpectTrue(sizeof(snapshot["features"]) +
            sizeof(snapshot["items"]) > 0, roomPaths[x]);
        ExpectTrue(room->isEnvironmentalElement("road"), roomPaths[x]);

        string decorator = room->decoratorType(0);
        string **icon = regionService->getMapIcon(region, decorator,
            "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ", roomPaths[x]);
        ExpectEq(x == 21 ? "farm path south-west bend" :
            "farm track east-west", decorator, roomPaths[x]);
    }
}

void SouthRuralRoute17KeepsItsRouteAndNeighborLinks()
{
    string *roomPaths = ({
        "/areas/eledhel/south-rural-route-17/0x2.c",
        "/areas/eledhel/south-rural-route-17/1x2.c",
        "/areas/eledhel/south-rural-route-17/2x2.c",
        "/areas/eledhel/south-rural-route-17/3x2.c",
        "/areas/eledhel/south-rural-route-17/4x2.c",
        "/areas/eledhel/south-rural-route-17/5x2.c",
        "/areas/eledhel/south-rural-route-17/6x2.c",
        "/areas/eledhel/south-rural-route-17/7x2.c",
        "/areas/eledhel/south-rural-route-17/8x2.c",
        "/areas/eledhel/south-rural-route-17/9x2.c",
        "/areas/eledhel/south-rural-route-17/10x2.c",
        "/areas/eledhel/south-rural-route-17/11x2.c",
        "/areas/eledhel/south-rural-route-17/12x2.c",
        "/areas/eledhel/south-rural-route-17/13x2.c",
        "/areas/eledhel/south-rural-route-17/14x2.c",
        "/areas/eledhel/south-rural-route-17/15x2.c",
        "/areas/eledhel/south-rural-route-17/16x2.c",
        "/areas/eledhel/south-rural-route-17/17x2.c",
        "/areas/eledhel/south-rural-route-17/18x2.c",
        "/areas/eledhel/south-rural-route-17/19x2.c",
        "/areas/eledhel/south-rural-route-17/20x2.c",
        "/areas/eledhel/south-rural-route-17/21x2.c"
    });
    mapping opposite = ([
        "north":"south",
        "south":"north",
        "east":"west",
        "west":"east"
    ]);

    for (int x = 0; x < sizeof(roomPaths); x++)
    {
        object room = load_object(roomPaths[x]);
        mapping exits = room->getExitDirections()["default"];
        string west = x ? roomPaths[x - 1] :
            "/areas/eledhel/south-rural-route-16/24x2.c";

        ExpectEq(2, sizeof(exits), roomPaths[x]);
        ExpectEq(west, exits["west"], roomPaths[x]);
        if (x < 21)
        {
            ExpectEq(roomPaths[x + 1], exits["east"], roomPaths[x]);
        }
        else
        {
            ExpectEq("/areas/linwaeth/12x0.c", exits["south"],
                roomPaths[x]);
        }
        object westernRoom = load_object(west);
        ExpectEq(roomPaths[x], westernRoom->getExitDirections()
            ["default"]["east"], west);
    }

    object linwaeth = load_object("/areas/linwaeth/12x0.c");
    ExpectEq(roomPaths[21], linwaeth->getExitDirections()
        ["default"]["north"]);
}

void SouthRuralRoute17HasAWorkingLocalDiscovery()
{
    object slate = load_object(
        "/areas/eledhel/south-rural-route-17/18x2.c");
    object environment = getService("environment");
    int originalDay = environment->currentDay();
    object roadRoom = clone_object(
        "/areas/eledhel/south-rural-route-17/9x2.c");
    object townApproach = clone_object(
        "/areas/eledhel/south-rural-route-17/21x2.c");
    int foundMireth = 0;
    int foundOren = 0;

    ExpectTrue(slate->isEnvironmentalElement("wool tally slate"));
    move_object(Player, roadRoom);
    foreach (object resident in all_inventory(roadRoom))
    {
        if (function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Mireth"))
        {
            foundMireth = 1;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(foundMireth);
    Harvested += ({ roadRoom });

    move_object(Player, townApproach);
    foreach (object resident in all_inventory(townApproach))
    {
        if (function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc() && resident->id("Oren"))
        {
            foundOren = 1;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(foundOren);
    Harvested += ({ townApproach });

    object berryRoom = load_object(
        "/areas/eledhel/south-rural-route-17/18x2.c");
    move_object(Player, berryRoom);
    environment->setDay(260);
    object berry = berryRoom->harvestResource("blackberry", Player);
    ExpectTrue(objectp(berry));
    if (objectp(berry))
    {
        Harvested += ({ berry });
    }
    environment->setDay(originalDay);
}
