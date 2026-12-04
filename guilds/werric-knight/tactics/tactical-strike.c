//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Tactical Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You deliver a strike calculated for maximum "
        "tactical impact - targeting not just to wound but to disrupt enemy plans, "
        "create openings for allies, and shift battlefield momentum. This is warfare "
        "as chess, where every move serves a larger strategic purpose.");

    addPrerequisite("guilds/werric-knight/tactics/offensive-formation.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":17]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 90);
    addSpecification("stamina point cost", 95);
    addSpecification("command template", "tactical strike at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::deliver## "
        "a calculated tactical strike to ##TargetName##, disrupting their position!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":40,
        "range":70
    ]),
    ([
        "probability":30,
        "base damage":80,
        "range":140
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/tactics/tactical-precision.c",
            "name": "Tactical Precision",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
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
