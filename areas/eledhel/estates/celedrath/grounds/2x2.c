//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The Celedrath manor yard");
    addDecorator("farm track intersection");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addExit("east", "/areas/eledhel/estates/celedrath/grounds/1x2.c");
    addExit("north", "/areas/eledhel/estates/celedrath/grounds/2x1.c");
    addExitWithDoor("south",
        "/areas/eledhel/estates/celedrath/manor-interior/2x0.c",
        "/lib/environment/doors/plank-door.c");
    addExit("west", "/areas/eledhel/estates/celedrath/grounds/3x2.c");
}
