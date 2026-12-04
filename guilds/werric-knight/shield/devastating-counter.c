//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Devastating Counter");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have perfected the art of punishing your "
        "enemy's aggression. As they commit to their attack, you turn their momentum "
        "against them, deflecting with your shield and delivering a counter-strike "
        "of overwhelming force. The harder they attack, the more devastating your "
        "response.");

    addPrerequisite("guilds/werric-knight/shield/unyielding-defense.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":13]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 70);
    addSpecification("stamina point cost", 90);
    addSpecification("command template", "devastating counter at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::deflect## "
        "##TargetName##'s attack and ##Infinitive::deliver## a devastating counter, "
        "turning their aggression against them!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":75,
        "base damage":30,
        "range":50
    ]),
    ([
        "probability":25,
        "base damage":60,
        "range":100
    ]) }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/counter-mastery.c",
            "name": "Counter Mastery",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "skill",
            "name": "shield",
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
            "type": "skill",
            "name": "anatomy and physiology",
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
            "name": "constitution",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
