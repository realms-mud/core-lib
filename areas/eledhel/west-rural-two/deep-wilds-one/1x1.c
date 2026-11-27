//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The swallowed run");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/water/ravine-dry-creek.c",
        "south");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-one/0x1.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-one/2x1.c");
}
