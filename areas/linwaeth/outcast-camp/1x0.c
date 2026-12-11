//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A lookout above Linwaeth's western track");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/linwaeth/outcast-camp/0x0.c");
    addExit("east", "/areas/linwaeth/outcast-camp/2x0.c");
    addExit("south", "/areas/linwaeth/outcast-camp/1x1.c");
}
