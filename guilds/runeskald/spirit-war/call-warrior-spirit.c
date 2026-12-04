//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Call Warrior Spirit");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald calls a warrior spirit "
        "into their body, granting a sustained bonus to attack and damage "
        "as the spirit guides their strikes.");

    addPrerequisite("/guilds/runeskald/spirit-war/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke call warrior spirit");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::call## a warrior spirit into their body, eyes flickering with ancestral fire.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus attack", 5);
    addSpecification("bonus damage", 6);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
