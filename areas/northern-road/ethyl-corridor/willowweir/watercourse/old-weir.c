//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/willowweir/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village road corner SE");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/willow-root.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/west-bank.c");
    addClue("weir setting", "inspectWeirSetting",
        "The weir board shows the lower crofts' evening turn before "
        "the orchard's brief morning flow. The marked order has not "
        "been altered.");
}
