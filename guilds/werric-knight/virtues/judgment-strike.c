//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Judgment Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You deliver judgment upon the wicked with "
        "a powerful strike infused with righteous fury.");

    addPrerequisite("guilds/werric-knight/virtues/virtuous-strike.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":25]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 90);
    addSpecification("stamina point cost", 80);
    addSpecification("command template", "judgment strike at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::deliver:: "
        "judgment upon ##TargetName## with righteous fury!");

    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":100,
        "range":85
    ]),
    ([
        "probability":30,
        "base damage":155,
        "range":110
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
