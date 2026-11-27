//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c",
        "center");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");
    addDecorator("village road corner SE");
    addExit("south", "/areas/ethyl-tirath/camp/0x4.c");
    addExit("east", "/areas/ethyl-tirath/camp/1x5.c");
}
