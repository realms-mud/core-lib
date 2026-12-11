//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "south");
    addItem("/lib/environment/items/marine/fishing-net.c", "west");
    addDecorator("village tree");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x7.c");
}
