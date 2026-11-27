//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("Drainwarden's tally wall");
    addAlias("tally wall");
    addAlias("drain tally");
    addAdjectives(({ "chalk-marked", "damp", "old" }));
    addDescriptionTemplate("a ##Adjective## tally wall");
    addItemTemplate("Chalk flood marks and drainage shifts are dated "
        "beside each other. The oldest marks are carefully recopied.");
    addSomeLightDescriptionTemplate(
        "a chalk-marked wall of flood and drainage tallies");
    addDimLightDescriptionTemplate("a chalk-marked tally wall");
}
