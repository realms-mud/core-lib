//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addFeature("/lib/environment/features/floors/flagstone-floor.c",
        "center");
    addItem("/lib/environment/items/objects/sundial.c", "south");
    addDecorator("road intersection");
    addExit("south", "/areas/ethyl-tirath/city/12x5.c");
    addExit("north", "/areas/ethyl-tirath/city/12x3.c");
    addExit("west", "/areas/ethyl-tirath/city/11x4.c");
    addExit("east", "/areas/ethyl-tirath/city/13x4.c");
}
