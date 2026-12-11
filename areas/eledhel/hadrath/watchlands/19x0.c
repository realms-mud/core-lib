//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "horse", "red fox" }));
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A rider's track ends at the eastern pasture fence.");
    addDecorator("village road corner SW");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/18x0.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/19x1.c");
}
