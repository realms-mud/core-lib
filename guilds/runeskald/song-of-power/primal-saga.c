//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Primal Saga");
    addSpecification("source", "runeskald");
    addSpecification("description", "The greatest song in the runeskald's "
        "repertoire: the primal saga channels the raw power of creation "
        "itself, granting tremendous bonuses to all combat and recovery "
        "statistics.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 22]));
    addPrerequisite("/guilds/runeskald/song-of-power/elder-saga.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/song-of-dominance.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing primal saga");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the primal saga, voice resonating with the power of creation itself.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 30);

    addSpecification("bonus attack", 8);
    addSpecification("bonus damage", 8);
    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 5);
    addSpecification("bonus heal hit points", 4);
    addSpecification("bonus heal stamina", 4);
    addSpecification("bonus heal spell points", 4);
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
            "rate": 0.10
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/song-of-power/elder-saga.c",
            "name": "Elder Saga",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.30
        ])
    }));
}
