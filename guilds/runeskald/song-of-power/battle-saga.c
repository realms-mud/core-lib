//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Battle Saga");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a heroic tale of "
        "ancient battle, filling themselves with the power of legendary "
        "warriors. Grants a sustained bonus to attack and damage.");

    addPrerequisite("singing",
        (["type": "skill", "value": 1]));
    addPrerequisite("/guilds/runeskald/song-of-power/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing battle saga");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::sing## of ancient battles and fell deeds.");
    addSpecification("spell point cost", 15);

    addSpecification("bonus attack", 3);
    addSpecification("bonus damage", 2);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.03
        ])
    }));
}
