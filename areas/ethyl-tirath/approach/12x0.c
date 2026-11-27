//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "west");
    addItem("/lib/environment/items/objects/flagpole.c", "east");
    addDecorator("village keep gate");
    addExit("south", "/areas/ethyl-tirath/approach/12x1.c");
    addExit("north", "/areas/ethyl-tirath/city/12x9.c");
}
