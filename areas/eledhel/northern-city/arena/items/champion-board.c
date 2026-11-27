//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("champion board");
    addAlias("bout board");
    addAdjectives(({ "painted", "scratched", "revised" }));
    addDescriptionTemplate("a ##Adjective## board listing arena champions");
    addItemTemplate("Kesta's name is painted over three older names. "
        "The fresh lettering is careful, but the erased marks remain "
        "visible beneath it.");
    addSomeLightDescriptionTemplate("a painted board of past arena "
        "champions, with Kesta's name most recently added");
    addDimLightDescriptionTemplate("a board hanging above the champions' "
        "box");
    addLowLightDescriptionTemplate("a broad board with faint lettering");
    addNearDarkDescriptionTemplate("a dark rectangle on the wall");
}
