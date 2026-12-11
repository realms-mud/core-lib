//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A hidden pen contains freshly re-marked cattle");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/iron-cotter-pin.c", "east");
    addExit("west", "/areas/eledhel/hadrath/old-muster-ground/1x2.c");
}
