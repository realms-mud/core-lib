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
        "SouthRuralRoute12RoomsAreHandAuthoredAndReciprocal",
        "SouthRuralRoute12HasRoadsideResourcesResidentsAndDiscovery"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void SouthRuralRoute12RoomsAreHandAuthoredAndReciprocal()
{
    Region = load_object(
        "/areas/eledhel/south-rural-route-12/region.c");

    ExpectEq(25, Region->xDimension());
    ExpectEq(5, Region->yDimension());
    ExpectEq(4, Region->regionLevel());
    ExpectEq("/areas/eledhel/south-rural-route-11/24x2.c",
        Region->entryPoint());
    ExpectEq("/areas/eledhel/south-rural-route-12/24x2.c",
        Region->coordinateToMapping(24, 2)["name"]);

    int placedRooms = 0;
    for (int x = 0; x < Region->xDimension(); x++)
    {
        for (int y = 0; y < Region->yDimension(); y++)
        {
            mapping cell = Region->coordinateToMapping(x, y);
            if (mappingp(cell) && cell["is placed"])
            {
                placedRooms++;
                ExpectEq(2, y);
                object room = cell["environment"];
                string path = cell["name"];
                ExpectTrue(member(inherit_list(room),
                    "/lib/environment/environment.c") >= 0, path);
                ExpectEq(-1, member(inherit_list(room),
                    "/areas/eledhel/southern-road/roadRoom.c"), path);
                ExpectEq("village east-west road",
                    room->decoratorType(0), path);
                ExpectTrue(room->isEnvironmentalElement("road"), path);
                mapping snapshot = room->buildRoomSnapshot();
                mapping *roadFeatures = filter(snapshot["features"],
                    (: $1["name"] == "road" :));
                ExpectEq(1, sizeof(roadFeatures), path);
                string *pathLocations = ({});
                if (sizeof(roadFeatures))
                {
                    foreach (mapping location in
                        roadFeatures[0]["locations"])
                    {
                        pathLocations += ({ location["description"] });
                    }
                }
                ExpectEq(2, sizeof(pathLocations), path);
                ExpectTrue(member(pathLocations, "west") >= 0, path);
                ExpectTrue(member(pathLocations, "east") >= 0, path);
                string **icon = getService("region")->getMapIcon(Region,
                    room->decoratorType(0), "none", "ascii");
                string rendered = "";
                foreach (string *row in icon)
                {
                    rendered += implode(row, "");
                }
                ExpectTrue(rendered != "         ", path);

                mapping exits = room->getExitDirections()["default"];
                ExpectEq(2, sizeof(m_indices(exits)), path);
                string west = x ?
                    sprintf("/areas/eledhel/south-rural-route-12/%dx2.c",
                        x - 1) :
                    "/areas/eledhel/south-rural-route-11/24x2.c";
                string east = x < 24 ?
                    sprintf("/areas/eledhel/south-rural-route-12/%dx2.c",
                        x + 1) :
                    "/areas/eledhel/southwest-rural-five/0x4.c";
                ExpectEq(west, exits["west"], path);
                ExpectEq(east, exits["east"], path);
            }
        }
    }
    ExpectEq(25, placedRooms);
    ExpectEq("/areas/eledhel/south-rural-route-12/0x2.c",
        load_object("/areas/eledhel/south-rural-route-11/24x2.c")->
            getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/south-rural-route-12/24x2.c",
        load_object("/areas/eledhel/southwest-rural-five/0x4.c")->
            getExitDirections()["default"]["west"]);
}

/////////////////////////////////////////////////////////////////////////////
void SouthRuralRoute12HasRoadsideResourcesResidentsAndDiscovery()
{
    object hazelRoom = clone_object(
        "/areas/eledhel/south-rural-route-12/7x2.c");
    object tallyRoom = clone_object(
        "/areas/eledhel/south-rural-route-12/16x2.c");
    Harvested += ({ hazelRoom, tallyRoom });
    object hazel = hazelRoom->getEnvironmentalElement("hazelnut");
    ExpectTrue(objectp(hazel));
    ExpectTrue(member(hazel->harvestableResources(), "hazelnut") >= 0);
    ExpectTrue(tallyRoom->isEnvironmentalElement("mill tally"));

    mapping residents = ([
        "/areas/eledhel/south-rural-route-12/11x2.c": "Belven",
        "/areas/eledhel/south-rural-route-12/15x2.c": "Adereth"
    ]);
    foreach (string path, string name in residents)
    {
        object room = clone_object(path);
        Harvested += ({ room });
        move_object(Player, room);
        int foundResident = 0;
        foreach (object resident in all_inventory(room))
        {
            if (resident != Player &&
                function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc())
            {
                if (resident->id(name))
                {
                    foundResident = 1;
                    if (name == "Adereth")
                    {
                        ExpectTrue(resident->hasTopic("the tally") >= 0,
                            path);
                    }
                    else
                    {
                        ExpectTrue(resident->hasTopic("the stone") >= 0,
                            path);
                    }
                }
                Spawned += ({ resident });
            }
        }
        ExpectTrue(foundResident, path);
    }
}
