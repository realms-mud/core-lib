//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune of Clarity");
    addSpecification("source", "runeskald");
    addSpecification("description", "A rune traced across the forehead that "
        "sharpens the runeskald's focus, granting a bonus to spell point "
        "recovery and intelligence.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 12]));
    addPrerequisite("/guilds/runeskald/elder-runes/elder-rune-lore.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "inscribe rune of clarity");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## a clarity rune on their brow, eyes suddenly sharp with focus.");

    addSpecification("spell point cost", 25);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus intelligence", 2);
    addSpecification("bonus heal spell points", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "intelligence",
            "formula": "additive",
            "rate": 0.06
        ])
    }));
}
