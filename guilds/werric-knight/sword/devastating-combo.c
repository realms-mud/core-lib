//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Devastating Combo");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This advanced combination attack chains "
        "multiple strikes together in rapid succession, overwhelming an enemy "
        "with a flurry of precise, devastating blows.");

    addSpecification("limited by", (["equipment":({ "dagger", "short sword",
        "long sword", "hand and a half sword", "two-handed sword" }) ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 15
        ]));
    addPrerequisite("/guilds/werric-knight/sword/crossed-swords.c",
        (["type": "research"]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 55);
    addSpecification("spell point cost", 20);

    addSpecification("damage hit points", ({ ([
            "probability":90,
            "base damage": 40,
            "range": 65
        ]),
        ([
            "probability": 10,
            "base damage": 65,
            "range": 130
        ])
    }));

    
    addSpecification("damage type", "physical");
    addSpecification("cooldown", 35);
    addSpecification("command template", "devastating combo [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::unleash## "
        "a devastating combination of strikes upon ##TargetName##!");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/sword/penetrating-thrust.c",
            "name": "Penetrating Thrust",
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
