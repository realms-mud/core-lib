//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/mine.c");
    setShortDescription("A timbered cut descends beneath the red stream");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/crafts/mine-timber.c", "west");
    addExit("up", "/areas/eledhel/hadrath/watchlands/14x7.c");
    addExit("east", "/areas/eledhel/hadrath/red-ford-pits/1x0.c");
}
