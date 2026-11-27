//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/environment/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({
        "DhorlenApproachRoomsAreIndividuallyAuthored",
        "DhorlenRiverResourcesAndFordInvestigationArePresent"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void DhorlenApproachRoomsAreIndividuallyAuthored()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-06/region.c");
    object mapService = getService("region");

    ExpectEq(25, region->xDimension());
    ExpectEq(3, region->regionLevel());
    ExpectEq(5, region->yDimension());

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("/areas/eledhel/south-rural-route-06/%dx2.c",
            x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];
        mapping snapshot = room->buildRoomSnapshot();
        mapping *roads = filter(snapshot["features"],
            (: $1["name"] == "road" :));
        string *roadLocations = ({});

        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0, path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq("village east-west road", room->decoratorType(0), path);
        ExpectEq(1, sizeof(snapshot["terrain"]) +
            sizeof(snapshot["interior"]), path);
        ExpectTrue(sizeof(snapshot["features"]) +
            sizeof(snapshot["items"]) > 0, path);
        ExpectEq(2, sizeof(exits), path);

        if (x == 0)
        {
            ExpectEq("/areas/eledhel/south-rural-route-05/24x2.c",
                exits["west"], path);
        }
        else
        {
            ExpectEq(sprintf("/areas/eledhel/south-rural-route-06/%dx2.c",
                x - 1), exits["west"], path);
        }

        if (x == 24)
        {
            ExpectEq("/areas/eledhel/south-rural-route-07/0x2.c",
                exits["east"], path);
        }
        else
        {
            ExpectEq(sprintf("/areas/eledhel/south-rural-route-06/%dx2.c",
                x + 1), exits["east"], path);
        }

        if (sizeof(roads))
        {
            foreach (mapping location in roads[0]["locations"])
            {
                roadLocations += ({ location["description"] });
            }
        }
        foreach (string direction in m_indices(exits))
        {
            ExpectTrue(member(roadLocations, direction) >= 0,
                sprintf("%s road feature matches %s exit", path, direction));
        }

        string **icon = mapService->getMapIcon(region,
            room->decoratorType(0), "none", "ascii");
        string rendered = "";
        foreach (string *row in icon)
        {
            rendered += implode(row, "");
        }
        ExpectTrue(rendered != "         ", path);
    }
}

/////////////////////////////////////////////////////////////////////////////
void DhorlenRiverResourcesAndFordInvestigationArePresent()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-06/region.c");
    object berryRoom = load_object(
        "/areas/eledhel/south-rural-route-06/10x2.c");
    object berryCanes = berryRoom->getEnvironmentalElement(
        "raspberry canes");
    object fordRoom = load_object(
        "/areas/eledhel/south-rural-route-06/20x2.c");
    object landing = load_object(
        "/areas/eledhel/south-rural-route-06/22x2.c");
    object encounterRoom = load_object(
        "/areas/eledhel/south-rural-route-06/9x2.c");
    int foundResident = 0;
    int foundCreature = 0;

    ExpectEq(25, region->xDimension());
    ExpectTrue(objectp(berryCanes));
    ExpectTrue(member(berryCanes->harvestableResources(), "raspberry") >= 0);
    ExpectTrue(fordRoom->isEnvironmentalElement("signpost"));
    ExpectTrue(landing->isEnvironmentalElement("mooring post"));
    ExpectTrue(landing->isEnvironmentalElement("fishing net"));

    set_this_player(Player);
    move_object(Player, fordRoom);
    command("investigate old ford marker", Player);
    ExpectTrue(fordRoom->investigate("old ford marker"));
    ExpectFalse(fordRoom->investigate("unknown marker"));

    move_object(Player, encounterRoom);
    foreach (object encounter in all_inventory(encounterRoom))
    {
        if (encounter != Player)
        {
            ExpectTrue(member(inherit_list(encounter),
                "/lib/realizations/monster.c") >= 0);
            ExpectTrue(encounter->effectiveLevel() >= 1 &&
                encounter->effectiveLevel() <= 5);
            foundCreature++;
            Harvested += ({ encounter });
        }
    }
    ExpectTrue(foundCreature >= 1);

    move_object(Player, landing);
    foreach (object resident in all_inventory(landing))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc())
        {
            foundResident = 1;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(foundResident);
}
