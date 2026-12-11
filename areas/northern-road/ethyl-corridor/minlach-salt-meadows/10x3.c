//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The last dry rise before the Ninefold");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addFeature("/lib/environment/features/water/pond.c", "west");
    addDecorator("village road corner NE");
    setEncounterLevel(2);
    addRandomCreature(({ "otter", "red fox" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x2.c");
}
