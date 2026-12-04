//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Shield Bash");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This research provides the user with the "
        "ability to bash an opponent with their shield, dealing damage and "
        "potentially stunning them.");

    addSpecification("limited by", (["equipment":({ "shield" }) ]));

    addPrerequisite("/guilds/werric-knight/shield/root.c",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 3
        ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 20);

    addSpecification("damage hit points", ({ ([
            "probability":90,
            "base damage": 8,
            "range": 15
        ]),
        ([
            "probability": 10,
            "base damage": 15,
            "range": 30
        ])
    }));

    
    addSpecification("damage type", "physical");
    addSpecification("cooldown", 15);
    addSpecification("command template", "shield bash [at ##Target##]");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::bash## "
        "##TargetName## with ##InitiatorPossessive## shield!");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/shield-impact.c",
            "name": "Shield Impact",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/defensive-strike.c",
            "name": "Defensive Strike",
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
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
