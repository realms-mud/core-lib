//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Lantern Law board");
    addAlias("lantern law");
    addAlias("lamp board");
    addAdjectives(({ "painted", "weathered", "wooden" }));
    addDescriptionTemplate("a ##Adjective## Lantern Law board");
    addItemTemplate("The board says every inn on the row must hang a lit "
        "lantern from dusk until the midnight watch change. Small hooks "
        "list each keeper's mark; one hook has no name.");
    addSomeLightDescriptionTemplate("a painted board listing lantern law");
    addDimLightDescriptionTemplate("a wooden board with rows of small hooks");
}
