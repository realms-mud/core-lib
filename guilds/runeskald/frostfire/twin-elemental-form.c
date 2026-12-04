//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Twin Elemental Form");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald merges both elemental "
        "forces into their very body, becoming a living weapon of frost "
        "and fire. Grants the highest bonuses to attack, damage, and "
        "elemental resistances.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 22]));
    addPrerequisite("/guilds/runeskald/frostfire/elemental-dominion.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/frostfire/elemental-reckoning.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke twin elemental form");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::assume## twin elemental form, blazing with frost on one side and fire on the other.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 28);

    addSpecification("bonus attack", 8);
    addSpecification("bonus damage", 8);
    addSpecification("bonus resist cold", 10);
    addSpecification("bonus resist fire", 10);
    addSpecification("bonus damage reflection", 7);
    addSpecification("bonus heal spell points", 4);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.12
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/frostfire/frostfire-mastery.c",
            "name": "Frostfire Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
