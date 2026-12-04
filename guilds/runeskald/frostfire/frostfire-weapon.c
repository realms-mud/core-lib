//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frostfire Weapon");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald channels both frost and "
        "fire into their weapon, adding elemental damage to each melee strike "
        "for its duration.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 12]));
    addPrerequisite("/guilds/runeskald/frostfire/dual-element-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "frostfire weapon");
    addSpecification("use ability message",
        "##InitiatorName##'s weapon crackles with intertwined frost and flame.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 12);

    addSpecification("bonus damage", 6);
    addSpecification("bonus attack", 2);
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
            "rate": 0.06
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/frostfire/dual-element-mastery.c",
            "name": "Dual Element Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
