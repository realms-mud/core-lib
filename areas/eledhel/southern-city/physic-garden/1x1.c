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
        "physic-herb-beds.c", "east");
    addItem("/lib/environment/items/crafts/specimen-jar.c", "south");
    addExit("south", "/areas/eledhel/southern-city/physic-garden/1x0.c");
}
