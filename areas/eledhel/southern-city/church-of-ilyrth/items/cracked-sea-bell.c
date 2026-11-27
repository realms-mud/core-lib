//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cracked sea-bell");
    addAlias("sea-bell");
    addAdjectives(({ "old", "bronze", "cracked" }));
    addDescriptionTemplate("an ##Adjective## sea-bell");
    addItemTemplate("A bronze bell hangs in a timber frame above the nave. "
        "A hairline crack crosses its lip; the clapper has been wrapped "
        "with cloth so it will not ring until repaired.");
    addSomeLightDescriptionTemplate("a cracked bronze bell");
    addDimLightDescriptionTemplate("an old bell in a timber frame");
}
