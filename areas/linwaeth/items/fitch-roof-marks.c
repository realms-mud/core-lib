//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Fitch's roof marks");
    addAlias("chalked roof marks");
    addDescriptionTemplate("small chalk arrows on the roof tiles");
    addItemTemplate("The arrows avoid loose tiles and point toward "
        "the ridge. One stops short of the freight shed, where the "
        "view is good but a face would be easy to spot.");
    addSomeLightDescriptionTemplate("small chalk arrows on the tiles");
    addDimLightDescriptionTemplate("pale marks along the roofline");
}
