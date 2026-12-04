//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Wall of Khazurath");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill provides the user with the ultimate defensive knowledge of Khazurath - they become the wall itself, an impenetrable living barrier that nothing in creation can breach.");

    addPrerequisite("/guilds/guardian-of-khazurath/defense/living-mountain.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 70
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 3);
    addSpecification("bonus soak", 2);
    addSpecification("bonus parry", 2);
    addSpecification("bonus armor class", 2);
    addSpecification("bonus hit points", 30);
    addSpecification("bonus constitution", 3);
}
