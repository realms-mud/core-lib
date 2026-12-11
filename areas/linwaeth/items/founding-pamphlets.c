//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("founding pamphlets");
    addAlias("Tobias's pamphlets");
    addDescriptionTemplate("a bundle of carefully folded founding pamphlets");
    addItemTemplate("The pamphlets compare Chronicle II's plain "
        "foundation entry with the verse in Bryleth Ascendant. Tobias "
        "has pencilled questions in the margins, not answers.");
    addSomeLightDescriptionTemplate(
        "pamphlets with two competing accounts of the town's founding");
    addDimLightDescriptionTemplate("a folded stack of marked papers");
}
