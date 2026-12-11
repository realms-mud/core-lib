//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The tack room where the village's tenure horses rest");
    addDecorator("keep interior floor");
    addObject("/areas/eledhel/hadrath/characters/lowri.c");
    addItem("/lib/environment/items/objects/hitching-post.c", "west");
    addItem("/lib/environment/items/furniture/rack.c", "east");
    addExit("north", "/areas/eledhel/hadrath/stag-well/0x0.c");
}
