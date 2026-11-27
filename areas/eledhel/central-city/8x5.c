//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("A straight paved block on the west avenue");
    addObject("/areas/eledhel/central-city/characters/street-musician.c");

    addExit("north", "/areas/eledhel/central-city/8x4.c");
    addExit("west", "/areas/eledhel/central-city/7x5.c");
    addExit("east", "/areas/eledhel/central-city/9x5.c");
    addDecorator("road intersection");
}
