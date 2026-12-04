//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Eternal Vigil");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald's entire ancestral line "
        "stands vigil around them at once, granting exceptional bonuses "
        "to all recovery rates while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 18]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestral-dominance.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-fortitude.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke eternal vigil");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::call## the entire ancestral line to stand eternal vigil, a host of spirit-lights forming.");

    addSpecification("spell point cost", 55);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus heal hit points", 6);
    addSpecification("bonus heal stamina", 6);
    addSpecification("bonus heal spell points", 6);
    addSpecification("bonus hit points", 20);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.10
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/ancestral-might/ancestral-blessing.c",
            "name": "Ancestral Blessing",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
