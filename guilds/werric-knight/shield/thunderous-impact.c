//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Thunderous Impact");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You deliver a shield strike of such tremendous "
        "force that it creates a thunderous shockwave. The impact doesn't just damage "
        "your target - it reverberates through the battlefield, stunning nearby enemies "
        "and demonstrating the overwhelming might of a true master guardian.");

    addPrerequisite("guilds/werric-knight/shield/unbreakable-will.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":29]));
    addSpecification("scope", "area");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 120);
    addSpecification("stamina point cost", 140);
    addSpecification("command template", "thunderous impact");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::slam## "
        "##InitiatorPossessive## shield down with thunderous force, the shockwave "
        "rippling through the battlefield!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":70,
        "base damage":50,
        "range":85
    ]),
    ([
        "probability":30,
        "base damage":100,
        "range":170
    ]) }));

    addSpecification("modifiers", ({
        ([
            "type": "research",
            "research item": "/guilds/werric-knight/shield/thunderous-blow.c",
            "name": "Thunderous Blow",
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
