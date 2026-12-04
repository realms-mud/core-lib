//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Elder Rune Mastery");
    addSpecification("source", "runeskald");
    addSpecification("description", "This skill provides the user with the "
        "foundational knowledge of elder rune rituals: the binding of "
        "rune-stones into equipment and the channelling of rune energy "
        "as offensive power.");
    addSpecification("research type", "tree root");
}
