//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("stone-lined passage");
    addAlias("stone passage");
    addDescriptionTemplate("a low stone-lined passage");
    addItemTemplate("The passage is lined with close-fitted stones and "
        "stays cool beneath the sheep holding.");
    addSomeLightDescriptionTemplate("a low stone-lined passage");
    addDimLightDescriptionTemplate("stonework running into the dark");
}
