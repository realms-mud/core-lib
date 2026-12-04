//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Sevenfold Strike");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This advanced elven technique delivers seven "
        "strikes in the time most warriors need for one. Each strike targets a "
        "different vital point, the sequence designed to overwhelm any defense through "
        "sheer speed and precision. It is said that Daedrun could execute this technique "
        "so swiftly that all seven strikes sounded as a single note.");

    addPrerequisite("guilds/werric-knight/elven/perfect-balance.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":19]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 100);
    addSpecification("stamina point cost", 110);
    addSpecification("command template", "sevenfold strike at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::unleash:: "
        "the Sevenfold Strike, ##InitiatorPossessive## blade striking ##TargetName## "
        "seven times in the span of a heartbeat!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":45,
        "range":75
    ]),
    ([
        "probability":30,
        "base damage":90,
        "range":150
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/elven/ancient-bladework.c",
            "name": "Ancient Bladework",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.5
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
