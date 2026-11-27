//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    setShortDescription("The warden's room, with the toll ledger and lane map");
    addFeature("/lib/environment/features/floors/wood-floor.c");
    addItem("/lib/environment/items/furniture/desk.c", "west");
    addItem("/areas/eledhel/west-rural/wendbridge/items/toll-ledger.c",
        "west");
    addItem("/areas/eledhel/west-rural/wendbridge/items/lane-map.c",
        "north");
    addObject("/areas/items/books/the-tide-chronicle.c");
    addItem("/areas/eledhel/west-rural/wendbridge/items/chapter-marker.c",
        "east");
    addObject("/areas/eledhel/west-rural/wendbridge/characters/ysolde.c");
    addDecorator("keep interior floor");

    addExit("south", "/areas/eledhel/west-rural/wendbridge/0x0.c");
    addExit("north", "/areas/eledhel/west-rural/wendbridge/0x2.c");
}
