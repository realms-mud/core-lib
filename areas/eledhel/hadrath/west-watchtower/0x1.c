//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The west tower's entry, blocked by a fallen beam");
    addDecorator("ruined interior floor");
    addObject("/areas/eledhel/hadrath/characters/wyn.c");
    addItem("/lib/environment/items/objects/ladder.c", "north");
    addExit("up", "/areas/eledhel/hadrath/watchlands/3x2.c");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/1x1.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/0x2.c");
}
