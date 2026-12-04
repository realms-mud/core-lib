//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Elemental Dominion");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald achieves complete dominion "
        "over frost and fire, gaining near-immunity to both and becoming "
        "a living engine of elemental destruction.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 20]));
    addPrerequisite("/guilds/runeskald/frostfire/frostfire-aura.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/frostfire/frostfire-cataclysm.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "elemental dominion");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::achieve## elemental dominion, blazing with transcendent frost and fire.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 30);

    addSpecification("bonus resist cold", 10);
    addSpecification("bonus resist fire", 10);
    addSpecification("bonus damage reflection", 10);
    addSpecification("bonus damage", 8);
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
            "research item": "/guilds/runeskald/frostfire/dual-element-mastery.c",
            "name": "Dual Element Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.30
        ])
    }));
}
