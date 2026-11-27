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
        "VargathLimestoneCavesHaveWarnedSumpAndScoutsCache",
        "VargathLimestoneCavesRetainTheirFrontierLinks"
    }));
}

void VargathLimestoneCavesHaveWarnedSumpAndScoutsCache()
{
    object region = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/region.c");
    object entrance = region->getEnvironment("0x0");
    object sump = region->getEnvironment("3x1");
    object cache = region->getEnvironment("4x1");
    object passage = region->getEnvironment("3x2");
    object waterfall = region->getEnvironment("4x2");
    int roomCount = 0;

    ExpectEq(15, region->regionLevel());
    ExpectTrue(objectp(sump));
    ExpectTrue(objectp(cache));
    ExpectTrue(entrance->isEnvironmentalElement("notice board"));
    ExpectTrue(sump->isEnvironmentalElement("calcite rib"));
    ExpectTrue(cache->isEnvironmentalElement("rope bundle"));
    ExpectTrue(cache->isEnvironmentalElement("lantern"));

    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/3x1.c",
        passage->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/3x2.c",
        sump->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x1.c",
        sump->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/3x1.c",
        cache->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x2.c",
        cache->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x1.c",
        waterfall->getExitDirections()["default"]["north"]);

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
    ExpectEq(11, roomCount);

    validateAuthoredRegions(({
        "/areas/eledhel/vargath-keep/limestone-caves/region.c"
    }));
}

void VargathLimestoneCavesRetainTheirFrontierLinks()
{
    object approach = load_object(
        "/areas/eledhel/vargath-keep/approach/4x2.c");
    object entrance = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/0x0.c");
    object waterfall = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/4x2.c");
    object canyon = load_object(
        "/areas/eledhel/vargath-keep/canyon/0x2.c");
    object constriction = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/3x2.c");
    object flowstone = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/3x3.c");
    object pool = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/4x3.c");

    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/0x0.c",
        approach->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/vargath-keep/approach/4x2.c",
        entrance->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/0x2.c",
        waterfall->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x2.c",
        canyon->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/3x3.c",
        constriction->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x3.c",
        flowstone->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x2.c",
        pool->getExitDirections()["default"]["north"]);
}
