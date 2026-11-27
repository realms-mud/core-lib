//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/trees/birch-stand.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addDecorator("village tree");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x8.c");

    setEncounterLevel(3);
    addRandomCreature(({ "white-tail deer" }));
}
