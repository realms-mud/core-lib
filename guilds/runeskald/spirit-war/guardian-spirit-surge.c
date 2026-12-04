//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Guardian Spirit Surge");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald surges the guardian "
        "spirit's power to its peak, temporarily gaining a dramatic bonus "
        "to soak and armor class as the spirit forms a near-solid barrier "
        "around them.");

    addPrerequisite("/guilds/runeskald/spirit-war/spirit-hardening.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke guardian spirit surge");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::surge## the guardian spirit to full force, encased in rippling spirit-light.");

    addSpecification("spell point cost", 45);
    addSpecification("stamina point cost", 12);

    addSpecification("bonus soak", 8);
    addSpecification("bonus armor class", 7);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
