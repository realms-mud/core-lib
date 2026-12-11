//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("badger");
    addAlias("sleeping badger");
    addDescriptionTemplate("a badger curled beside the cold hearth");
    addItemTemplate("A badger sleeps in a hollow by the old hearth, "
        "untroubled by the cheese work in the rooms beyond.");
    addSomeLightDescriptionTemplate("a badger asleep by the hearth");
    addDimLightDescriptionTemplate("a small animal curled in a hollow");
}
