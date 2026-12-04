//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Spell Mastery");
    addSpecification("source", "cryomancer");
    addSpecification("description", "This research represents mastery of constructing cryomancer spells, greatly increasing their power.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "cryomancer",
            "value": 33
        ]));
    addPrerequisite("/guilds/cryomancer/construct/spell-amplification.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Constructed Cryomancer Spells": 30,
    ]));
    addSpecification("affected research type", "percentage");
}
