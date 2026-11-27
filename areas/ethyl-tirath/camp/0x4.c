//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addDecorator("village road corner NE");
    addExit("east", "/areas/ethyl-tirath/approach/9x6.c");
    addExit("north", "/areas/ethyl-tirath/camp/0x5.c");
}
