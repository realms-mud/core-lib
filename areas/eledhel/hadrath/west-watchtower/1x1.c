//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A split landing where the tower stair fell away");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/ladder.c", "northeast");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/1x0.c");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/0x1.c");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/2x1.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/1x2.c");
}
