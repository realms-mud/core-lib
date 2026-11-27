//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/floors/cobblestone-floor.c",
        "center");
    addItem("/lib/environment/items/objects/clothesline.c", "north");
    addItem("/lib/environment/items/objects/rain-cistern.c", "west");
    addDecorator("1x1 building type 3");
    addExit("east", "/areas/ethyl-tirath/city/11x7.c");
}
