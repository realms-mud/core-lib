//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "south");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addDecorator("path");
    addExit("east", "/areas/ethyl-tirath/city/14x4.c");
    addExit("north", "/areas/ethyl-tirath/city/magistrate/0x1.c");
}
