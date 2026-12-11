//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/landforms/cliff.c", "east");
    addFeature("/lib/environment/features/trees/pine-stand.c", "south");
    addFeature("/lib/environment/features/ore-veins/claimable-gold-vein.c",
        "center");
    addBuilding("/lib/environment/buildings/trades/mining-company.c", "north");
    addDecorator("hill trail west dead end");

    addExit("west", "/areas/argalen-keep/surrounding/15x4.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
}
