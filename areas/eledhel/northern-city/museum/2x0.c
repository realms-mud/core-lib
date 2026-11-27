//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/hallway.c");
    setShortDescription("The museum's harbor gallery");
    setAdditionalLongDescription("A retired ship's figurehead hangs "
        "beneath the broad skylight. The old paint is streaked below "
        "one eye, though the wood is dry in fair weather. A plain copy "
        "of the first crown rests in a case beside it.");
    addItem("/lib/environment/items/architecture/museum-display-case.c",
        "west");
    addItem("/lib/environment/items/marine/ships-figurehead.c", "north");
    addExit("west", "/areas/eledhel/northern-city/museum/1x0.c");
    addExit("up", "/areas/eledhel/northern-city/museum/2x1.c");
}
