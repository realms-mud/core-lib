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
        "VargathApproachKeepsItsFrontierRouteAndTollStory"
    }));
}

void VargathApproachKeepsItsFrontierRouteAndTollStory()
{
    object region = load_object(
        "/areas/eledhel/vargath-keep/approach/region.c");
    object entry = region->getEnvironment("0x2");
    object foothills = region->getEnvironment("1x2");
    object gully = region->getEnvironment("2x2");
    object shelf = region->getEnvironment("2x1");
    object sentry = region->getEnvironment("3x2");
    object pine = region->getEnvironment("3x1");
    object shaft = region->getEnvironment("4x2");
    object pike = clone_object(
        "/areas/eledhel/vargath-keep/approach/characters/pike.c");
    int roomCount = 0;

    Spawned += ({ pike });

    ExpectEq(8, region->regionLevel());
    ExpectEq(5, region->xDimension());
    ExpectEq(5, region->yDimension());
    for (int x = 0; x < region->xDimension(); x++)
    {
        for (int y = 0; y < region->yDimension(); y++)
        {
            mapping coordinate = region->coordinateToMapping(x, y);
            if (mappingp(coordinate) && coordinate["is placed"])
            {
                roomCount++;
            }
        }
    }
    ExpectEq(7, roomCount);

    ExpectEq("/areas/eledhel/north-road/0x2.c",
        entry->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/1x2.c",
        entry->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/0x2.c",
        foothills->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/2x2.c",
        foothills->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/1x2.c",
        gully->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/3x2.c",
        gully->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/2x1.c",
        gully->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/2x2.c",
        shelf->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/2x2.c",
        sentry->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/4x2.c",
        sentry->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/3x1.c",
        sentry->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/3x2.c",
        pine->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/3x2.c",
        shaft->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/0x0.c",
        shaft->getExitDirections()["default"]["down"]);

    ExpectTrue(sentry->isEnvironmentalElement("concession toll board"));
    ExpectTrue(pike->hasTopic("the toll") > -1);
    ExpectTrue(pike->hasTopic("Skarrow") > -1);
    ExpectTrue(pike->hasTopic("the families") > -1);

    validateAuthoredRegions(({
        "/areas/eledhel/vargath-keep/approach/region.c"
    }));
}
