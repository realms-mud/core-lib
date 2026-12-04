//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frostfire Aura");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald wraps themselves in a "
        "sustained shell of frostfire, dealing cold and fire damage to "
        "any enemy that strikes them in melee.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 13]));
    addPrerequisite("/guilds/runeskald/frostfire/frostfire-burst.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "frostfire aura");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::kindle## a mantle of intertwined frost and fire that crackles around them.");

    addSpecification("spell point cost", 40);
    addSpecification("stamina point cost", 15);

    addSpecification("bonus damage reflection", 8);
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
            "research item": "/guilds/runeskald/frostfire/frostfire-burst.c",
            "name": "Frostfire Burst",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
