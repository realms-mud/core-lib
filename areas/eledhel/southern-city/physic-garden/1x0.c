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
        "physic-herb-beds.c", "north");
    addItem("/lib/environment/items/objects/sundial.c", "east");
    addItem("/lib/environment/items/crafts/seed-bin.c", "west");
    addExit("west", "/areas/eledhel/southern-city/physic-garden/0x0.c");
    addExit("north", "/areas/eledhel/southern-city/physic-garden/1x1.c");
}
