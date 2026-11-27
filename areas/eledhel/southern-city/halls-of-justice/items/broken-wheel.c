//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("broken wheel");
    addAlias("cart wheel");
    addAdjectives(({ "damaged", "wooden", "broken" }));
    addDescriptionTemplate("a ##Adjective## cart wheel");
    addItemTemplate("One spoke has split beneath the rim, but the hub "
        "is intact and bears a maker's mark. The damage alone does not "
        "show who caused the cargo loss.");
    addSomeLightDescriptionTemplate(
        "a broken cart wheel rests beside the petitioner");
    addDimLightDescriptionTemplate("a broken wheel lies on the floor");
}
