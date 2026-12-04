//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of the Berserker");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the ancient rune "
        "of the berserker across their body, granting massive bonuses to "
        "attack and damage at the cost of some defense.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 13]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-devastation.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke paint rune of the berserker");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::inscribe## the blazing rune of the berserker across their body, eyes going wild.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 14);

    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 6);
    addSpecification("penalty to armor class", 2);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
