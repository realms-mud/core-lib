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
    runSelectedTests(({ "SouthRuralRoute13IsIndividuallyAuthored" }));
}

void SouthRuralRoute13IsIndividuallyAuthored()
{
    object region = clone_object(
        "/areas/eledhel/south-rural-route-13/region.c");
    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(5, region->regionLevel());

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("/areas/eledhel/south-rural-route-13/%dx2.c",
            x);
        object room = region->getEnvironment(sprintf("%dx2", x));
        ExpectTrue(objectp(room), path);
        if (objectp(room))
        {
            ExpectTrue(member(inherit_list(room),
                "/lib/environment/environment.c") >= 0, path);
            ExpectEq(-1, member(inherit_list(room),
                "/areas/eledhel/southern-road/roadRoom.c"), path);
            mapping exits = room->getExitDirections()["default"];
            string west = x ?
                sprintf("/areas/eledhel/south-rural-route-13/%dx2.c",
                    x - 1) :
                "/areas/eledhel/southwest-rural-five/14x9.c";
            string east = x < 24 ?
                sprintf("/areas/eledhel/south-rural-route-13/%dx2.c",
                    x + 1) :
                "/areas/eledhel/south-rural-route-14/0x2.c";
            ExpectEq(east, exits["east"], path);
            if (!x)
            {
                ExpectEq("/areas/eledhel/southwest-rural-five/14x9.c",
                    exits["north"], path);
            }
            else
            {
                ExpectEq(west, exits["west"], path);
            }
            ExpectEq(2, sizeof(exits), path);
            mapping snapshot = room->buildRoomSnapshot();
            ExpectEq(1, sizeof(snapshot["terrain"]) +
                sizeof(snapshot["interior"]), path);
            ExpectTrue(sizeof(snapshot["features"]) > 0, path);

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

    object bog = region->getEnvironment("7x2");
    object forage = region->getEnvironment("20x2");
    object herder = region->getEnvironment("18x2");
    ExpectTrue(bog->isEnvironmentalElement("peat bog"));
    ExpectTrue(forage->isEnvironmentalElement("raspberry canes"));
    ExpectTrue(herder->isEnvironmentalElement("peat bog"));
    validateAuthoredRegions(({ "/areas/eledhel/south-rural-route-13/region.c" }));
    destruct(region);
}
