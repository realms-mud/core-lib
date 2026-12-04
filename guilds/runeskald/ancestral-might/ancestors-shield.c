//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's Shield");
    addSpecification("source", "runeskald");
    addSpecification("description", "An ancestor spirit interposes itself "
        "between the runeskald and harm, granting a sustained bonus to "
        "armor class and soak.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-vigil.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestor's shield");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::call## an ancestor to interpose themselves, a ghostly shimmer forming around them.");

    addSpecification("spell point cost", 25);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus armor class", 4);
    addSpecification("bonus soak", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.05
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
            "rate": 1.15
        ])
    }));
}
