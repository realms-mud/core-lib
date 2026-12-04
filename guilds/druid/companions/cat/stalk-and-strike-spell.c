//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Stalk and Strike");
    addSpecification("description", "This is a persona research item.");
    addSpecification("effect", "combat");
    addSpecification("scope", "targeted");
    addSpecification("research type", "granted");
    addSpecification("spell point cost", 18);
    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability": 100,
            "base damage": 14,
            "range": 10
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
    addSpecification("cooldown", 14);
    addSpecification("command template", "stalkstrike ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::drop## into a low stalk, ##Infinitive::circle## ##TargetName## with predatory patience, then ##Infinitive::explode## forward in a precise, devastating strike.");
}
