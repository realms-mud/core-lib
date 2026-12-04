//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Saga of the Hero");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a rising heroic saga, "
        "granting a sustained bonus to attack, damage, and constitution.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 9]));
    addPrerequisite("/guilds/runeskald/song-of-power/saga-of-the-fallen.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing saga of the hero");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the saga of the hero, voice swelling with heroic fire.");

    addSpecification("spell point cost", 30);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);
    addSpecification("bonus constitution", 2);
    addSpecification("duration", 30);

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
            "rate": 0.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/song-of-power/battle-saga.c",
            "name": "Battle Saga",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.15
        ])
    }));
}
