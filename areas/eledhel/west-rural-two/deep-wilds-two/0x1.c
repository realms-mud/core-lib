//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The Quiet Divide's western threshold");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/hemlock-stand.c", "north");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-one/4x1.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-two/1x1.c");
}
