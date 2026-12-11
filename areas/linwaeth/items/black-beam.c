//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("black beam");
    addAlias("scorched beam");
    addDescriptionTemplate("a scorched beam wedged above the old floor");
    addItemTemplate("The great beam is blackened by an old fire. Its "
        "lower edge has shifted, leaving a narrow gap above the floor "
        "where the old cellar hatch is set.");
    addSomeLightDescriptionTemplate(
        "a scorched beam creaks above the old cellar hatch");
    addDimLightDescriptionTemplate("a dark beam hangs over the floor");
}
