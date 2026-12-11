//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    setShortDescription("Stone pits cut into a shelf above the tide");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem(
        "/areas/eledhel/south-coast-one/kelp-pits/items/stone-kelp-pits.c");
    addObject(
        "/areas/eledhel/south-coast-one/kelp-pits/characters/"
        "jenifer-keast.c");
    addExit("west", "/areas/eledhel/south-coast-one/kelp-pits/0x0.c");
    addExit("east", "/areas/eledhel/south-coast-one/kelp-pits/2x0.c");
}
