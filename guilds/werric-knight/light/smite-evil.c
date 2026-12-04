//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Smite Evil");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You call upon divine power to smite evil "
        "with holy light. This attack is particularly effective against undead "
        "and demonic creatures.");

    addPrerequisite("guilds/werric-knight/light/minor-heal.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":5]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 45);
    addSpecification("spell point cost", 30);
    addSpecification("command template", "smite ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::smite:: "
        "##TargetName## with holy light!");

    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":10,
        "range":15
    ]),
    ([
        "probability":20,
        "base damage":20,
        "range":35
    ])
    }));
    addSpecification("damage type", "radiant");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/light/smiting-technique.c",
            "name": "Smiting Technique",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/light/righteous-strike.c",
            "name": "Righteous Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "skill",
            "name": "magical essence",
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate":0.15
        ]),
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate":0.25
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate":0.15
        ])
    }));
}
