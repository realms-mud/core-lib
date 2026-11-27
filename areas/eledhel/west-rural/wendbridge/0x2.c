//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/guard-room.c");
    setShortDescription("The lantern tower and travellers' bunk");
    addFeature("/lib/environment/features/floors/wood-floor.c");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addItem("/lib/environment/items/furniture/bed.c", "west");
    addObject("/areas/eledhel/west-rural/wendbridge/characters/haskel.c");
    addDecorator("keep interior floor");

    addExit("south", "/areas/eledhel/west-rural/wendbridge/0x1.c");
}
