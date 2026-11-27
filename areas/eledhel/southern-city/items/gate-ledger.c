//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("south gate ledger");
    addAlias("gate ledger");
    addAlias("toll ledger");
    addAdjectives(({ "open", "leather-bound", "well-used" }));
    addDescriptionTemplate("an ##Adjective## gate ledger");
    addItemTemplate("Names, trades, tolls, and cart marks fill the pages. "
        "An old entry notes the war levy of 2941; a newer hand has "
        "questioned why it is still collected.");
    addSomeLightDescriptionTemplate(
        "an open gate ledger beside the portcullis controls");
    addDimLightDescriptionTemplate("a leather-bound gate ledger");
}
