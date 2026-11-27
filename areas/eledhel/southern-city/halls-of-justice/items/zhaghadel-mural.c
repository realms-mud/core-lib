//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Zhaghadel mural");
    addAlias("mural");
    addAdjectives(({ "old", "painted", "royal" }));
    addDescriptionTemplate("an ##Adjective## mural of Zhaghadel");
    addItemTemplate("The mural remembers the fallen and the broken "
        "crowns of Zhaghadel. Its pigments have faded, but the painted "
        "figures still face the open sky.");
    addSomeLightDescriptionTemplate(
        "an old mural depicts the fallen of Zhaghadel");
    addDimLightDescriptionTemplate("a faded mural covers the wall");
}
