//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("garden dye sump");
    addAlias("dye sump");
    addAlias("sump");
    addAdjectives(({ "plank-covered", "stained", "shallow" }));
    addDescriptionTemplate("a ##Adjective## sump");
    addItemTemplate("A fresh plank diverts the garden runoff. The old "
        "joint has room for a fitted sluice that would share the flow.");
    addSomeLightDescriptionTemplate(
        "a plank-covered sump stained with garden dyes");
    addDimLightDescriptionTemplate("a stained sump beneath a loose plank");
}
