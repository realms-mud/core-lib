//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/landforms/vale.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addDecorator("village cottage");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/10x7.c");
}
