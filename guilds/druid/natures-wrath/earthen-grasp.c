//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Earthen Grasp");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid knowledge of the earthen grasp spell, encasing a foe in crushing stone.");

    addPrerequisite("/guilds/druid/natures-wrath/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/natures-wrath/magma-surge.c",
        ([ "type": "research" ]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("spell point cost", 32);
    addSpecification("damage type", "earth");
    addSpecification("damage hit points", ({ ([
        "probability": 80,
            "base damage": 20,
            "range": 20
        ]),
        ([
        "probability": 20,
            "base damage": 30,
            "range": 30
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
        "research item": "/guilds/druid/natures-wrath/earthen-power.c",
        "name": "earthen-power",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/natures-conduit.c",
        "name": "natures-conduit",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/tectonic-knowledge.c",
        "name": "tectonic-knowledge",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/tectonic-mastery.c",
        "name": "tectonic-mastery",
        "formula": "multiplicative",
        "base value": 1,
        "rate": 1.25
    ]),
        ([
        "type": "research",
        "research item": "/guilds/druid/natures-wrath/primal-geomancer.c",
        "name": "primal-geomancer",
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
    addSpecification("cooldown", 20);
    addSpecification("command template", "earthengrasp ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::clench## ##InitiatorPossessive## fist and stone ##Infinitive::erupt## from the ground, ##Infinitive::encase## ##TargetName## in crushing rock.");
}
