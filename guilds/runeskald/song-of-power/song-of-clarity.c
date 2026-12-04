//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Song of Clarity");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a clear, focused "
        "clarity-song that improves spell point recovery and intelligence "
        "while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 8]));
    addPrerequisite("/guilds/runeskald/song-of-power/song-of-endurance.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing song of clarity");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the clarity-song, mind sharpening with each measure.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus spell points", 20);
    addSpecification("bonus heal spell points", 3);
    addSpecification("bonus intelligence", 1);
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
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.05
        ])
    }));
}
