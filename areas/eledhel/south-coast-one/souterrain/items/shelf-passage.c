//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("shelf passage");
    addAlias("passage behind the shelves");
    addAlias("gap behind the shelves");
    addDescriptionTemplate("a narrow passage behind the cheese shelves");
    addItemTemplate("The gap opens into an older stone passage. Dust lies "
        "thick beyond the shelf line, except for the tracks of a small "
        "animal.");
    addSomeLightDescriptionTemplate("a narrow gap behind the shelves");
    addDimLightDescriptionTemplate("a dark break beyond the shelves");
}
