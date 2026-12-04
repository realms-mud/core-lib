//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Warding");
    addSpecification("source", "runeskald");
    addSpecification("description", "An improved ward-rune, channelling "
        "deeper elder rune knowledge for a meaningful increase to defense "
        "and resistance.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 5]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-sight.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of warding");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::carve## a deep rune of warding into their skin, pulsing with blue light.");

    addSpecification("spell point cost", 25);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus armor class", 5);
    addSpecification("bonus resist magical", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-ward.c",
            "name": "Rune Ward",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
