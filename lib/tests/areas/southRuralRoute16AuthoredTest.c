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
        "OelthirRoadRoomsAreHandAuthoredAndReciprocallyLinked",
        "OelthirShrineAndForageAreVisible",
        "OelthirResidentsAndPilgrimAppearAtTheShrine",
        "OelthirBlackberriesAreSeasonallyHarvestable"
    }));
}

void OelthirRoadRoomsAreHandAuthoredAndReciprocallyLinked()
{
    string base = "/areas/eledhel/south-rural-route-16/";
    object region = load_object(base + "region.c");

    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    validateAuthoredRegions(({ base + "region.c" }));

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("%s%dx2.c", base, x);
        object room = load_object(path);
        mapping exits = room->getExitDirections()["default"];
        string west = x ?
            sprintf("%s%dx2.c", base, x - 1) :
            "/areas/eledhel/south-rural-route-15/24x2.c";
        string east = x < 24 ?
            sprintf("%s%dx2.c", base, x + 1) :
            "/areas/eledhel/south-rural-route-17/0x2.c";
        string *inherits = inherit_list(room);

        ExpectTrue(objectp(region->getEnvironment(sprintf("%dx2", x))),
            "registered route coordinate " + path);
        ExpectTrue(member(inherits, "/lib/environment/environment.c") >= 0,
            path);
        ExpectEq(-1, member(inherits,
            "/areas/eledhel/southern-road/roadRoom.c"), path);
        ExpectEq(2, sizeof(exits), path);
        ExpectEq(west, exits["west"], path);
        ExpectEq(east, exits["east"], path);
        ExpectTrue(room->isEnvironmentalElement("road"), path);
        ExpectEq("village east-west road", room->decoratorType(0), path);
    }
}

void OelthirShrineAndForageAreVisible()
{
    object shrine = load_object(
        "/areas/eledhel/south-rural-route-16/3x2.c");
    object spring = load_object(
        "/areas/eledhel/south-rural-route-16/6x2.c");
    object grainMargin = load_object(
        "/areas/eledhel/south-rural-route-16/12x2.c");
    object berryHedge = load_object(
        "/areas/eledhel/south-rural-route-16/2x2.c");

    ExpectTrue(shrine->isEnvironmentalElement("ruined roadside shrine"));
    ExpectTrue(spring->isEnvironmentalElement("spring"));
    ExpectTrue(spring->isEnvironmentalElement("spring votive stones"));
    ExpectTrue(grainMargin->isEnvironmentalElement("common grain strips"));
    ExpectTrue(berryHedge->isEnvironmentalElement("blackberry bramble"));
}

void OelthirResidentsAndPilgrimAppearAtTheShrine()
{
    mapping residents = ([
        "/areas/eledhel/south-rural-route-16/3x2.c": "Sileth",
        "/areas/eledhel/south-rural-route-16/5x2.c": "Tharil",
        "/areas/eledhel/south-rural-route-16/12x2.c": "Dairwen"
    ]);

    foreach (string path, string name in residents)
    {
        object room = clone_object(path);
        int found = 0;

        Harvested += ({ room });
        move_object(Player, room);
        foreach (object resident in all_inventory(room))
        {
            if (resident != Player &&
                function_exists("isRealizationOfNpc", resident) &&
                resident->isRealizationOfNpc())
            {
                if (resident->id(name))
                {
                    found = 1;
                }
                Spawned += ({ resident });
            }
        }
        ExpectTrue(found, name + " is present at " + path);
    }
}

void OelthirBlackberriesAreSeasonallyHarvestable()
{
    object field = load_object(
        "/areas/eledhel/south-rural-route-16/2x2.c");
    object environment = getService("environment");
    int originalDay = environment->currentDay();

    move_object(Player, field);
    environment->setDay(20);
    ExpectFalse(objectp(field->harvestResource("blackberry", Player)));
    environment->setDay(260);
    object berry = field->harvestResource("blackberry", Player);
    ExpectTrue(objectp(berry));
    Harvested += ({ berry });
    environment->setDay(originalDay);
}
