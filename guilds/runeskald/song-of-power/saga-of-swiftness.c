//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Saga of Swiftness");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings the saga of the "
        "fleet-footed hero, granting a bonus to attack and dodge "
        "while maintained.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 6]));
    addPrerequisite("/guilds/runeskald/song-of-power/battle-saga.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing saga of swiftness");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::begin## the saga of the swift, footwork quickening with the rhythm.");

    addSpecification("spell point cost", 22);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus attack", 3);
    addSpecification("bonus dodge", 3);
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
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.05
        ])
    }));
}
