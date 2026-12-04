//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/environment/eledhelCountrysideTest.c";

void Init()
{
    selectTestMethods(({ "RunSelectedTests" }));
}

void RunSelectedTests()
{
    runSelectedTests(({
        "SouthernCoastRegionsValidate",
        "SouthernCoastWeatherZonesAreMapped"
    }));
}

void SouthernCoastWeatherZonesAreMapped()
{
    object drove = load_object(
        "/areas/eledhel/south-coast-one/region.c");
    object headlands = load_object(
        "/areas/eledhel/south-coast-two/region.c");
    object cove = load_object(
        "/areas/eledhel/south-coast-two/cove-cave/region.c");

    ExpectEq("eledhel-headlands", drove->weatherZoneId());
    ExpectEq("eledhel-headlands", headlands->weatherZoneId());
    ExpectEq("eledhel-headlands", cove->weatherZoneId());
}
