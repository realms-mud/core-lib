//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rain of Arrows");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge to loose a rain of arrows upon the target.");

    addPrerequisite("/guilds/ranger/archery/peerless-archer.c",
        (["type": "research"]));

    addSpecification("limited by", (["equipment":({"bow"})]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 55
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("damage hit points", ({ ([
            "probability": 80,
            "base damage": 80,
            "range": 160
        ]),
        ([
            "probability": 20,
            "base damage": 170,
            "range": 340
        ])
    }));

    addSpecification("damage type", "physical");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/archery/steady-shot-knowledge.c",
            "name": "steady-shot-knowledge",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/archery/quick-shot-knowledge.c",
            "name": "quick-shot-knowledge",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/archery/piercing-knowledge.c",
            "name": "piercing-knowledge",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/archery/lethal-focus.c",
            "name": "lethal-focus",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/archery/arcing-mastery.c",
            "name": "arcing-mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "weapon damage",
            "name" : "bow",
            "types" : ({"bow"}),
            "formula" : "additive",
            "rate" : 1.75
        ]),
        ([
            "type": "skill",
            "name": "bow",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "perception",
            "formula": "additive",
            "rate": 0.15
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.25
        ]),
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.15
        ])
    }));

    addSpecification("consumables", (["arrow": 1]));
    addSpecification("stamina point cost", 200);
    addSpecification("cooldown", 90);

    addSpecification("event handler", "rainofarrowsEvent");
    addSpecification("command template", "rain of arrows [at ##Target##]");
    addSpecification("use ability message",
        "##InitiatorPossessive::Name## ##Infinitive::fire## "
        "##InitiatorPossessive## ##InitiatorWeapon## at "
        "##TargetName## with deadly precision.");
}
