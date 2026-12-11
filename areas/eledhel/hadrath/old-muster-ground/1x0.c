//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A line of overgrown horse ties borders the pens");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/wooden-fence.c", "north");
    addExit("west", "/areas/eledhel/hadrath/old-muster-ground/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/old-muster-ground/2x0.c");
    addExit("south", "/areas/eledhel/hadrath/old-muster-ground/1x1.c");
}
