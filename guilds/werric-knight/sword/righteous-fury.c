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
    addSpecification("description", "This research provides the user with the "
        "ability to channel righteous fury into a series of devastating strikes, "
        "attacking a single target multiple times in rapid succession.");

    addSpecification("limited by", (["equipment":({ "dagger", "short sword",
        "long sword", "hand and a half sword", "two-handed sword" }) ]));

    addPrerequisite("/guilds/werric-knight/sword/master-swordsman.c",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 21
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 75);
    addSpecification("spell point cost", 25);

    addSpecification("damage hit points", ({ ([
            "probability":90,
            "base damage": 60,
            "range": 100
        ]),
        ([
            "probability": 10,
            "base damage": 120,
            "range": 200
        ])
    }));

    addSpecification("damage type", "physical");
    addSpecification("cooldown", 60);
    addSpecification("command template", "righteous fury [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::unleash## "
        "a flurry of righteous strikes upon ##TargetName##!");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/sword/fury-strike.c",
            "name": "Fury Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "weapon damage",
            "name": "sword",
            "types":({"dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword"}),
            "formula": "additive",
            "rate":0.75
        ]),
        ([
            "type": "highest skill",
            "name": "sword skills",
            "skills":({"dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword"}),
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "skill",
            "name": "physics",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "skill",
            "name": "tactics",
            "formula": "additive",
            "rate":0.05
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
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate":0.15
        ])
    }));
}
