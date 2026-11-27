//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/willowweir/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/furniture/table.c", "west");
    addDecorator("keep interior floor");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x1.c");
    addClue("press ledger", "readPressLedger",
        "A dated entry records the orchard outlet being shut after pressing. "
        "The following inspection noted no leak at the gate and no change "
        "to the water turn.");
}
