//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Living Mountain");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill provides the user with the ultimate expression of stone defense - the Guardian becomes a living mountain, utterly impossible to harm.");

    addPrerequisite("/guilds/guardian-of-khazurath/defense/fortress.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 47
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 2);
    addSpecification("bonus soak", 2);
    addSpecification("bonus armor class", 2);
    addSpecification("bonus hit points", 10);
    addSpecification("bonus constitution", 1);
}
