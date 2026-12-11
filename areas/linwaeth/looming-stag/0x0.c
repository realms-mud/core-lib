//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/inn.c");
    setShortDescription("The stable behind the Looming Stag");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/feeding-trough.c", "north");
    addItem("/lib/environment/items/objects/hitching-post.c", "west");
    addItem("/lib/environment/items/objects/ladder.c", "east");
    addObject("/areas/linwaeth/characters/johan-younger.c");
    addExit("east", "/areas/linwaeth/looming-stag/1x0.c");
    addExit("south", "/areas/linwaeth/looming-stag/0x1.c");
    addExit("up", "/areas/linwaeth/market-rooftops/0x1.c");
}
