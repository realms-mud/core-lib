//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("village road corner SW");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/marine/fish-cleaning-table.c", "east");
    addExit("south", "/areas/arthellyn/grounds/6x6.c");
    addExit("west", "/areas/arthellyn/grounds/5x5.c");
}
