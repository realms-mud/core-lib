//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("ironwood blanks");
    addAlias("practice-sword blanks");
    addDescriptionTemplate("a stack of ironwood practice-sword blanks");
    addItemTemplate("The blanks came from Aelwen Wood. Their grain is "
        "straight, but each has a knot that will need to be accounted for "
        "when the sword is turned.");
    addSomeLightDescriptionTemplate(
        "ironwood blanks rest beside the armory rack");
    addDimLightDescriptionTemplate("a stack of dark wood lies in the rack");
}
