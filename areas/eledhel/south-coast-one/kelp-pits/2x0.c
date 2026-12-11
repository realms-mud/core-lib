//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    setShortDescription("Drying racks stand above the working shore");
    addDecorator("village square");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem(
        "/areas/eledhel/south-coast-one/kelp-pits/items/"
        "kelp-drying-racks.c");
    addItem(
        "/areas/eledhel/south-coast-one/kelp-pits/items/"
        "kelp-ash-sacks.c");
    addObject(
        "/areas/eledhel/south-coast-one/kelp-pits/characters/jory-keast.c");
    addExit("west", "/areas/eledhel/south-coast-one/kelp-pits/1x0.c");
}
