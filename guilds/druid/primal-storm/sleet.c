//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Sleet");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid knowledge of the sleet spell, pelting a foe with a barrage of ice and freezing rain.");

    addPrerequisite("/guilds/druid/primal-storm/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-storm/gust.c",
        ([ "type": "research" ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 12);
    addSpecification("damage type", "cold");
    addSpecification("damage hit points", ({ ([
        "probability": 80,
            "base damage": 8,
            "range": 10
        ]),
        ([
        "probability": 20,
            "base damage": 12,
            "range": 15
        ])
    }));
    addSpecification("modifiers", ({
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/storm-affinity.c",
        "name": "storm-affinity",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/frozen-channel.c",
        "name": "frozen-channel",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/frost-knowledge.c",
        "name": "frost-knowledge",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/storms-heart.c",
        "name": "storms-heart",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/winter-mastery.c",
        "name": "winter-mastery",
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
    addSpecification("cooldown", 10);
    addSpecification("command template", "sleet ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::call## a torrent of sleet and freezing rain crashing down upon ##TargetName##.");
}
