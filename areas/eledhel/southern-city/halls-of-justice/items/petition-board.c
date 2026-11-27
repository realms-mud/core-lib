//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("petition board");
    addAlias("board");
    addAlias("public petition board");
    addAdjectives(({ "oak", "public", "crowded", "official" }));
    addDescriptionTemplate(
        "a ##Adjective## petition board covered with civic notices");
    addItemTemplate("The board carries a public notice about Tobin's "
        "broken cart wheel and the disputed cargo. The posting asks "
        "visitors to gather evidence, not to decide the claim themselves.");
    addSomeLightDescriptionTemplate(
        "a petition board displays a notice about a broken cart wheel");
    addDimLightDescriptionTemplate(
        "a petition board hangs on the wall");
}
