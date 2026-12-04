//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Elder Saga");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings one of the great "
        "elder sagas, a tale of a legendary hero's deeds. The sustained "
        "performance grants both a damage bonus and enhanced weapon skill "
        "to the singer.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 11]));
    addPrerequisite("singing",
        (["type": "skill", "value": 8]));
    addPrerequisite("/guilds/runeskald/song-of-power/battle-saga.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/war-chant.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing elder saga");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the great elder saga, voice swelling with ancient power.");

    addSpecification("spell point cost", 40);

    addSpecification("bonus damage", 5);
    addSpecification("bonus long sword", 3);
    addSpecification("bonus axe", 3);
    addSpecification("bonus hammer", 3);
    addSpecification("duration", 35);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/song-of-power/battle-saga.c",
            "name": "Battle Saga",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.04
        ])
    }));
}
