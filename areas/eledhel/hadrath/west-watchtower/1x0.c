//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A narrow gallery with a fallen arrow slit");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/ladder.c", "north");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/2x0.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/1x1.c");
}
