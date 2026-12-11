//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SW");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/8x4.c");
}
