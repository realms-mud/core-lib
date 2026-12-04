//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Devastating Combination");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have mastered the art of combining multiple "
        "tactical principles into a single, overwhelming assault. Positioning, timing, "
        "coordination, and exploitation of weakness all come together in a strike "
        "that is far greater than the sum of its parts.");

    addPrerequisite("guilds/werric-knight/tactics/strategic-genius.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":21]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 120);
    addSpecification("stamina point cost", 120);
    addSpecification("command template", "devastating combination on ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::execute## "
        "a devastating tactical combination, overwhelming ##TargetName## with "
        "perfectly coordinated strikes!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":65,
        "base damage":45,
        "range":75
    ]),
    ([
        "probability":35,
        "base damage":90,
        "range":150
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/tactics/supreme-tactics.c",
            "name": "Supreme Tactics",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.5
        ]),
        ([
            "type": "weapon damage",
            "name": "weapon",
            "types":({"long sword", "hand and a half sword", "two-handed sword", "pole arm"}),
            "formula": "additive",
            "rate":0.75
        ]),
        ([
            "type": "highest skill",
            "name": "weapon skills",
            "skills":({"long sword", "hand and a half sword", "two-handed sword", "pole arm"}),
            "formula": "additive",
            "rate":0.5
        ]),
        ([
            "type": "skill",
            "name": "tactics",
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "strategy",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate":0.15
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
