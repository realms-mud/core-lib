//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Blade of Kings");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This is the ultimate technique - the pinnacle "
        "of centuries of Werric Knight tradition, the crowning achievement of "
        "martial excellence. When you invoke the Blade of Kings, you channel not "
        "just your own skill but the combined legacy of every great knight who came "
        "before you. Your strike becomes legend made manifest, an unstoppable force "
        "of righteous destruction that echoes the blow Werra himself struck to found "
        "the realm. This is the technique reserved for the direst threats, when the "
        "very survival of Hillgarath hangs in the balance.");

    addPrerequisite("guilds/werric-knight/sword/werras-legacy.c",
        (["type": "research"]));
    addPrerequisite("guilds/werric-knight/sword/ultimate-strike.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":39]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 600);
    addSpecification("stamina point cost", 300);
    addSpecification("spell point cost", 200);
    addSpecification("command template", "blade of kings at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::invoke## "
        "the sacred legacy of King Werra himself! Reality seems to pause as "
        "##InitiatorPossessive## blade descends in a strike of legendary power, "
        "the very Blade of Kings unleashed upon ##TargetName## with world-shaking fury!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":80,
        "range":130
    ]),
    ([
        "probability":20,
        "base damage":160,
        "range":260
    ]),
    ([
        "probability":10,
        "base damage":320,
        "range":400
    ])
    }));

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
