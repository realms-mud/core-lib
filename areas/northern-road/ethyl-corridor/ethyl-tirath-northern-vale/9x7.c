//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SW");
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/plants/common-kitchen-garden.c",
        "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/9x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/8x7.c");
}
