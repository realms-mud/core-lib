//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frost Arrow");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge to freeze an arrow with bitter cold.");

    addPrerequisite("/guilds/ranger/elemental-arrows/frost-attunement.c",
        (["type": "research"]));

    addSpecification("limited by", (["equipment":({"bow"})]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 7
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("damage hit points", ({ ([
            "probability": 80,
            "base damage": 12,
            "range": 25
        ]),
        ([
            "probability": 20,
            "base damage": 30,
            "range": 60
        ])
    }));

    addSpecification("damage type", "cold");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/elemental-arrows/frost-lore.c",
            "name": "frost-lore",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/elemental-arrows/greater-frost-lore.c",
            "name": "greater-frost-lore",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/elemental-arrows/glacial-mastery.c",
            "name": "glacial-mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item":
                "/guilds/ranger/elemental-arrows/blizzard-mastery.c",
            "name": "blizzard-mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "weapon damage",
            "name" : "bow",
            "types" : ({"bow"}),
            "formula" : "additive",
            "rate" : 1.5
        ]),
        ([
            "type": "skill",
            "name": "bow",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "skill",
            "name": "elemental water",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "magical essence",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "perception",
            "formula": "additive",
            "rate": 0.10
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
    addSpecification("stamina point cost", 50);
    addSpecification("spell point cost", 30);
    addSpecification("cooldown", 45);

    addSpecification("event handler", "frostarrowEvent");
    addSpecification("command template", "frost arrow [at ##Target##]");
    addSpecification("use ability message",
        "##InitiatorPossessive::Name## ##Infinitive::fire## "
        "a cold-wreathed arrow at ##TargetName##.");
}
