//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frostfire Mantle");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald wraps themselves in a "
        "combined frost-and-fire mantle, gaining resistance to both "
        "cold and fire damage and reflecting elemental damage back at attackers.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 7]));
    addPrerequisite("/guilds/runeskald/frostfire/glacial-armor.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/frostfire/flame-shroud.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "frostfire mantle");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::wrap## themselves in a swirling mantle of intertwined frost and flame.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 12);

    addSpecification("bonus armor class", 5);
    addSpecification("bonus resist cold", 6);
    addSpecification("bonus resist fire", 6);
    addSpecification("bonus damage reflection", 5);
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
            "rate": 0.06
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/frostfire/elemental-attunement.c",
            "name": "Elemental Attunement",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
