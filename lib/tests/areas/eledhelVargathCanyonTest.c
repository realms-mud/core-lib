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
        "VargathCanyonYardAndTowersAreConnected",
        "VargathCanyonWarnsVisitorsAndKeepsItsFrontierLinks"
    }));
}

void VargathCanyonYardAndTowersAreConnected()
{
    object region = load_object(
        "/areas/eledhel/vargath-keep/canyon/region.c");
    object cartShed = region->getEnvironment("0x4");
    object buyersBench = region->getEnvironment("1x4");
    object office = region->getEnvironment("2x4");
    object westTower = region->getEnvironment("3x4");
    object eastTower = region->getEnvironment("4x4");
    int roomCount = 0;

    ExpectEq(15, region->regionLevel());
    ExpectTrue(objectp(cartShed));
    ExpectTrue(objectp(buyersBench));
    ExpectTrue(objectp(office));
    ExpectTrue(objectp(westTower));
    ExpectTrue(objectp(eastTower));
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
    ExpectEq(18, roomCount);

    ExpectEq("/areas/eledhel/vargath-keep/canyon/1x4.c",
        cartShed->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/0x4.c",
        buyersBench->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/2x4.c",
        buyersBench->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/1x4.c",
        office->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/3x4.c",
        office->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/2x4.c",
        westTower->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/4x4.c",
        westTower->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/3x4.c",
        eastTower->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/4x3.c",
        eastTower->getExitDirections()["default"]["north"]);

    ExpectTrue(cartShed->isEnvironmentalElement("wagon"));
    ExpectTrue(cartShed->isEnvironmentalElement("packing crate"));
    ExpectTrue(office->isEnvironmentalElement("ledger desk"));
    ExpectTrue(office->isEnvironmentalElement("book shelf"));
    ExpectTrue(westTower->isEnvironmentalElement("archery target"));
    ExpectTrue(eastTower->isEnvironmentalElement("archery target"));

    validateAuthoredRegions(({
        "/areas/eledhel/vargath-keep/canyon/region.c"
    }));
}

void VargathCanyonWarnsVisitorsAndKeepsItsFrontierLinks()
{
    object approach = load_object(
        "/areas/eledhel/vargath-keep/approach/4x2.c");
    object caveExit = load_object(
        "/areas/eledhel/vargath-keep/limestone-caves/4x2.c");
    object canyonEntry = load_object(
        "/areas/eledhel/vargath-keep/canyon/0x2.c");
    object foundryApproach = load_object(
        "/areas/eledhel/vargath-keep/canyon/2x2.c");
    object ledges = load_object(
        "/areas/eledhel/vargath-keep/canyon/3x2.c");
    object trapdoor = load_object(
        "/areas/eledhel/vargath-keep/canyon/4x2.c");
    object keepEntry = load_object(
        "/areas/eledhel/vargath-keep/keep-interior/0x2.c");

    ExpectEq(8,
        load_object("/areas/eledhel/vargath-keep/approach/region.c")
            ->regionLevel());
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/0x0.c",
        approach->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/0x2.c",
        caveExit->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/limestone-caves/4x2.c",
        canyonEntry->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/vargath-keep/keep-interior/0x2.c",
        trapdoor->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/vargath-keep/canyon/4x2.c",
        keepEntry->getExitDirections()["default"]["west"]);

    ExpectTrue(foundryApproach->isEnvironmentalElement(
        "restricted works notice"));
    ExpectTrue(ledges->isEnvironmentalElement("restricted works notice"));
}
