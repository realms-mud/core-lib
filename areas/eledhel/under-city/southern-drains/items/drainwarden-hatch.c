//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Drainwarden's street hatch");
    addAlias("street hatch");
    addAlias("drain hatch");
    addAdjectives(({ "iron", "public", "marked" }));
    addDescriptionTemplate("an ##Adjective## street hatch");
    addItemTemplate("The marked hatch opens onto the public street above. "
        "Its ladder is maintained by the Drainwardens.");
    addSomeLightDescriptionTemplate(
        "a marked street hatch with a ladder leading above");
    addDimLightDescriptionTemplate("a marked iron hatch");
}
