//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Hymn of Wrath");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald channels primal wrath "
        "into a sustained hymn, greatly increasing damage and strength "
        "while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 13]));
    addPrerequisite("/guilds/runeskald/song-of-power/war-chant.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing hymn of wrath");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the hymn of wrath, voice deepening with primal fury.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 12);

    addSpecification("bonus damage", 6);
    addSpecification("bonus strength", 3);
    addSpecification("bonus attack", 3);
    addSpecification("duration", 25);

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
            "rate": 0.06
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/song-of-power/war-chant.c",
            "name": "War Chant",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
