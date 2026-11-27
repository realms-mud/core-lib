//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("dead-letter box");
    addAlias("letter box");
    addDescriptionTemplate("a locked box for letters with no current address");
    addItemTemplate("Caranor keeps undelivered letters in sorted packets, "
        "waiting for a name, a family, or a better destination.");
    addNearDarkDescriptionTemplate("a narrow box fixed beside the gate");
    addLowLightDescriptionTemplate("a small locked box with a brass slot");
    addDimLightDescriptionTemplate("a wooden box labelled for dead letters");
    addSomeLightDescriptionTemplate("a locked box of undeliverable letters");
}
