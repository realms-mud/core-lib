//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune Ward");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald traces a ward-rune on "
        "their body, granting a modest defensive bonus for a short time.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 2]));
    addPrerequisite("/guilds/runeskald/elder-runes/inscribe-rune.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune ward");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## a glowing ward-rune onto their skin.");

    addSpecification("spell point cost", 15);
    addSpecification("stamina point cost", 5);

    addSpecification("bonus armor class", 3);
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
            "rate": 0.04
        ])
    }));
}
