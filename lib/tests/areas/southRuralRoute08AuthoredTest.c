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
        "SouthRuralRoute08RoomsAreHandAuthoredAndRenderable",
        "SouthRuralRoute08PreservesRoadAndHadrathConnections",
        "SouthRuralRoute08HasForageAndRoadsideClues"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void SouthRuralRoute08RoomsAreHandAuthoredAndRenderable()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-08/region.c");
    mapping rooms = ([]);

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());

    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping cell = region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                rooms[cell["name"]] = cell["environment"];
            }
        }
    }

    ExpectEq(25, sizeof(rooms));

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf(
            "/areas/eledhel/south-rural-route-08/%dx2.c", x);
        object room = rooms[path];
        ExpectTrue(objectp(room), path);
        if (objectp(room))
        {
            ExpectTrue(member(inherit_list(room),
                "/lib/environment/environment.c") > -1, path);
            ExpectEq(-1, member(inherit_list(room),
                "/areas/eledhel/southern-road/roadRoom.c"), path);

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

            if (x == 18)
            {
                mapping *tracks = filter(snapshot["features"],
                    (: $1["name"] == "dirt road" :));
                ExpectEq(1, sizeof(tracks), path);
                if (sizeof(tracks))
                {
                    foreach (mapping location in tracks[0]["locations"])
                    {
                        pathLocations += ({ location["description"] });
                    }
                }
            }
            ExpectEq(x == 18 ? 3 : 2, sizeof(pathLocations), path);

            mapping exits = room->getExitDirections()["default"];
            ExpectEq(sizeof(exits), sizeof(pathLocations), path);
            foreach (string direction, string target in exits)
            {
                ExpectTrue(member(pathLocations, direction) > -1, path);
            }

            string expectedDecorator = x == 18 ?
                "village road T-south" : "village east-west road";
            ExpectEq(expectedDecorator, room->decoratorType(0), path);

            string **icon = getService("region")->getMapIcon(region,
                room->decoratorType(0), "none", "ascii");
            string rendered = "";
            foreach (string *row in icon)
            {
                rendered += implode(row, "");
            }
            ExpectTrue(rendered != "         ", path);
        }
    }

    ExpectEq("/areas/eledhel/southwest-rural-four/24x9.c",
        region->entryPoint());
    ExpectEq("west", region->entryDirection());
}

/////////////////////////////////////////////////////////////////////////////
void SouthRuralRoute08PreservesRoadAndHadrathConnections()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-08/region.c");
    mapping opposite = ([
        "north":"south",
        "south":"north",
        "east":"west",
        "west":"east"
    ]);

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf(
            "/areas/eledhel/south-rural-route-08/%dx2.c", x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];
        string west = x ?
            sprintf("/areas/eledhel/south-rural-route-08/%dx2.c", x - 1) :
            "/areas/eledhel/southwest-rural-four/24x9.c";
        string east = x < 24 ?
            sprintf("/areas/eledhel/south-rural-route-08/%dx2.c", x + 1) :
            "/areas/eledhel/south-rural-route-09/0x2.c";

        ExpectEq(west, exits["west"], path);
        ExpectEq(east, exits["east"], path);
        ExpectEq(x == 18 ? 3 : 2, sizeof(exits), path);

        if (x == 18)
        {
            ExpectEq("/areas/eledhel/hadrath/watchlands/0x0.c",
                exits["south"], path);
        }
        else
        {
            ExpectEq(0, member(exits, "south"), path);
        }

        foreach (string direction, string target in exits)
        {
            object destination = load_object(target);
            ExpectEq(path, destination->getExitDirections()
                ["default"][opposite[direction]], target);
        }
    }

    ExpectEq("/areas/eledhel/southwest-rural-four/24x9.c",
        region->entryPoint());
    ExpectEq("west", region->entryDirection());
    ExpectEq("/areas/eledhel/south-rural-route-08/0x2.c",
        load_object("/areas/eledhel/southwest-rural-four/24x9.c")
            ->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/south-rural-route-08/24x2.c",
        load_object("/areas/eledhel/south-rural-route-09/0x2.c")
            ->getExitDirections()["default"]["west"]);

    object hadrathRegion = load_object(
        "/areas/eledhel/hadrath/watchlands/region.c");
    ExpectEq("/areas/eledhel/south-rural-route-08/18x2.c",
        hadrathRegion->entryPoint());
    ExpectEq("north", hadrathRegion->entryDirection());

    object domainService = getService("domain");
    mapping holding = domainService->getAuthoredHolding("house hadrath");
    ExpectTrue(mappingp(holding));
    ExpectEq("house-hadrath", holding["id"]);
    ExpectEq("House Hadrath", holding["name"]);
    ExpectEq("/areas/eledhel/hadrath/grounds/0x2.c",
        holding["entry point"]);
    ExpectEq("keep", holding["type"]);
}

/////////////////////////////////////////////////////////////////////////////
void SouthRuralRoute08HasForageAndRoadsideClues()
{
    object grainField = load_object(
        "/areas/eledhel/south-rural-route-08/1x2.c");
    object hazelStand = load_object(
        "/areas/eledhel/south-rural-route-08/4x2.c");
    object bramble = load_object(
        "/areas/eledhel/south-rural-route-08/8x2.c");
    object cart = load_object(
        "/areas/eledhel/south-rural-route-08/14x2.c");
    object boundary = load_object(
        "/areas/eledhel/south-rural-route-08/20x2.c");

    ExpectTrue(grainField->isEnvironmentalElement("common grain strips"));
    ExpectTrue(hazelStand->isEnvironmentalElement("hazel stand"));
    ExpectTrue(bramble->isEnvironmentalElement("blackberry bramble"));
    ExpectTrue(cart->isEnvironmentalElement("broken cart"));
    ExpectTrue(boundary->isEnvironmentalElement("boundary stone"));
}
