//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("raised drain shelf");
    addAlias("dry shelf");
    addAdjectives(({ "raised", "dry", "stone" }));
    addDescriptionTemplate("a ##Adjective## shelf above the channel");
    addItemTemplate("A narrow stone shelf holds spare channel tools above "
        "the runoff. It is dry and open to the passage.");
    addSomeLightDescriptionTemplate(
        "a raised shelf of tools above the drainage channel");
    addDimLightDescriptionTemplate("a narrow dry shelf");
}
