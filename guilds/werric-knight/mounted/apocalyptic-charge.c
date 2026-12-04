//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Apocalyptic Charge");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "Your charge becomes apocalyptic in power - a "
        "devastating assault that seems to shake the very ground. This is mounted "
        "combat elevated to its ultimate destructive expression.");

    addPrerequisite("guilds/werric-knight/mounted/master-of-horse.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":60]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 300);
    addSpecification("stamina point cost", 200);
    addSpecification("spell point cost", 100);
    addSpecification("command template", "apocalyptic charge at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::unleash:: "
        "an apocalyptic charge at ##TargetName##!");

    addSpecification("damage hit points", ({ ([
        "probability":60,
        "base damage":60,
        "range":100
    ]),
    ([
        "probability":30,
        "base damage":120,
        "range":200
    ]),
    ([
        "probability":10,
        "base damage":240,
        "range":320
    ])
    }));
    addSpecification("damage type", "physical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/mounted/thundering-impact.c",
            "name": "Thundering Impact",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/mounted/ultimate-cavalry.c",
            "name": "Ultimate Cavalry",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.5
        ]),
        ([
            "type": "weapon damage",
            "name": "weapon",
            "types":({"long sword", "hand and a half sword", "pole arm"}),
            "formula": "additive",
            "rate":0.75
        ]),
        ([
            "type": "skill",
            "name": "riding",
            "formula": "additive",
            "rate":0.50
        ]),
        ([
            "type": "highest skill",
            "name": "weapon skills",
            "skills":({"long sword", "hand and a half sword", "pole arm"}),
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "physics",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
