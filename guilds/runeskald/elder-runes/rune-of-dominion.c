//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Dominion");
    addSpecification("source", "runeskald");
    addSpecification("description", "The pinnacle of body-rune inscription. "
        "The runeskald covers themselves in overlapping dominion runes, "
        "boosting all primary attributes and granting a powerful bonus "
        "to attack, damage, defense, and recovery.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 25]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-of-mastery.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/elder-runes/rune-aegis.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of dominion");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::cover## themselves in glowing dominion runes, radiating overwhelming runic might.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 30);

    addSpecification("bonus strength", 2);
    addSpecification("bonus intelligence", 2);
    addSpecification("bonus constitution", 2);
    addSpecification("bonus attack", 5);
    addSpecification("bonus damage", 5);
    addSpecification("bonus armor class", 6);
    addSpecification("bonus heal hit points", 4);
    addSpecification("duration", 20);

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
            "rate": 0.10
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/elder-runes/rune-of-mastery.c",
            "name": "Rune of Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.30
        ])
    }));
}
