//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("barred outfall");
    addAlias("outfall bars");
    addAlias("outfall gate");
    addAdjectives(({ "rusted", "heavy", "salt-stained" }));
    addDescriptionTemplate("a ##Adjective## outfall gate");
    addItemTemplate("The bars close the tide-run beyond this point. "
        "They cannot be opened from the drain side.");
    addSomeLightDescriptionTemplate(
        "a rusted gate blocking the salt-stained outfall");
    addDimLightDescriptionTemplate("a barred outfall");
}
