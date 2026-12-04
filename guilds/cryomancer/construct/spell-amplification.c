//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Spell Amplification");
    addSpecification("source", "cryomancer");
    addSpecification("description", "This research allows the cryomancer to amplify the power of their constructed spells.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "cryomancer",
            "value": 25
        ]));
    addPrerequisite("/guilds/cryomancer/construct/enhanced-focus.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Constructed Cryomancer Spells": 30,
    ]));
    addSpecification("affected research type", "percentage");
}
