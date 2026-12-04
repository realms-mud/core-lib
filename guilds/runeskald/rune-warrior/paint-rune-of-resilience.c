//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Resilience");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald covers their body with "
        "overlapping runes of resilience, temporarily improving hit point "
        "recovery and granting a bonus to maximum hit points.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 8]));
    addPrerequisite("/guilds/runeskald/rune-warrior/body-rune-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of resilience");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::cover## their body in resilience runes, wounds knitting more quickly.");

    addSpecification("stamina point cost", 18);
    addSpecification("spell point cost", 12);

    addSpecification("bonus hit points", 25);
    addSpecification("bonus heal hit points", 3);
    addSpecification("duration", 10);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.07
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
            "rate": 1.20
        ])
    }));
}
