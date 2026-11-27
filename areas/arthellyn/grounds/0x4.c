//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village keep gate");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addItem("/lib/environment/items/objects/flagpole.c", "west");
    addExit("east", "/areas/arthellyn/grounds/1x4.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x0.c");
}
