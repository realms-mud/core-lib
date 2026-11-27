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
        "SouthRuralRoute07RoomsAreHandAuthoredAndMatchRoadLinks"
    }));
}

void SouthRuralRoute07RoomsAreHandAuthoredAndMatchRoadLinks()
{
    string route = "/areas/eledhel/south-rural-route-07/";
    object region = load_object(
        "/areas/eledhel/south-rural-route-07/region.c");
    mapping opposite = ([
        "north":"south",
        "south":"north",
        "east":"west",
        "west":"east"
    ]);

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq("/areas/eledhel/south-rural-route-06/24x2.c",
        region->entryPoint());
    ExpectEq("west", region->entryDirection());

    int rooms = 0;
    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("%s%dx2.c", route, x);
        mapping cell = region->coordinateToMapping(x, 2);
        object room = load_object(path);
        mapping expected = ([]);
        mapping exits = room->getExitDirections()["default"];

        ExpectTrue(mappingp(cell) && cell["is placed"], path);
        ExpectEq(path, cell["name"], path);
        ExpectTrue(objectp(room), path);
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") > -1, path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq(-1, member(inherit_list(room),
            "/lib/environment/generatedEnvironment.c"), path);

        mapping snapshot = room->buildRoomSnapshot();
        ExpectEq(1, sizeof(snapshot["terrain"]) +
            sizeof(snapshot["interior"]), path);
        ExpectTrue(sizeof(snapshot["features"]) +
            sizeof(snapshot["items"]) > 0, path);

        mapping *roadFeatures = filter(snapshot["features"],
            (: $1["name"] == "road" :));
        ExpectEq(1, sizeof(roadFeatures), path);
        string *pathLocations = ({});
        if (sizeof(roadFeatures))
        {
            foreach (mapping location in roadFeatures[0]["locations"])
            {
                pathLocations += ({ location["description"] });
            }
        }

        ExpectEq(sizeof(exits), sizeof(pathLocations), path);
        expected["west"] = x ?
            sprintf("%s%dx2.c", route, x - 1) :
            "/areas/eledhel/south-rural-route-06/24x2.c";
        if (x < 24)
        {
            expected["east"] = sprintf("%s%dx2.c", route, x + 1);
        }
        if (x == 22)
        {
            expected["south"] = "/areas/eledhel/dhorlen/3x1.c";
        }
        else if (x == 24)
        {
            expected["south"] =
                "/areas/eledhel/southwest-rural-four/12x0.c";
        }
        ExpectEq(sizeof(expected), sizeof(exits), path);
        foreach (string direction, string target in expected)
        {
            ExpectEq(target, exits[direction], path);
            ExpectTrue(member(pathLocations, direction) > -1, path);
            object destination = load_object(target);
            ExpectTrue(objectp(destination), target);
            if (objectp(destination))
            {
                ExpectEq(path, destination->getExitDirections()
                    ["default"][opposite[direction]], path);
            }
        }

        string expectedDecorator = x == 22 ? "village road T-south" :
            x == 24 ? "village road corner SW" :
            "village east-west road";
        ExpectEq(expectedDecorator, room->decoratorType(0), path);
        string **icon = getService("region")->getMapIcon(region,
            room->decoratorType(0), "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ", path);
        rooms++;
    }

    ExpectEq(25, rooms);
}
