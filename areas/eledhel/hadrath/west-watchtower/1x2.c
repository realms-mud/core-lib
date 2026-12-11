//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A low chamber marked by Wyn's small camp");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/lighting/camp-fire.c", "south");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/1x1.c");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/0x2.c");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/2x2.c");
}
