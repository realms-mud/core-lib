//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The entry to the old muster-ground pens");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");
    addExit("up", "/areas/eledhel/hadrath/watchlands/13x9.c");
    addExit("east", "/areas/eledhel/hadrath/old-muster-ground/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/old-muster-ground/0x1.c");
}
