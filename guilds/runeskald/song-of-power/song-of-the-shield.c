//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Song of the Shield");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a deep resonant "
        "song that hardens flesh and bone, granting a sustained bonus to "
        "armor class and soak.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 4]));
    addPrerequisite("/guilds/runeskald/song-of-power/song-of-endurance.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing song of the shield");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::intone## a resonant song that hardens their flesh like iron.");

    addSpecification("spell point cost", 22);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus armor class", 4);
    addSpecification("bonus soak", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "charisma",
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
