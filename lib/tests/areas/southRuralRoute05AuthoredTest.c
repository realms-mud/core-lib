//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/environment/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({
        "TirwenRoadRoomsAreIndividuallyAuthored",
        "TirwenOrchardResourcesAndDrainInvestigationArePresent"
    }));
}

/////////////////////////////////////////////////////////////////////////////
void TirwenRoadRoomsAreIndividuallyAuthored()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-05/region.c");
    object mapService = getService("region");

    ExpectEq(25, region->xDimension());
    ExpectEq(3, region->regionLevel());
    ExpectEq(5, region->yDimension());
    ExpectEq("tirwen-orchards", region->weatherZoneId());

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("/areas/eledhel/south-rural-route-05/%dx2.c",
            x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];
        mapping snapshot = room->buildRoomSnapshot();
        mapping *roads = filter(snapshot["features"],
            (: $1["name"] == "road" :));
        string *roadLocations = ({});
        string expectedDecorator = (x == 20) ?
            "village road T-north" : "village east-west road";

        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0, path);
        ExpectEq(-1, member(inherit_list(room),
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq(expectedDecorator, room->decoratorType(0), path);
        ExpectEq(1, sizeof(snapshot["terrain"]) +
            sizeof(snapshot["interior"]), path);
        ExpectTrue(sizeof(snapshot["features"]) +
            sizeof(snapshot["items"]) > 0, path);

        if (x == 0)
        {
            ExpectEq("/areas/eledhel/south-rural-route-04/24x2.c",
                exits["west"], path);
        }
        else
        {
            ExpectEq(sprintf("/areas/eledhel/south-rural-route-05/%dx2.c",
                x - 1), exits["west"], path);
        }

        if (x == 24)
        {
            ExpectEq("/areas/eledhel/south-rural-route-06/0x2.c",
                exits["east"], path);
        }
        else
        {
            ExpectEq(sprintf("/areas/eledhel/south-rural-route-05/%dx2.c",
                x + 1), exits["east"], path);
        }

        ExpectEq((x == 20) ? 3 : 2, sizeof(exits), path);
        if (x == 20)
        {
            ExpectEq("/areas/eledhel/tirwen/3x1.c", exits["north"], path);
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
void TirwenOrchardResourcesAndDrainInvestigationArePresent()
{
    object region = load_object(
        "/areas/eledhel/south-rural-route-05/region.c");
    object pearRoom = load_object(
        "/areas/eledhel/south-rural-route-05/1x2.c");
    object pearStand = pearRoom->getEnvironmentalElement("pear stand");
    object drainRoom = load_object(
        "/areas/eledhel/south-rural-route-05/11x2.c");
    object encounterRoom = load_object(
        "/areas/eledhel/south-rural-route-05/6x2.c");
    object workerRoom = load_object(
        "/areas/eledhel/south-rural-route-05/9x2.c");
    int foundCreature = 0;
    int foundWorker = 0;

    ExpectEq(25, region->xDimension());
    ExpectTrue(objectp(pearStand));
    ExpectTrue(member(pearStand->harvestableResources(), "pear") >= 0);
    ExpectTrue(drainRoom->isEnvironmentalElement("field drain"));
    ExpectTrue(drainRoom->isEnvironmentalElement("notice board"));

    set_this_player(Player);
    move_object(Player, drainRoom);
    command("investigate orchard drain marks", Player);
    ExpectTrue(drainRoom->investigate("orchard drain marks"));
    ExpectFalse(drainRoom->investigate("unknown marks"));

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

    move_object(Player, workerRoom);
    foreach (object resident in all_inventory(workerRoom))
    {
        if (resident != Player &&
            function_exists("isRealizationOfNpc", resident) &&
            resident->isRealizationOfNpc())
        {
            ExpectTrue(resident->id("farmer"));
            foundWorker = 1;
            Spawned += ({ resident });
        }
    }
    ExpectTrue(foundWorker);
}
