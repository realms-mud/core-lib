//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("Petra Locke's office in the cart yard");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addItem("/areas/linwaeth/items/cart-tally-board.c", "west");
    addInvestigationClue("cart tally board",
        "/areas/linwaeth/quests/kell-yard.c",
        "inspectYardTally",
        "The day book accounts for ordinary runs to Rhuendhen and "
        "Caddow Inlet. The unexplained night marks give dates, but no "
        "destinations or cargo descriptions.");
    addObject("/areas/linwaeth/characters/petra-locke.c");
    addExit("west", "/areas/linwaeth/kell-cart-yard/0x0.c");
    addExit("east", "/areas/linwaeth/kell-cart-yard/2x0.c");
    addExit("south", "/areas/linwaeth/kell-cart-yard/1x1.c");
}
