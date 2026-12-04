//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Power");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald inscribes a power rune "
        "on their weapon arm, increasing attack and damage for its duration.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 13]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-of-clarity.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of power");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::inscribe## a power rune on their weapon arm, crackling with force.");

    addSpecification("spell point cost", 30);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);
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
            "name": "strength",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-of-warding.c",
            "name": "Rune of Warding",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
