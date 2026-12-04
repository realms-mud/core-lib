//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Fortitude");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald inscribes a fortitude rune "
        "over their heart, granting a bonus to maximum hit points and stamina "
        "recovery while it endures.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 10]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-shatter.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of fortitude");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::carve## a fortitude rune over their heart, flushed with enduring power.");

    addSpecification("spell point cost", 30);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus hit points", 20);
    addSpecification("bonus heal stamina", 2);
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
            "name": "constitution",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-of-warding.c",
            "name": "Rune of Warding",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.15
        ])
    }));
}
