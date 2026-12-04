//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Deflecting Blow");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You strike with a blow designed to deflect "
        "and counter the opponent's attacks, providing tactical advantage.");

    addPrerequisite("/guilds/werric-knight/defense/armor-proficiency.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":7]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 30);
    addSpecification("stamina point cost", 35);

    addSpecification("damage hit points", ({ ([
        "probability":85,
        "base damage":10,
        "range":15
    ]),
    ([
        "probability":15,
        "base damage":20,
        "range":35
    ]) }));
    addSpecification("damage type", "physical");
    addSpecification("command template", "deflecting blow at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::deliver## "
        "a deflecting blow to ##TargetName##!");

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
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "tactics",
            "formula": "additive",
            "rate":0.10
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
