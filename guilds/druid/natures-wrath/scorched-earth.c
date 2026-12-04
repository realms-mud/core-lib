//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Scorched Earth");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid knowledge of the scorched earth spell, searing and blighting an area around the target.");

    addPrerequisite("/guilds/druid/natures-wrath/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/natures-wrath/wildfire.c",
        ([ "type": "research" ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 28);
    addSpecification("damage type", "fire");
    addSpecification("damage hit points", ({ ([
        "probability": 80,
            "base damage": 18,
            "range": 18
        ]),
        ([
        "probability": 20,
            "base damage": 27,
            "range": 27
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
    addSpecification("cooldown", 18);
    addSpecification("command template", "scorchedearth ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::call## down the wrath of burning sky and searing ground, the land itself ##Infinitive::ignite## around ##TargetName##.");
}
