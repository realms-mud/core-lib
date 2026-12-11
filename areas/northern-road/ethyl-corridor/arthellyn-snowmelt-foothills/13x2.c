//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village road corner SE");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x2.c");
}
