//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior east T-intersection");
    setShortDescription("The lift's guide rail");
    addItem("/lib/environment/items/objects/rope-bundle.c", "east");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addInvestigationClue("guide rail grit",
        "/areas/arthellyn/quests/lifts-last-pin.c", "checkGuideRail",
        "Fine brown grit has collected where the guide rail meets the "
        "stone wall. The cage has dragged it downward, and the same "
        "grit catches under the worn pin.");
    addExit("east", "/areas/arthellyn/lift-interior/1x1.c");
    addExit("north", "/areas/arthellyn/lift-interior/0x2.c");
    addExit("south", "/areas/arthellyn/lift-interior/0x0.c");
}
