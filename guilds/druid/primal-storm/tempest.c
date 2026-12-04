//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Tempest");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid knowledge of the tempest spell, calling the full fury of a primal storm upon a foe.");

    addPrerequisite("/guilds/druid/primal-storm/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-storm/arctic-gale.c",
        ([ "type": "research" ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 52);
    addSpecification("damage type", "air");
    addSpecification("damage hit points", ({ ([
        "probability": 80,
            "base damage": 34,
            "range": 28
        ]),
        ([
        "probability": 20,
            "base damage": 51,
            "range": 42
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
        "research item": "/guilds/druid/primal-storm/wind-mastery.c",
        "name": "wind-mastery",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/tempest-lore.c",
        "name": "tempest-lore",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/tempest-fury.c",
        "name": "tempest-fury",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/eye-of-the-storm.c",
        "name": "eye-of-the-storm",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/storm-core-knowledge.c",
        "name": "storm-core-knowledge",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/primal-storm/storm-apex.c",
        "name": "storm-apex",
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
    addSpecification("cooldown", 30);
    addSpecification("command template", "tempest ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::call## down the wrath of the sky itself and a howling tempest of wind and ice ##Infinitive::descend## upon ##TargetName##.");
}
