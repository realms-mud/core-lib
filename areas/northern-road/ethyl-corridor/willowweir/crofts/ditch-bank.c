//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/ethyl-corridor/willowweir/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/low-bridge.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowweir/crofts/bean-row.c");
    addClue("washed bank", "inspectDitchBank",
        "A shallow washout cuts beneath the turf on the lower side. "
        "Water has been slipping through the bank before it reaches "
        "the bean rows; there are no fresh tool marks.");
}
