//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("rat tracks");
    addAlias("rat trail");
    addAlias("pawprints");
    addAdjectives(({ "small", "fresh", "muddy" }));
    addDescriptionTemplate("a line of ##Adjective## rat tracks");
    addItemTemplate("Many small pawprints cross the silt, but they "
        "converge on the old dry chamber rather than following the "
        "runoff. The trail is repeated and well-used.");
    addSomeLightDescriptionTemplate("small tracks crossing the silt");
    addDimLightDescriptionTemplate("a line of fresh pawprints");
}
