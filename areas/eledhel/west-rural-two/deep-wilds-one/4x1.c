//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The eastern rim of the Long Sink");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/beech-stand.c", "north");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-one/3x1.c");
    addExit("east",
        "/areas/eledhel/west-rural-two/deep-wilds-two/0x1.c");
}
