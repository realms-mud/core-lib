//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A concealed slip opens onto the creek");
    addFeature("/lib/environment/features/water/stream.c");
    addDecorator("ruined interior south-west corner hallway");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x0.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/2x1.c");
}
