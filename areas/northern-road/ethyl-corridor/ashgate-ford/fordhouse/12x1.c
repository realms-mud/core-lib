//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/ashgate-ford/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The keeper's dry chamber");
    addItem("/lib/environment/items/furniture/table.c", "west");
    addDecorator("ruined interior floor");
    addClue("old gauge", "inspectOldGauge",
        "A bronze pin once held the ford marker against the wall. "
        "Its empty socket is worn on the lower edge, as if the marker "
        "has slipped toward the channel.");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/13x1.c");
}
