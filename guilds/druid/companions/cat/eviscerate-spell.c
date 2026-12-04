//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Eviscerate");
    addSpecification("description", "This is a persona research item.");
    addSpecification("effect", "combat");
    addSpecification("scope", "targeted");
    addSpecification("research type", "granted");
    addSpecification("spell point cost", 30);
    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability": 100,
            "base damage": 24,
            "range": 14
    ]) }));
    addSpecification("modifiers", ({
        ([
        "type": "skill",
        "name": "anatomy and physiology",
        "formula": "additive",
        "rate": 1.05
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
        "base value": 1,
        "rate": 0.10
    ]),
        ([
        "type": "attribute",
        "name": "strength",
        "formula": "additive",
        "base value": 1,
        "rate": 0.10
    ])
    }));
    addSpecification("cooldown", 20);
    addSpecification("command template", "eviscerate ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::dart## inside ##TargetName##'s guard and ##Infinitive::deliver## a rapid series of raking slashes designed to tear through armor and flesh alike.");
}
