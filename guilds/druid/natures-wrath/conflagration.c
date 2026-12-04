//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Conflagration");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid knowledge of the conflagration spell, creating a massive explosion of primal fire.");

    addPrerequisite("/guilds/druid/natures-wrath/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/natures-wrath/scorched-earth.c",
        ([ "type": "research" ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 38);
    addSpecification("damage type", "fire");
    addSpecification("damage hit points", ({ ([
        "probability": 80,
            "base damage": 24,
            "range": 22
        ]),
        ([
        "probability": 20,
            "base damage": 36,
            "range": 33
        ])
    }));
    addSpecification("modifiers", ({
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/wild-affinity.c",
        "name": "wild-affinity",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/burning-anger.c",
        "name": "burning-anger",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/molten-core.c",
        "name": "molten-core",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/volcanic-knowledge.c",
        "name": "volcanic-knowledge",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/infernal-wild.c",
        "name": "infernal-wild",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/earth-fire-mastery.c",
        "name": "earth-fire-mastery",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "skill",
        "name": "nature",
        "formula": "logarithmic",
        "rate": 1.05
    ]),
        ([
        "type": "skill",
        "name": "spellcraft",
        "formula": "additive",
        "rate": 0.10
    ]),
        ([
        "type": "level",
        "name": "druid",
        "formula": "additive",
        "rate": 0.10
    ]),
        ([
        "type": "attribute",
        "name": "wisdom",
        "formula": "additive",
        "base value": 1,
        "rate": 0.10
    ]),
        ([
        "type": "attribute",
        "name": "intelligence",
        "formula": "additive",
        "base value": 1,
        "rate": 0.10
    ]),
    }));
    addSpecification("cooldown", 22);
    addSpecification("command template", "conflagration ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::spread## ##InitiatorPossessive## arms wide and an immense column of primal fire ##Infinitive::engulf## ##TargetName## from above.");
}
