//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("forest trail east");
    setInterior("/lib/environment/interiors/workshop.c");
    addItem("/lib/environment/items/marine/barrel-of-tar.c", "north");
    addItem("/lib/environment/items/marine/coiled-rope.c", "east");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "dorin-rell.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x3.c");
}
