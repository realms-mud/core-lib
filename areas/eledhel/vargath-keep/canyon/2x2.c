//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail intersection");
    setShortDescription("Blocky runes circle the northern face; a notice "
        "marks the foundry beyond as restricted");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/quarries/bauxite.c", "northeast");
    addFeature("/lib/environment/features/quarries/basalt.c", "southeast");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/areas/eledhel/vargath-keep/items/"
        "restricted-works-notice.c", "north");
    addExit("west", "/areas/eledhel/vargath-keep/canyon/1x2.c");
    addExit("east", "/areas/eledhel/vargath-keep/canyon/3x2.c");
    addExit("north", "/areas/eledhel/vargath-keep/canyon/2x1.c");
    addExit("south", "/areas/eledhel/vargath-keep/canyon/2x3.c");
}
