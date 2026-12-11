//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Fitch's culvert stash");
    addAlias("Fitch's stash");
    addDescriptionTemplate("a dry bundle tucked behind a loose stone");
    addItemTemplate("The bundle holds chalk, two mismatched buttons, "
        "and a heel of bread wrapped in cloth. Nothing here bears a "
        "cart mark or connects to the wrecks.");
    addSomeLightDescriptionTemplate("a small cloth bundle in a dry niche");
    addDimLightDescriptionTemplate("a bundle tucked behind a loose stone");
}
