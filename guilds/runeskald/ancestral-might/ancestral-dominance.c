//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestral Dominance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald draws on the will of "
        "their most powerful ancestors to project an aura of dominance "
        "that weakens enemy resolve and slightly improves the runeskald's "
        "combat effectiveness.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 12]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-wail.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/ancestral-might/wrathful-barrage.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestral dominance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::radiate## the crushing will of countless ancestors, bending the battlefield to their dominance.");

    addSpecification("spell point cost", 38);
    addSpecification("stamina point cost", 14);

    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 3);
    addSpecification("bonus armor class", 3);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.08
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
            "rate": 1.20
        ])
    }));
}
