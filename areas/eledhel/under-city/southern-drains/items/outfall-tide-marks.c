//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("outfall tide marks");
    addAlias("tide marks");
    addAlias("salt marks");
    addAdjectives(({ "pale", "salt-stained", "uneven" }));
    addDescriptionTemplate("a set of ##Adjective## tide marks");
    addItemTemplate("Old salt lines mark several heights on the stone. "
        "They record past high water but do not predict the next tide.");
    addSomeLightDescriptionTemplate(
        "pale salt lines recording old high-water marks");
    addDimLightDescriptionTemplate("pale, uneven marks on the stone");
}
