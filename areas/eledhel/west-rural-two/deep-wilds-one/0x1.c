//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The Long Sink's western throat");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/hemlock-stand.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addExit("west", "/areas/eledhel/west-rural-two/24x4.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-one/1x1.c");
    addNonCombatCreature(({ "red fox", "white-tail deer" }));
}
