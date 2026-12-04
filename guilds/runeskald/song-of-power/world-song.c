//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "World-Song");
    addSpecification("source", "runeskald");
    addSpecification("description", "The pinnacle of the vocal tradition: "
        "the runeskald sings in harmony with the world-song of creation "
        "itself, granting tremendous bonuses to all attributes and "
        "recovery rates while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 24]));
    addPrerequisite("/guilds/runeskald/song-of-power/primal-saga.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/song-of-annihilation.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing world-song");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the world-song, their voice resonating with the deepest currents of creation.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 28);

    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 6);
    addSpecification("bonus armor class", 5);
    addSpecification("bonus soak", 4);
    addSpecification("bonus heal hit points", 5);
    addSpecification("bonus heal stamina", 5);
    addSpecification("bonus heal spell points", 5);
    addSpecification("bonus charisma", 3);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate": 0.14
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
