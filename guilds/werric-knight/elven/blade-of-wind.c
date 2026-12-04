//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Blade of the Wind");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This is the ultimate expression of elven speed "
        "and precision - a strike so swift that it seems your blade becomes the wind "
        "itself. Daedrun demonstrated this technique only once, cleaving through a "
        "boulder without the stone realizing it had been cut until the wind shifted "
        "and it fell in two perfect halves.");

    addPrerequisite("guilds/werric-knight/elven/elven-grace.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":25]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 150);
    addSpecification("stamina point cost", 140);
    addSpecification("spell point cost", 75);
    addSpecification("command template", "blade of wind at ##Target##");
    addSpecification("use ability message", "##InitiatorName##'s blade becomes the "
        "wind itself, cutting ##TargetName## with impossible speed and precision!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":60,
        "base damage":40,
        "range":70
    ]),
    ([
        "probability":30,
        "base damage":80,
        "range":140
    ]),
    ([
        "probability":10,
        "base damage":160,
        "range":240
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/elven/phantom-technique.c",
            "name": "Phantom Technique",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "weapon damage",
            "name": "sword",
            "types":({"dagger", "short sword", "long sword", "hand and a half sword"}),
            "formula": "additive",
            "rate":0.75
        ]),
        ([
            "type": "highest skill",
            "name": "sword skills",
            "skills":({"dagger", "short sword", "long sword", "hand and a half sword"}),
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "skill",
            "name": "acrobatics",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate":0.25
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
