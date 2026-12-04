//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune Aegis");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald inscribes a full-body "
        "aegis pattern of interlocking ward-runes, greatly boosting "
        "defense and resistance to all damage types.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 20]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-of-resilience.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune aegis");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::weave## an intricate aegis of interlocking ward-runes across their body.");

    addSpecification("spell point cost", 50);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus armor class", 8);
    addSpecification("bonus soak", 5);
    addSpecification("bonus hit points", 30);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-of-fortitude.c",
            "name": "Rune of Fortitude",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
