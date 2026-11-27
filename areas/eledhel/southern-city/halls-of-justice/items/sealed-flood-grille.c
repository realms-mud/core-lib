//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("flood grille");
    addAlias("flood grille");
    addAlias("open flood grille");
    addAlias("grille");
    addAdjectives(({ "iron", "open", "rusted" }));
    addDescriptionTemplate("an ##Adjective## flood grille");
    addItemTemplate("The iron grille opens onto a maintained stair into "
        "the public Southern Drains. It can be closed against floodwater.");
    addSomeLightDescriptionTemplate(
        "an open iron flood grille leads down into the drains");
    addDimLightDescriptionTemplate(
        "an open flood grille is set into the stone");
}
