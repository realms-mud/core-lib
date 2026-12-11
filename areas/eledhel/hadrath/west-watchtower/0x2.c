//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The collapsed sally passage ends at blocked stone");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/columns/ruined-pillar.c", "east");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/0x1.c");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/1x2.c");
}
