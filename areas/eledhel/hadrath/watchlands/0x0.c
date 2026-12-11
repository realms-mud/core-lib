//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The King's Road enters Hadrath's north field.");
    addDecorator("village road T-east");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("north", "/areas/eledhel/south-rural-route-08/18x2.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/0x1.c");
}
