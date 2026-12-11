//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The outcasts' fire circle");
    addDecorator("village road T-north");
    addItem("/lib/environment/items/lighting/camp-fire.c", "none");
    addItem("/areas/linwaeth/items/camp-goods-ledger.c", "west");
    addObject("/areas/linwaeth/characters/brannoc-half-hand.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addExit("north", "/areas/linwaeth/outcast-camp/1x0.c");
    addExit("west", "/areas/linwaeth/outcast-camp/0x1.c");
    addExit("east", "/areas/linwaeth/10x8.c");
}
