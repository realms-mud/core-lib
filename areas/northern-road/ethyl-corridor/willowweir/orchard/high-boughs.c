//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addDecorator("village road corner SW");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/bee-border.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/stone-trough.c");
}
