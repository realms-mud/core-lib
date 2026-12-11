//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("The Werric practice yard");
    addDecorator("keep interior courtyard");
    addItem("/lib/environment/items/objects/hay-bale.c", "south");
    addItem("/areas/linwaeth/items/ironwood-practice-sword.c", "north");
    addObject("/areas/linwaeth/characters/sir-corin-vale.c");
    addExit("north", "/areas/linwaeth/werric-chapter-house/1x0.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/0x1.c");
    addExit("east", "/areas/linwaeth/werric-chapter-house/2x1.c");
}
