//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("bread cache");
    addAlias("rat feed");
    addAlias("feeding place");
    addAdjectives(({ "dry", "hidden", "stale" }));
    addDescriptionTemplate("a ##Adjective## bread cache");
    addItemTemplate("Bread heels are tucked into a dry niche. Fresh "
        "crumbs and repeated rat bites show that the food is renewed "
        "deliberately. Nothing here identifies who leaves it.");
    addSomeLightDescriptionTemplate("a dry niche with bread crumbs");
    addDimLightDescriptionTemplate("a crumb-strewn niche");
}
