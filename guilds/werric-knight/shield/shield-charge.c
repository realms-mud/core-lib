//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Shield Charge");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You charge forward with your shield leading, "
        "turning your entire body into a battering ram. This devastating rush can "
        "knock enemies aside, break through enemy lines, and deliver crushing impact "
        "to your target. It is aggression married to defense - a perfect expression "
        "of Werric Knight philosophy.");

    addPrerequisite("guilds/werric-knight/shield/aegis-formation.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":11]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 60);
    addSpecification("stamina point cost", 80);
    addSpecification("command template", "shield charge at ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::charge## "
        "forward with ##InitiatorPossessive## shield leading, slamming into "
        "##TargetName## with tremendous force!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":25,
        "range":40
    ]),
    ([
        "probability":20,
        "base damage":50,
        "range":80
    ]) }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/crushing-force.c",
            "name": "Crushing Force",
            "formula": "multiplicative",
            "base value":1,
            "rate":1.25
        ]),
        ([
            "type": "skill",
            "name": "shield",
            "formula": "logarithmic",
            "rate":1.05
        ]),
        ([
            "type": "skill",
            "name": "physics",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "skill",
            "name": "anatomy and physiology",
            "formula": "additive",
            "rate":0.10
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate":0.25
        ])
    }));
}
