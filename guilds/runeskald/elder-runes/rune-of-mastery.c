//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Mastery");
    addSpecification("source", "runeskald");
    addSpecification("description", "A rune of profound mastery inscribed "
        "across the runeskald's hands, improving the precision and power "
        "of all their runic attacks.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 17]));
    addPrerequisite("/guilds/runeskald/elder-runes/ancient-script.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of mastery");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::inscribe## a mastery rune across both hands, glowing with runic precision.");

    addSpecification("spell point cost", 40);
    addSpecification("stamina point cost", 15);

    addSpecification("bonus spellcraft", 3);
    addSpecification("bonus attack", 3);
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
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-of-power.c",
            "name": "Rune of Power",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
