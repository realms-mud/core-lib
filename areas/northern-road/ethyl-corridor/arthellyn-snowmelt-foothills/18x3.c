//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/landforms/promontory.c", "north");
    addItem("/lib/environment/items/objects/kingdom-relief-map.c", "west");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/characters/"
        "tovan-reth.c");
    addDecorator("village tree");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x4.c");
}
