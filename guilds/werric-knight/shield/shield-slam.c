//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/instantaneousActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Shield Slam");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have refined the shield bash into something "
        "far more devastating - a shield slam that can knock enemies off their feet "
        "and send them sprawling. The technique requires perfect timing and tremendous "
        "force, but when executed properly, it can turn the tide of battle in an instant.");

    addPrerequisite("guilds/werric-knight/shield/bastion.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":17]));
    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 80);
    addSpecification("stamina point cost", 100);
    addSpecification("command template", "shield slam ##Target##");
    addSpecification("use ability message", "##InitiatorName## ##Infinitive::slam## "
        "##InitiatorPossessive## shield into ##TargetName## with earth-shaking force!");

    addSpecification("damage type", "physical");
    addSpecification("damage hit points", ({ ([
        "probability":80,
        "base damage":35,
        "range":60
    ]),
    ([
        "probability":20,
        "base damage":70,
        "range":120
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
