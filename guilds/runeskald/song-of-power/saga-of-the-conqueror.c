//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Saga of the Conqueror");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a stirring saga of "
        "conquest that greatly improves attack, damage, and hit point "
        "recovery while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 14]));
    addPrerequisite("/guilds/runeskald/song-of-power/saga-of-the-hero.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/song-of-power/hymn-of-wrath.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing saga of the conqueror");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## a saga of conquest, voice resonating with fierce power.");

    addSpecification("spell point cost", 38);
    addSpecification("stamina point cost", 14);

    addSpecification("bonus attack", 5);
    addSpecification("bonus damage", 5);
    addSpecification("bonus heal hit points", 4);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate": 0.09
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
