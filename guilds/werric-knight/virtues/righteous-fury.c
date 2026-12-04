//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Righteous Fury");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You unleash righteous fury in a devastating "
        "attack that punishes the wicked and defends the innocent.");

    addPrerequisite("guilds/werric-knight/virtues/perfect-virtue.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":45]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 120);
    addSpecification("stamina point cost", 120);
    addSpecification("spell point cost", 75);
    addSpecification("command template", "righteous fury at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::unleash:: "
        "righteous fury upon ##TargetName##!");

    addSpecification("damage hit points", ({ ([
        "probability":65,
        "base damage":150,
        "range":120
    ]),
    ([
        "probability":35,
        "base damage":230,
        "range":150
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
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/perfect-virtue.c",
            "name": "Perfect Virtue",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/virtues/transcendent-virtue.c",
            "name": "Transcendent Virtue",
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
