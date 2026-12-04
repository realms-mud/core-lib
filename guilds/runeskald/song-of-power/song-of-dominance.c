//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Song of Dominance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a song of absolute "
        "dominance, granting powerful bonuses to all combat attributes "
        "while it is maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 16]));
    addPrerequisite("/guilds/runeskald/song-of-power/hymn-of-wrath.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/saga-of-the-hero.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing song of dominance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the song of dominance, voice blazing with invincible authority.");

    addSpecification("spell point cost", 50);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 6);
    addSpecification("bonus armor class", 5);
    addSpecification("bonus soak", 4);
    addSpecification("bonus strength", 2);
    addSpecification("duration", 25);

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
            "rate": 0.08
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/song-of-power/elder-saga.c",
            "name": "Elder Saga",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
