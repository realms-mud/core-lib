//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/furniture/chest.c", "west");
    addDecorator("keep interior floor");
    addExit("up",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/press-yard.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x1.c");
}
