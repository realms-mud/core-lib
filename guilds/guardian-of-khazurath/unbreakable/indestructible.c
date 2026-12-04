//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Indestructible");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill provides the user with "
        "knowledge of being indestructible - a body and will so hardened "
        "that conventional harm cannot break them.");

    addPrerequisite("/guilds/guardian-of-khazurath/unbreakable/last-stand.c",
        (["type":"research"]));

    addPrerequisite("level",
        (["type":"level",
            "guild" : "Guardian of Khazurath",
            "value" : 45
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 3);
    addSpecification("bonus soak", 3);
    addSpecification("bonus hit points", 30);
}
