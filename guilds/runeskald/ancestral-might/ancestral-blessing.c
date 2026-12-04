//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestral Blessing");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald calls upon the spirits of "
        "their ancestors to grant endurance and resilience. Provides a "
        "sustained bonus to hit points and defense while the blessing holds.");

    addPrerequisite("/guilds/runeskald/ancestral-might/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestral blessing");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::call## upon the ancestors, wreathed briefly in spirit-light.");

    addSpecification("spell point cost", 30);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus hit points", 30);
    addSpecification("bonus armor class", 3);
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
        ])
    }));
}
