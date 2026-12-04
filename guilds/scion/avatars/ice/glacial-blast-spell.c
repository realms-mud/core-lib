//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Glacial Blast");
    addSpecification("description", "This is a persona research item.");
    addSpecification("effect", "combat");
    addSpecification("scope", "targeted");
    addSpecification("research type", "granted");
    addSpecification("spell point cost", 200);
    addSpecification("damage type", "cold");

    addSpecification("damage hit points", ({ ([
            "probability": 90,
            "base damage" : 100,
            "range" : 200
        ]),
        ([
            "probability":10,
            "base damage" : 200,
            "range" : 500
        ])
    }));
    addSpecification("damage spell points", ({ ([
            "probability":90,
            "base damage" : 50,
            "range" : 100
        ]),
        ([
            "probability": 10,
            "base damage": 100,
            "range" : 200
        ])
    }));

    addSpecification("modifiers", ({
        ([
        "type": "skill",
        "name": "elemental water",
        "formula": "logarithmic",
        "rate": 1.05
    ]),
        ([
        "type": "skill",
        "name": "spellcraft",
        "formula": "additive",
        "rate": 1.05
    ]),
        ([
        "type": "skill",
        "name": "evocation",
        "formula": "additive",
        "rate": 1.10
    ]),
        ([
        "type": "skill",
        "name": "physics",
        "formula": "additive",
        "rate": 1.05
    ]),
        ([
        "type": "skill",
        "name": "magical essence",
        "formula": "additive",
        "base value" : 1,
        "rate" : 0.10
    ]),
        ([
        "type": "level",
        "name" : "Scion of Dhuras",
        "formula" : "additive",
        "rate" : 0.10
    ]),
        ([
        "type": "attribute",
        "name": "intelligence",
        "formula": "additive",
        "base value": 1,
        "rate": 0.10
    ])
    }));
    addSpecification("cooldown", 100);
    addSpecification("command template", "glacialblast at ##Target##");
    addSpecification("use ability message", "An intense storm of freezing shards "
        "erupt from ##InitiatorPossessive::Name## clawed hands and "
        "slams into ##TargetName##.");
}
