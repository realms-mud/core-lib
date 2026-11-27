//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/courtyard.c");
    addDecorator("floor");
    addFeature("/areas/eledhel/southern-city/physic-garden/"
        "physic-herb-beds.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addExit("south", "/areas/eledhel/southern-city/3x5.c");
    addExit("east", "/areas/eledhel/southern-city/physic-garden/1x0.c");
}
