//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "World Singer's Transcendence");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald speaks their name in the "
        "primordial tongue, briefly becoming one with the world rune itself. "
        "For a short duration all stats are massively enhanced and the "
        "runeskald is immune to fear and mental effects.");

    addPrerequisite("/guilds/runeskald/world-rune/primal-rune-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke world singers transcendence");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::speak## their name in the primordial tongue and blazes as living rune-fire.");

    addSpecification("spell point cost", 120);
    addSpecification("stamina point cost", 40);

    addSpecification("bonus attack", 10);
    addSpecification("bonus damage", 12);
    addSpecification("bonus armor class", 10);
    addSpecification("bonus soak", 10);
    addSpecification("bonus hit points", 80);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
