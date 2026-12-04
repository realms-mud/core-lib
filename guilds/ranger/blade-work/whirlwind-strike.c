//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Whirlwind Strike");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge to spin into a whirlwind of blades.");

    addPrerequisite("/guilds/ranger/blade-work/whirlwind-defense.c",
        (["type": "research"]));

    addSpecification("limited by",
        (["equipment":({ "short sword", "long sword", "hand and a half sword", "two-handed sword", "dagger" })]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 39
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("damage hit points", ({ ([
            "probability": 80,
            "base damage": 55,
            "range": 110
        ]),
        ([
            "probability": 20,
            "base damage": 120,
            "range": 240
        ])
    }));

    addSpecification("damage type", "physical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/blade-focus.c",
            "name": "blade-focus",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/advanced-technique.c",
            "name": "advanced-technique",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/masters-technique.c",
            "name": "masters-technique",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/whirlwind-focus.c",
            "name": "whirlwind-focus",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/lethal-art.c",
            "name": "lethal-art",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/supreme-technique.c",
            "name": "supreme-technique",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/blade-work/transcendent-technique.c",
            "name": "transcendent-technique",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "weapon damage",
            "name" : "blade",
            "types" : ({ "dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword" }),
            "formula" : "additive",
            "rate" : 1.5
        ]),
        ([
            "type": "highest skill",
            "name": "sword skills",
            "skills": ({ "dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword" }),
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "parry",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "perception",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.25
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.15
        ])
    }));

    addSpecification("stamina point cost", 150);
    addSpecification("cooldown", 70);

    addSpecification("event handler", "whirlwindstrikeEvent");
    addSpecification("command template", "whirlwind strike [at ##Target##]");
    addSpecification("use ability message",
        "##InitiatorPossessive::Name## ##Infinitive::strike## "
        "##TargetName## with ##InitiatorPossessive## blade.");
}
