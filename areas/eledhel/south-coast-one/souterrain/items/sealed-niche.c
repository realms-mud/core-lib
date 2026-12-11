//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("sealed niche");
    addAlias("niche");
    addDescriptionTemplate("a sealed niche in the old stonework");
    addItemTemplate("A fitted capstone seals a recess in the wall. The "
        "mortar is older than the cheese house, and the niche has not "
        "been disturbed.");
    addSomeLightDescriptionTemplate("a sealed niche in the wall");
    addDimLightDescriptionTemplate("a capstone fitted into the wall");
}
