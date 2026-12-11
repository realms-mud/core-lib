//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The Werric stables");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/feeding-trough.c", "north");
    addItem("/lib/environment/items/objects/hitching-post.c", "west");
    addObject("/areas/linwaeth/characters/davy-turner.c");
    addExit("north", "/areas/linwaeth/werric-chapter-house/0x0.c");
    addExit("east", "/areas/linwaeth/werric-chapter-house/1x1.c");
}
