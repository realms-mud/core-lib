//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/ashgate-ford/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The ford's water-mark alcove");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("ruined interior floor");
    addClue("silt line", "inspectSiltLine",
        "A fresh brown silt line crosses the old water marks above the "
        "ford's present level. Gravel has gathered below it against the "
        "roadside stones.");
    addClue("repair slate", "readRepairSlate",
        "A sliver of slate lists the gauge's last measured height from "
        "two winters ago. A later note says the channel was cleared, but "
        "the marker was never checked again.");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x1.c");
}
