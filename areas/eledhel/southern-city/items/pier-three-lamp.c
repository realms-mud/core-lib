//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("pier three lamp");
    addAlias("pier lamp");
    addAlias("lantern");
    addAdjectives(({ "weathered", "harbor", "iron-framed" }));
    addDescriptionTemplate("a ##Adjective## pier lamp");
    addItemTemplate("An iron-framed lantern stands at the end of the pier. "
        "Its glass is clear and the wick has been trimmed recently.");
    addSomeLightDescriptionTemplate("a clean harbor lamp at the pier end");
    addDimLightDescriptionTemplate("a weathered iron lantern");
}
