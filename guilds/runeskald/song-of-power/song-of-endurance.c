//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Song of Endurance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a slow, powerful "
        "endurance song that improves their maximum hit points and "
        "constitution while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 4]));
    addPrerequisite("/guilds/runeskald/song-of-power/skalds-vigil.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing song of endurance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the endurance song, voice resonating with deep fortitude.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus hit points", 20);
    addSpecification("bonus constitution", 2);
    addSpecification("duration", 35);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.05
        ])
    }));
}
