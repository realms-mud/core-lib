//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The old cookhouse holds a bed of fresh ash");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/lighting/camp-fire.c", "south");
    addExit("north", "/areas/eledhel/hadrath/old-muster-ground/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/old-muster-ground/1x1.c");
}
