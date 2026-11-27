//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/hallway.c");
    setShortDescription("The museum's storeroom and narrow roof walk");
    setAdditionalLongDescription("A ladder reaches this cramped service "
        "space above the harbor gallery. Cases and packing crates line "
        "one wall; the roof walk passes beside the skylight so a keeper "
        "can clear leaves and check its frame.");
    addItem("/lib/environment/items/furniture/chest.c", "west");
    addItem("/lib/environment/items/objects/packing-crate.c", "east");
    addItem("/areas/eledhel/northern-city/museum/items/"
        "cracked-skylight.c", "north");
    addObject("/areas/eledhel/northern-city/museum/characters/grubb.c");
    addExit("down", "/areas/eledhel/northern-city/museum/2x0.c");
}
