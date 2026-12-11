//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addItem("/lib/environment/items/objects/hunter-shelter.c", "south");
    addItem("/lib/environment/items/lighting/camp-fire.c", "west");
    addDecorator("village cottage");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/8x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x8.c");
}
