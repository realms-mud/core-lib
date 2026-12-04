//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rallying Cry");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald lets out a powerful "
        "rallying cry, boosting their own morale and granting a temporary "
        "bonus to stamina and hit points.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 2]));
    addPrerequisite("/guilds/runeskald/song-of-power/battle-saga.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "rallying cry");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::let## out a thundering rallying cry, shoulders squaring with renewed resolve.");

    addSpecification("spell point cost", 15);
    addSpecification("stamina point cost", 5);

    addSpecification("bonus hit points", 15);
    addSpecification("bonus stamina points", 15);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate": 0.04
        ])
    }));
}
