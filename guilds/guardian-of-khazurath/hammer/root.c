//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Hammer Mastery");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill provides the user with the "
        "basic knowledge of hammer combat as practiced by the Guardians "
        "of Khazurath.");

    addSpecification("limited by", (["equipment": ({ "hammer" })]));

    addSpecification("scope", "self");
    addSpecification("research type", "tree root");
    addSpecification("bonus attack", 1);
}
