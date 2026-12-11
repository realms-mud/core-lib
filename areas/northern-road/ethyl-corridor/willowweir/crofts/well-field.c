//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "west");
    addItem("/lib/environment/items/objects/water-trough.c", "north");
    addDecorator("village road corner SE");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/drying-green.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/bean-row.c");
}
