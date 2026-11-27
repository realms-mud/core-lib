//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The listening cairn");
    addDecorator("forest trail south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addFeature("/lib/environment/features/trees/yew-stand.c", "west");
    addExit("south",
        "/areas/eledhel/west-rural-two/deep-wilds-two/1x1.c");
}
