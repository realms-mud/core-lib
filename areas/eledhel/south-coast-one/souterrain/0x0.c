//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("A low stair descends beneath the sheep holding");
    addItem(
        "/areas/eledhel/south-coast-one/souterrain/items/"
        "stone-lined-passage.c");
    addExit("up", "/areas/eledhel/south-coast-one/10x6.c");
    addExit("east", "/areas/eledhel/south-coast-one/souterrain/1x0.c");
}
