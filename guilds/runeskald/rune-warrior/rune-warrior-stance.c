//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune Warrior's Stance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald adopts the ancient rune "
        "warrior's combat stance, painted runes blazing across their body. "
        "Grants a sustained bonus to attack, damage, armor class, and soak.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 16]));
    addPrerequisite("/guilds/runeskald/rune-warrior/runic-whirlwind.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-resilience.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "rune warrior stance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::settle## into the ancient rune warrior's stance, runes blazing across their body.");

    addSpecification("stamina point cost", 25);
    addSpecification("spell point cost", 20);

    addSpecification("bonus attack", 5);
    addSpecification("bonus damage", 5);
    addSpecification("bonus armor class", 5);
    addSpecification("bonus soak", 4);
    addSpecification("duration", 15);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/rune-warrior/body-rune-mastery.c",
            "name": "Body Rune Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.30
        ])
    }));
}
