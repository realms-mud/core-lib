//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("lamplighter's ladder");
    addAlias("lamp ladder");
    addAlias("roof ladder");
    addAdjectives(({ "folding", "hooked", "well-used" }));
    addDescriptionTemplate("a ##Adjective## lamplighter's ladder");
    addItemTemplate("The ladder's hooked top catches the gutter above "
        "the inn. It gives the lamplighter a safe way to reach the roof "
        "and the row's upper hooks.");
    addSomeLightDescriptionTemplate("a hooked ladder beside the inn");
    addDimLightDescriptionTemplate("the outline of a folding ladder");
}
