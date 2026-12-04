//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestral Ascendance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald merges partially with "
        "the spirit realm, becoming a conduit of pure ancestral power. "
        "Grants tremendous bonuses to all combat attributes and recovery "
        "while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 20]));
    addPrerequisite("/guilds/runeskald/ancestral-might/war-mantle.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/ancestral-might/spirit-legion.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestral ascendance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::ascend## briefly into the spirit realm, blazing with the combined might of all their ancestors.");

    addSpecification("spell point cost", 70);
    addSpecification("stamina point cost", 30);

    addSpecification("bonus attack", 7);
    addSpecification("bonus damage", 7);
    addSpecification("bonus armor class", 7);
    addSpecification("bonus soak", 5);
    addSpecification("bonus heal hit points", 5);
    addSpecification("bonus heal stamina", 5);
    addSpecification("bonus wisdom", 3);
    addSpecification("duration", 20);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.12
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/ancestral-might/war-mantle.c",
            "name": "Ancestor's War Mantle",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.30
        ])
    }));
}
