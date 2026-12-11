//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/elm-stand.c", "north");
    addItem("/lib/environment/items/objects/fox-tracks.c", "east");
    setEncounterLevel(5);
    addRandomCreature(({ "white-tail deer", "red fox" }));
    addExit("west", "/areas/eledhel/south-rural-route-17/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/3x2.c");
}
