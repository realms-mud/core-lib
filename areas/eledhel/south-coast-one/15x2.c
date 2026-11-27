//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    setShortDescription("A net yard lies beside the hamlet's shore lane");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/marine/fishing-shack.c");
    addExit("west", "/areas/eledhel/south-coast-one/14x2.c");
    addExit("east", "/areas/eledhel/south-coast-one/kelp-pits/0x0.c");
}
