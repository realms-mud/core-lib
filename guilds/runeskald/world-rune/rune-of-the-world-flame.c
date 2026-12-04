//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of the World-Flame");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald speaks the rune of the "
        "world-flame, wreathing their weapon in primordial fire. For the "
        "duration, all attacks deal additional fire damage and the "
        "runeskald's strike rating is greatly increased.");

    addPrerequisite("/guilds/runeskald/world-rune/world-rune-attunement.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke rune of the world-flame");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::speak## the rune of the world-flame and their weapon blazes with primordial fire.");

    addSpecification("spell point cost", 65);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus fire attack", 8);
    addSpecification("bonus attack", 8);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "intelligence",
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
