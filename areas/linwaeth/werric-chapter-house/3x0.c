//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The entry gate room of the Werric chapter");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addExitWithDoor("east", "/areas/linwaeth/11x4.c",
        "/lib/environment/doors/plank-door.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/2x0.c");
    addExit("south", "/areas/linwaeth/werric-chapter-house/3x1.c");
}
