//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Werra's Gambit");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You execute the legendary tactical maneuver "
        "that won King Werra the Battle of Five Armies. This high-risk, high-reward "
        "strike commits everything to a single decisive blow - the kind of bold move "
        "that either wins wars or loses them. When executed with proper timing, "
        "it cannot fail.");

    addPrerequisite("guilds/werric-knight/tactics/perfect-coordination.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":29]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 240);
    addSpecification("stamina point cost", 175);
    addSpecification("spell point cost", 100);
    addSpecification("command template", "werras gambit at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::execute## "
        "Werra's Gambit, the legendary all-or-nothing strike that ##Infinitive::commit## "
        "everything to defeating ##TargetName##!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":50,
        "base damage":60,
        "range":100
    ]),
    ([
        "probability":35,
        "base damage":120,
        "range":200
    ]),
    ([
        "probability":15,
        "base damage":240,
        "range":320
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
