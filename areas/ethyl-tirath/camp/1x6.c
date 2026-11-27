//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addItem("/lib/environment/items/objects/clothesline.c", "north");
    addItem("/lib/environment/items/furniture/workbench.c", "west");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addDecorator("village road corner SE");
    addExit("south", "/areas/ethyl-tirath/camp/1x5.c");
    addExit("east", "/areas/ethyl-tirath/camp/2x6.c");
}
