//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Champion's Challenge");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You issue a champion's challenge, striking "
        "with enhanced power while demonstrating your martial prowess.");

    addPrerequisite("guilds/werric-knight/virtues/noble-bearing.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":13]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 60);
    addSpecification("stamina point cost", 60);
    addSpecification("command template", "champions challenge at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::issue:: "
        "a champion's challenge and ##Infinitive::strike:: ##TargetName##!");

    addSpecification("damage hit points", ({ ([
        "probability":75,
        "base damage":70,
        "range":60
    ]),
    ([
        "probability":25,
        "base damage":110,
        "range":80
    ])
    }));
    addSpecification("damage type", "physical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/honorable-combat.c",
            "name": "Honorable Combat",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/virtuous-strike.c",
            "name": "Virtuous Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "weapon damage",
            "name": "weapon",
            "types":({"long sword", "hand and a half sword"}),
            "formula": "additive",
            "rate": 0.75
        ]),
        ([
            "type": "attribute",
            "name": "strength", "formula": "additive", "rate": 0.25
        ]),
        ([
            "type": "attribute",
            "name": "charisma", "formula": "additive", "rate": 0.25
        ]),
        ([
            "type": "highest skill",
            "name": "weapon skills",
            "skills": ({"long sword", "hand and a half sword"}),
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
