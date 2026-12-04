//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Unveiled Doom");
    addSpecification("source", "mage");
    addSpecification("description", "A divination-school attack spell.");

    addPrerequisite("/guilds/mage/divination/true-sight-blast.c",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level", "guild": "mage", "value": 49]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("effect", "combat");
    addSpecification("spell point cost", 48);
    addSpecification("cooldown", 20);
    addSpecification("command template", "unveiled doom [at ##Target##]");
    addSpecification("event handler", "unveiledDoomEvent");
    addSpecification("use ability message",
        "##InitiatorName## unveil##InitiatorReflexive## the doom foreseen for ##TargetName## and bring it to pass.");
    addSpecification("use ability fail message",
        "You failed to unveil the doom of ##TargetName##.");
    addSpecification("use ability cooldown message",
        "You must wait before unveiling doom again.");
    addSpecification("damage type", "magical");
    addSpecification("damage hit points", ({
        (["probability": 100, "base damage": 62, "range": 30])
    }));
    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate": 0.15
        ]),
        ([
            "type": "skill",
            "name": "divination",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.15
        ]),
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.1
        ]),
        ([
            "type": "level",
            "name": "mage",
            "formula": "additive",
            "rate": 0.5
        ]),
        ([
            "type": "research",
            "name": "Divination Theory",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/divination-theory.c"
        ]),
        ([
            "type": "research",
            "name": "Divination Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/divination-mastery.c"
        ]),
        ([
            "type": "research",
            "name": "Pure Divination",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/pure-divination.c"
        ]),
        ([
            "type": "research",
            "name": "Primal Divination",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/primal-divination.c"
        ]),
        ([
            "type": "research",
            "name": "Total Divination",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/total-divination.c"
        ]),
        ([
            "type": "research",
            "name": "Divinatory Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/divinatory-mastery.c"
        ]),
        ([
            "type": "research",
            "name": "Oracle Theory",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/oracle-theory.c"
        ]),
        ([
            "type": "research",
            "name": "Oracle Mastery",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/oracle-mastery.c"
        ]),
        ([
            "type": "research",
            "name": "Oracle Supremacy",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.1,
            "research item": "/guilds/mage/divination/oracle-supremacy.c"
        ]),
    }));
}