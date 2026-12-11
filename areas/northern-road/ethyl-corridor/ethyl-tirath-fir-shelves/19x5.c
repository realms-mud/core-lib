//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SE");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/water/shallow-ford.c", "none");
    addFeature("/lib/environment/features/water/stream.c", "west");
    addItem("/lib/environment/items/objects/paired-climbing-ropes.c", "north");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/20x5.c");
}
