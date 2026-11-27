//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    addDecorator("cave south-west passage");
    setShortDescription("A scouts' cache holds a rope, shuttered lanterns, "
        "and a folded hide map marked with a small bird");
    addItem("/lib/environment/items/objects/rope-bundle.c", "west");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addExit("west", "/areas/eledhel/vargath-keep/limestone-caves/3x1.c");
    addExit("south", "/areas/eledhel/vargath-keep/limestone-caves/4x2.c");
}
