//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Blade Dance");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This graceful yet deadly technique combines "
        "the precision of Hillgarath's martial tradition with the flowing elegance "
        "learned from Daedrun's elven masters. Your blade becomes an extension of "
        "your will, dancing through enemy defenses in a mesmerizing display of "
        "controlled lethality.");

    addPrerequisite("guilds/werric-knight/sword/flowing-forms.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":19]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 45);
    addSpecification("stamina point cost", 80);
    addSpecification("command template", "blade dance at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::move## "
        "with fluid grace, ##InitiatorPossessive## blade dancing through "
        "##TargetName##'s defenses!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":85,
        "base damage":50,
        "range":85
    ]),
    ([
        "probability":15,
        "base damage":100,
        "range":170
    ])
    }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/sword/dancing-steel.c",
            "name": "Dancing Steel",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "weapon damage",
            "name": "sword",
            "types":({"dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword"}),
            "formula": "additive",
            "rate":0.75
        ]),
        ([
            "type": "highest skill",
            "name": "sword skills",
            "skills":({"dagger", "short sword", "long sword", "hand and a half sword", "two-handed sword"}),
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
            "name": "physics",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "skill",
            "name": "acrobatics",
            "formula": "additive",
            "rate":0.05
        ]),
        ([
            "type": "skill",
            "name": "dancing",
            "formula": "additive",
            "rate":0.05
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ]),
        ([
            "type": "attribute",
            "name": "dexterity",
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
