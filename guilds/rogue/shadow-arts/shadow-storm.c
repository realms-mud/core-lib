//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Shadow Storm");
    addSpecification("source", "rogue");
    addSpecification("description", "This skill provides the rogue "
        "with a shadow-based attack ability.");

    addPrerequisite("/guilds/rogue/shadow-arts/phantom-presence.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "rogue",
            "value": 25
        ]));

    addSpecification("scope", "area");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 75);
    addSpecification("stamina point cost", 28);
    addSpecification("command template", "shadow storm");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::unleash## a storm of shadow energy.");

    addSpecification("damage hit points", ({
        ([
            "probability": 80,
            "base damage": 65,
            "range": 70
        ]),
        ([
            "probability": 20,
            "base damage": 120,
            "range": 100
        ])
    }));
    addSpecification("damage type", "energy");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/rogue/shadow-arts/umbral-precision.c",
            "name": "umbral-precision",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/rogue/shadow-arts/shadow-weaving.c",
            "name": "shadow-weaving",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/rogue/shadow-arts/shadow-mastery.c",
            "name": "shadow-mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "perception",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.05
        ])    }));

    addSpecification("cooldown", 30);
}
