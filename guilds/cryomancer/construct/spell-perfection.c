//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Spell Perfection");
    addSpecification("source", "cryomancer");
    addSpecification("description", "This research represents the perfection of constructed cryomancer spells.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "cryomancer",
            "value": 49
        ]));
    addPrerequisite("/guilds/cryomancer/construct/arcane-precision.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Constructed Cryomancer Spells": 35,
    ]));
    addSpecification("affected research type", "percentage");
}
