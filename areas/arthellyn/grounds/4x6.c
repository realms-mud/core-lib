//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road corner NW");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addItem("/lib/environment/items/objects/rope-bundle.c", "east");
    setShortDescription("The village rope-repair bench");
    addExit("north", "/areas/arthellyn/grounds/4x5.c");
    addExit("west", "/areas/arthellyn/grounds/3x6.c");
    addObject("/areas/arthellyn/characters/thessa.c");
}
