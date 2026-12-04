//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Dancing Blade");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This flowing technique makes your blade seem "
        "to dance through the air, striking from multiple angles in rapid succession. "
        "It is said that when Daedrun demonstrated this technique, his blade wove "
        "patterns so intricate they resembled elven calligraphy written in steel.");

    addPrerequisite("guilds/werric-knight/elven/elven-precision.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":5]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 55);
    addSpecification("stamina point cost", 60);
    addSpecification("command template", "dancing blade at ##Target##");
    addSpecification("use ability message", "##InitiatorName##'s blade ##Infinitive::dance:: "
        "through the air, striking ##TargetName## from multiple angles in rapid succession!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":15,
        "range":25
    ]),
    ([
        "probability":20,
        "base damage":30,
        "range":50
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/elven/swift-blade-technique.c",
            "name": "Swift Blade Technique",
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
            "type": "skill",
            "name": "dancing",
            "formula": "additive",
            "rate":0.05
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
