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
    runSelectedTests(({ "SouthRuralRoute14IsIndividuallyAuthored" }));
}

void SouthRuralRoute14IsIndividuallyAuthored()
{
    object region = clone_object(
        "/areas/eledhel/south-rural-route-14/region.c");
    ExpectEq(25, region->xDimension());
    ExpectEq(5, region->yDimension());
    ExpectEq(5, region->regionLevel());

    for (int x = 0; x < 25; x++)
    {
        string path = sprintf("/areas/eledhel/south-rural-route-14/%dx2.c",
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
                sprintf("/areas/eledhel/south-rural-route-14/%dx2.c",
                    x - 1) :
                "/areas/eledhel/south-rural-route-13/24x2.c";
            string east = x < 24 ?
                sprintf("/areas/eledhel/south-rural-route-14/%dx2.c",
                    x + 1) :
                "/areas/eledhel/south-rural-route-15/0x2.c";
            ExpectEq(west, exits["west"], path);
            ExpectEq(east, exits["east"], path);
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

    object marsh = region->getEnvironment("10x2");
    object landing = region->getEnvironment("16x2");
    object forage = region->getEnvironment("23x2");
    ExpectTrue(marsh->isEnvironmentalElement("peat bog"));
    ExpectTrue(landing->isEnvironmentalElement("fishing net"));
    ExpectTrue(landing->isEnvironmentalElement("fishing shack"));
    ExpectTrue(forage->isEnvironmentalElement("blackberry bramble"));

    object approachEnd = load_object(
        "/areas/eledhel/south-rural-route-13/24x2.c");
    ExpectEq("/areas/eledhel/south-rural-route-14/0x2.c",
        approachEnd->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/south-rural-route-13/24x2.c",
        region->getEnvironment("0x2")->getExitDirections()
            ["default"]["west"]);
    validateAuthoredRegions(({ "/areas/eledhel/south-rural-route-14/region.c" }));
    destruct(region);
}
