//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Devastation");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the ultimate damage "
        "rune across their weapon arm, granting a powerful temporary bonus "
        "to damage and attack.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 12]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-fury.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of devastation");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## the rune of devastation down their weapon arm, the air crackling with power.");

    addSpecification("stamina point cost", 22);
    addSpecification("spell point cost", 15);

    addSpecification("bonus damage", 6);
    addSpecification("bonus attack", 4);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/rune-warrior/paint-rune-of-fury.c",
            "name": "Paint Rune of Fury",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
