//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Retribution Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have mastered the art of righteous "
        "retribution. When your enemy strikes you, you absorb the blow with your "
        "shield and channel that absorbed force back at them with devastating "
        "effectiveness. Their own violence becomes their undoing.");

    addPrerequisite("guilds/werric-knight/shield/fortress-stance.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":19]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 90);
    addSpecification("stamina point cost", 110);
    addSpecification("command template", "retribution at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::absorb## "
        "##TargetName##'s attack and ##Infinitive::channel## the force back in a "
        "devastating retribution strike!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":75,
        "base damage":40,
        "range":70
    ]),
    ([
        "probability":25,
        "base damage":80,
        "range":140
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
            "type": "research",
            "research item": "/guilds/werric-knight/shield/thunderous-blow.c",
            "name": "Thunderous Blow",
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
        ])
    }));
}
