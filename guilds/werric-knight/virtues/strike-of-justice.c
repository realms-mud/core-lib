//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Strike of Justice");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You strike with righteous justice, dealing "
        "enhanced damage to those who have committed evil acts.");

    addPrerequisite("guilds/werric-knight/virtues/code-of-honor.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":3]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 45);
    addSpecification("stamina point cost", 40);
    addSpecification("command template", "strike of justice at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::strike:: "
        "##TargetName## with righteous justice!");

    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":45,
        "range":40
    ]),
    ([
        "probability":20,
        "base damage":70,
        "range":50
    ])
    }));
    addSpecification("damage type", "physical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/virtuous-strike.c",
            "name": "Virtuous Strike",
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
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/virtuous-strike.c",
            "name": "Virtuous Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "weapon damage",
            "name": "long sword",
            "types":({"long sword"}),
            "formula": "additive",
            "rate": 0.75
        ]),
        ([
            "type": "weapon damage",
            "name": "hand and a half sword",
            "types":({"hand and a half sword"}),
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
            "skills": ({"long sword"}),
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
