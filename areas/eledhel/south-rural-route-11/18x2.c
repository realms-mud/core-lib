//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/elm-stand.c", "north");
    addRandomCreature(({ "raccoon", "red squirrel" }));
    addExit("west", "/areas/eledhel/south-rural-route-11/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-11/19x2.c");
}
