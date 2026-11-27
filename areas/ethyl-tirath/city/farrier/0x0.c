//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    addItem("/lib/environment/items/lighting/forge-fire.c", "north");
    addItem("/lib/environment/items/furniture/workbench.c", "east");
    addItem("/lib/environment/items/furniture/rack.c", "west");
    addDecorator("path");
    addObject("/areas/ethyl-tirath/city/characters/farrier.c");
    addExit("east", "/areas/ethyl-tirath/city/9x5.c");
}
