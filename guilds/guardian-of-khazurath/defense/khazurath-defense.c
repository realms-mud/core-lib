//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Khazurath Defense");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill represents the pinnacle defensive knowledge of Khazurath, combining perfect guard with impenetrable hide.");

    addPrerequisite("/guilds/guardian-of-khazurath/defense/unassailable.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 43
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 4);
    addSpecification("bonus soak", 3);
    addSpecification("bonus parry", 3);
    addSpecification("bonus hit points", 30);
}
