//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Holy Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You infuse your weapon with holy light and "
        "strike with divine power, dealing enhanced damage especially against "
        "evil creatures.");

    addPrerequisite("guilds/werric-knight/light/healing-touch.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":13]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 60);
    addSpecification("spell point cost", 50);
    addSpecification("stamina point cost", 40);
    addSpecification("command template", "holy strike at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::strike:: "
        "##TargetName## with holy power!");

    addSpecification("damage hit points", ({ ([
        "probability":75,
        "base damage":30,
        "range":50
    ]),
    ([
        "probability":25,
        "base damage":60,
        "range":100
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
