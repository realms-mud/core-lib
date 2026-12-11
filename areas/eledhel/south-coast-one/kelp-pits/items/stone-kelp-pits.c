//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("stone kelp pits");
    addAlias("kelp pits");
    addDescriptionTemplate("shallow stone pits above the tide line");
    addItemTemplate("The shallow pits are lined with fitted stones, "
        "ready for burning gathered kelp.");
    addSomeLightDescriptionTemplate("shallow stone pits above the shore");
    addDimLightDescriptionTemplate("dark stone pits cut into the shelf");
}
