//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Naming wall");
    addAlias("names");
    addAlias("drowned names");
    addAdjectives(({ "pale", "stone", "weathered" }));
    addDescriptionTemplate("a ##Adjective## Naming wall");
    addItemTemplate("Names of sailors lost at sea are cut into the pale "
        "stone. A clean space is left at the end of each line for names "
        "not yet carried home.");
    addSomeLightDescriptionTemplate("names cut into pale stone");
    addDimLightDescriptionTemplate("a weathered wall of names");
}
