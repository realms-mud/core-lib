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
        "SouthRuralRoute11RoomsAreHandAuthored",
        "SouthRuralRoute11HasResidentsHarvestAndDiscovery"
    }));
}

void SouthRuralRoute11RoomsAreHandAuthored()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-11/region.c");

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(4, region->regionLevel());
    ExpectEq("/areas/eledhel/south-rural-route-11/0x2.c",
        region->coordinateToMapping(0, 2)["name"]);
    mapping lastCell = region->coordinateToMapping(24, 2);
    ExpectEq("/areas/eledhel/south-rural-route-11/24x2.c",
        lastCell["name"]);

    for (int x = 0; x < 25; x++)
    {
        mapping cell = region->coordinateToMapping(x, 2);
        string path = sprintf(
            "/areas/eledhel/south-rural-route-11/%dx2.c", x);
        object room = load_object(path);

        ExpectTrue(mappingp(cell) && cell["is placed"], path);
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0, path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectTrue(room->isEnvironmentalElement("road"), path);
        ExpectEq("farm track east-west", room->decoratorType(0), path);
        string **icon = getService("region")->getMapIcon(
            region, room->decoratorType(0), "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ", path);

        mapping exits = room->getExitDirections()["default"];
        string west = x ? sprintf(
            "/areas/eledhel/south-rural-route-11/%dx2.c", x - 1) :
            "/areas/eledhel/south-rural-route-10/24x2.c";
        string east = x < 24 ? sprintf(
            "/areas/eledhel/south-rural-route-11/%dx2.c", x + 1) :
            "/areas/eledhel/south-rural-route-12/0x2.c";
        ExpectEq(2, sizeof(exits), path);
        ExpectEq(west, exits["west"], path);
        ExpectEq(east, exits["east"], path);
    }
}

void SouthRuralRoute11HasResidentsHarvestAndDiscovery()
{
    mapping residents = ([
        "/areas/eledhel/south-rural-route-11/5x2.c": "Tirweth",
        "/areas/eledhel/south-rural-route-11/11x2.c": "Ceredh",
        "/areas/eledhel/south-rural-route-11/20x2.c": "Mellath"
    ]);

    foreach (string path, string name in residents)
    {
        object room = clone_object(path);
        Harvested += ({ room });
        move_object(Player, room);
        int count = 0;

        foreach (object resident in all_inventory(room))
        {
            if (resident != Player &&
                function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc())
            {
                ExpectTrue(resident->id(name), path);
                if (name == "Ceredh")
                {
                    ExpectTrue(resident->hasTopic("first conversation") >= 0,
                        path);
                }
                Spawned += ({ resident });
                count++;
            }
        }
        ExpectEq(1, count, path);
    }

    object forage = clone_object(
        "/areas/eledhel/south-rural-route-11/3x2.c");
    object gleaning = clone_object(
        "/areas/eledhel/south-rural-route-11/10x2.c");
    Harvested += ({ forage, gleaning });
    object berries = forage->getEnvironmentalElement("blackberry bramble");
    object grain = gleaning->getEnvironmentalElement("common grain strips");

    ExpectTrue(objectp(berries));
    ExpectTrue(member(berries->harvestableResources(), "blackberry") >= 0);
    ExpectTrue(objectp(grain));
    ExpectTrue(member(grain->harvestableResources(), "barley") >= 0);
    object clue = load_object(
        "/areas/eledhel/south-rural-route-11/19x2.c");

    ExpectTrue(forage->isEnvironmentalElement("blackberry bramble"));
    ExpectTrue(gleaning->isEnvironmentalElement("common grain strips"));
    ExpectTrue(clue->isEnvironmentalElement("wool tally tag"));
    ExpectTrue(clue->isEnvironmentalElement("field drain"));
}
