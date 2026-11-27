//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("Evenholt's outer boundary");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/trees/beech-stand.c", "south");
    addExit("west",
        "/areas/eledhel/west-rural-two/deep-wilds-two/3x1.c");
    addExit("east", "/areas/evenholt/grounds/0x4.c");
}
