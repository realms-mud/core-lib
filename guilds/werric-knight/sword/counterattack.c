//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Counterattack");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This advanced defensive technique allows "
        "you to turn an enemy's momentum against them, delivering a punishing "
        "counterstrike that exploits their overextension.");

    addSpecification("limited by", (["equipment":({ "dagger", "short sword",
        "long sword", "hand and a half sword", "two-handed sword" }) ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 11
        ]));
    addPrerequisite("/guilds/werric-knight/sword/riposte.c",
        (["type": "research"]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 40);

    addSpecification("damage hit points", ({ ([
            "probability":90,
            "base damage": 25,
            "range": 40
        ]),
        ([
            "probability": 10,
            "base damage": 50,
            "range": 80
        ])
    }));

    addSpecification("damage type", "physical");
    addSpecification("cooldown", 20);
    addSpecification("command template", "counterattack [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::counterattack## "
        "##TargetName## with devastating precision!");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/sword/spinning-cut.c",
            "name": "Spinning Cut",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/sword/swift-riposte.c",
            "name": "Swift Riposte",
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
