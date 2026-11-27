//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/well-travelled-path.c",
        "center");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addDecorator("village east-west road");
    addExit("west", "/areas/ethyl-tirath/approach/12x4.c");
    addExit("east", "/areas/ethyl-tirath/approach/14x4.c");
}
