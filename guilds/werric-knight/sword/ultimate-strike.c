//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ultimate Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This is the pinnacle of offensive technique - "
        "a strike that channels every ounce of your skill, strength, and disciplined "
        "will into a single, world-shattering blow. When you unleash this technique, "
        "you become for one perfect moment the living embodiment of Werra's martial "
        "ideal: unstoppable, inevitable, absolute.");

    addPrerequisite("guilds/werric-knight/sword/flurry-of-blades.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":31]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 240);
    addSpecification("stamina point cost", 200);
    addSpecification("spell point cost", 100);
    addSpecification("command template", "ultimate strike at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::gather## "
        "##InitiatorPossessive## full might and ##Infinitive::unleash## the Ultimate "
        "Strike, ##InitiatorPossessive## blade descending upon ##TargetName## with "
        "the inevitability of fate itself!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":70,
        "range":120
    ]),
    ([
        "probability":20,
        "base damage":140,
        "range":240
    ]),
    ([
        "probability":10,
        "base damage":280,
        "range":360
    ])
    }));

    addSpecification("modifiers", ({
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
