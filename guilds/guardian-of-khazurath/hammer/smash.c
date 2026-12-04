//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Smash");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This research provides the user with the "
        "knowledge of a powerful hammering strike that drives force directly "
        "through an enemy's defenses.");

    addPrerequisite("/guilds/guardian-of-khazurath/hammer/root.c",
        (["type": "research"]));

    addSpecification("limited by", (["equipment": ({ "hammer" })]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 1
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("damage hit points", ({ ([
            "probability": 90,
            "base damage": 5,
            "range": 10
        ]),
        ([
            "probability": 10,
            "base damage": 15,
            "range": 30
        ])
    }));

    addSpecification("damage type", "bludgeon");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/guardian-of-khazurath/hammer/concussive-knowledge.c",
            "name": "Concussive Knowledge",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/guardian-of-khazurath/hammer/bone-deep.c",
            "name": "Bone Deep",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/guardian-of-khazurath/hammer/shatter-deep.c",
            "name": "Shatter Deep",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/guardian-of-khazurath/hammer/khazurath-impact.c",
            "name": "Khazurath Impact",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/guardian-of-khazurath/hammer/endless-wrath.c",
            "name": "Endless Wrath",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.5
        ]),
        ([
            "type": "weapon damage",
            "name": "hammer damage",
            "types": ({ "hammer" }),
            "formula": "additive",
            "rate": 0.75
        ]),
        ([
            "type": "skill",
            "name": "hammer",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "physics",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.35
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.15
        ]),
    }));

    addSpecification("stamina point cost", 30);
    addSpecification("stamina point cost modifiers", ([
        "/guilds/guardian-of-khazurath/hammer/pain-for-pain.c": 5,
        "/guilds/guardian-of-khazurath/hammer/iron-will.c": 5,
        "/guilds/guardian-of-khazurath/hammer/battle-worn.c": 5,
        "/guilds/guardian-of-khazurath/hammer/hammer-economy.c": 5,
    ]));

    addSpecification("cooldown", 25);
    addSpecification("cooldown group", "guardian weapon level 1");
    addSpecification("cooldown modifiers", ([
        "/guilds/guardian-of-khazurath/hammer/crushing-tempo.c": 5,
        "/guilds/guardian-of-khazurath/hammer/hammers-cadence.c": 5,
        "/guilds/guardian-of-khazurath/hammer/dwarven-cadence.c": 5,
        "/guilds/guardian-of-khazurath/hammer/hammer-haste.c": 5,
    ]));

    addSpecification("event handler", "smashEvent");
    addSpecification("command template", "smash [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::drive## ##InitiatorPossessive## "
        "##InitiatorWeapon## down in a powerful smash at ##TargetName##.");
}
