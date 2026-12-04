//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Death Blow");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You deliver a devastating finishing blow "
        "designed to end the fight in a single decisive strike, channeling all "
        "your training and skill into one perfect cut.");

    addSpecification("limited by", (["equipment":({ "dagger", "short sword",
        "long sword", "hand and a half sword", "two-handed sword" }) ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 21
        ]));
    addPrerequisite("/guilds/werric-knight/sword/deadly-precision.c",
        (["type": "research"]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 200);
    addSpecification("cooldown", 180);

    addSpecification("damage hit points", ({ ([
            "probability":70,
            "base damage": 80,
            "range": 130
        ]),
        ([
            "probability": 20,
            "base damage": 160,
            "range": 240
        ]),
        ([
            "probability": 10,
            "base damage": 320,
            "range": 360
        ])
    }));

    addSpecification("damage type", "physical");
    addSpecification("command template", "death blow at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::deliver## "
        "a death blow to ##TargetName## with devastating finality!");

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
            "type": "research",
            "research item": "/guilds/werric-knight/sword/supreme-blade-mastery.c",
            "name": "Supreme Blade Mastery",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.5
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
