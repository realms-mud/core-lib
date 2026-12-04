//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Arcane Precision");
    addSpecification("source", "cryomancer");
    addSpecification("description", "This research teaches the cryomancer to construct spells with arcane precision.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "cryomancer",
            "value": 41
        ]));
    addPrerequisite("/guilds/cryomancer/construct/spell-mastery.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Constructed Cryomancer Spells": 35,
    ]));
    addSpecification("affected research type", "percentage");
}
