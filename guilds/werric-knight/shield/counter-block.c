//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Counter Block");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have mastered the art of the counter-block, "
        "turning your enemy's aggression against them. As they strike, you deflect "
        "their blow with your shield and immediately retaliate with your weapon.");

    addPrerequisite("guilds/werric-knight/shield/bulwark.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":5]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 45);
    addSpecification("stamina point cost", 50);
    addSpecification("command template", "counter block ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::block## "
        "##TargetName##'s attack with ##InitiatorPossessive## shield and "
        "##Infinitive::counter## with a devastating strike!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":85,
        "base damage":20,
        "range":35
    ]),
    ([
        "probability":15,
        "base damage":40,
        "range":70
    ]) }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/defensive-strike.c",
            "name": "Defensive Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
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
