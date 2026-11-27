//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addItem("/lib/environment/items/objects/field-stretcher.c", "west");
    addItem("/lib/environment/items/lighting/lantern.c", "east");
    addDecorator("village road corner SE");
    addObject("/areas/ethyl-tirath/camp/characters/camp-medic.c");
    addExit("south", "/areas/ethyl-tirath/camp/7x5.c");
    addExit("east", "/areas/ethyl-tirath/city/18x6.c");
}
