//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune Crafting");
    addSpecification("source", "runeskald");
    addSpecification("description", "This skill provides the user with the "
        "foundational knowledge of runeskaldic craft: how to carve, "
        "charge, and bind power into rune-stones.");
    addSpecification("research type", "tree root");
}
