//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addDecorator("village road corner SE");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/willow-bank.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/west-bank.c");
}
