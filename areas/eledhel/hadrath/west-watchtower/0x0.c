//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The roofless tower's north room, open to ravens");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/stone-pile.c", "west");
    addExit("east", "/areas/eledhel/hadrath/west-watchtower/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/0x1.c");
}
