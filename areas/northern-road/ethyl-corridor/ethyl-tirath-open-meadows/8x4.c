//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner SE");
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/landforms/dell.c", "south");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "west");
    addNonCombatCreature(({ "white-tail deer" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x4.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x5.c");
}
