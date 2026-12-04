//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Smite the Wicked");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You unleash devastating holy power specifically "
        "targeting the wicked and evil, dealing massive damage to creatures of darkness.");

    addPrerequisite("guilds/werric-knight/light/radiant-power.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":30]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 120);
    addSpecification("spell point cost", 100);
    addSpecification("command template", "smite wicked at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::smite:: "
        "the wicked ##TargetName## with overwhelming holy power!");

    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":25,
        "range":40
    ]),
    ([
        "probability":30,
        "base damage":50,
        "range":80
    ])
    }));
    addSpecification("damage type", "radiant");

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/light/righteous-strike.c",
            "name": "Righteous Strike",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/light/holy-wrath.c",
            "name": "Holy Wrath",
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
