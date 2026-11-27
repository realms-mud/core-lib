//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior west alcove");
    setShortDescription("The lift counterweight well");
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    addItem("/lib/environment/items/objects/counterweight-assembly.c",
        "east");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addInvestigationClue("counterweight drift",
        "/areas/arthellyn/quests/lifts-last-pin.c",
        "checkCounterweight",
        "A chalk line on the counterweight is a finger-width below "
        "Corven's ledger mark. The lift has been settling unevenly.");
    addExit("west", "/areas/arthellyn/lift-interior/0x1.c");
}
