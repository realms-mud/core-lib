//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Saga of Endurance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a long endurance "
        "saga that dramatically improves stamina and stamina recovery "
        "while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 10]));
    addPrerequisite("/guilds/runeskald/song-of-power/saga-of-swiftness.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing saga of endurance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## a saga of endurance, their voice steady and relentless.");

    addSpecification("spell point cost", 28);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus stamina points", 30);
    addSpecification("bonus heal stamina", 5);
    addSpecification("duration", 35);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
