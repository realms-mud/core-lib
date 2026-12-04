//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "War Chant");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald bellows an ancient war "
        "chant, stirring themselves and their allies to greater ferocity. "
        "While maintained, the chant grants a bonus to attack rolls.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 5]));
    addPrerequisite("/guilds/runeskald/song-of-power/battle-saga.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing war chant");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::bellow## a thundering war chant, eyes blazing with battle-fury.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus attack", 4);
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
            "rate": 0.04
        ])
    }));
}
