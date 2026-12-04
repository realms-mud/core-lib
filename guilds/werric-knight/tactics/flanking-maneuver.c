//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Flanking Maneuver");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have mastered the art of flanking - striking "
        "from an unexpected angle to bypass enemy defenses. This technique requires "
        "quick thinking and perfect timing, but when executed properly, it can turn "
        "a defended position into a death trap.");

    addPrerequisite("guilds/werric-knight/tactics/tactical-mind.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":5]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 60);
    addSpecification("stamina point cost", 60);
    addSpecification("command template", "flank ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::maneuver## "
        "into a flanking position and ##Infinitive::strike## ##TargetName## from "
        "an unexpected angle!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":20,
        "range":35
    ]),
    ([
        "probability":20,
        "base damage":40,
        "range":70
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/tactics/exploitation-technique.c",
            "name": "Exploitation Technique",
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
            "name": "dexterity",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
