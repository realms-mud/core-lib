//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addDecorator("forest trail south-east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/trees/balsam-fir-stand.c", "west");
    addItem("/lib/environment/items/objects/milestone.c", "northwest");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x9.c");
}
