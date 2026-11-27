//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/gate-house.c");
    setShortDescription("The toll-house entry at Wendbridge");
    addFeature("/lib/environment/features/floors/wood-floor.c");
    addItem("/lib/environment/items/furniture/counter.c", "west");
    addDecorator("keep interior floor");

    addExit("south", "/areas/eledhel/west-rural/14x5.c");
    addExit("north", "/areas/eledhel/west-rural/wendbridge/0x1.c");
}
