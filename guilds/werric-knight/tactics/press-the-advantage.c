//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Press the Advantage");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "When you sense the enemy weakening, you know "
        "to press the advantage without mercy. This aggressive follow-up can turn "
        "a minor success into a decisive victory, as momentum shifts irreversibly "
        "in your favor.");

    addPrerequisite("guilds/werric-knight/tactics/master-tactician.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":13]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 80);
    addSpecification("stamina point cost", 85);
    addSpecification("command template", "press advantage on ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::sense## "
        "##TargetName##'s weakening and ##Infinitive::press## the advantage with "
        "aggressive follow-up strikes!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":75,
        "base damage":35,
        "range":60
    ]),
    ([
        "probability":25,
        "base damage":70,
        "range":120
    ])
    }));

    addSpecification("modifiers", ({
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
