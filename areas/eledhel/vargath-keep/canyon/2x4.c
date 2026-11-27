//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail T-north");
    setShortDescription("A counting shed holds the yard's honest sales ledger");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/records/ledger-desk.c", "north");
    addItem("/lib/environment/items/furniture/book-shelf.c", "south");
    addExit("north", "/areas/eledhel/vargath-keep/canyon/2x3.c");
    addExit("west", "/areas/eledhel/vargath-keep/canyon/1x4.c");
    addExit("east", "/areas/eledhel/vargath-keep/canyon/3x4.c");
}
