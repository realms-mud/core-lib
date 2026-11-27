//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addItem("/lib/environment/items/objects/clothesline.c", "west");
    addDecorator("road");
    addExit("south", "/areas/ethyl-tirath/city/12x3.c");
    addExit("north", "/areas/ethyl-tirath/city/12x1.c");
    addExit("east", "/areas/ethyl-tirath/city/13x2.c");
}
