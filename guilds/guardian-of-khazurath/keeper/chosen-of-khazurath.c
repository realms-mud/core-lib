//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Chosen of Khazurath");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill provides the user with the ultimate keeper knowledge - the status of Khazurath's chosen. The mountain itself fights beside them, and no enemy can stand long in their presence.");

    addPrerequisite("/guilds/guardian-of-khazurath/keeper/ancient-presence.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 70
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 5);
    addSpecification("bonus soak", 4);
    addSpecification("bonus attack", 9);
    addSpecification("bonus damage", 8);
    addSpecification("bonus hit points", 40);
    addSpecification("bonus constitution", 3);
}
