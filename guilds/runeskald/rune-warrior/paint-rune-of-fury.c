//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Fury");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the rune of fury "
        "on their chest, entering a focused battle rage that temporarily "
        "increases damage output.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-strength.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of fury");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## the rune of fury across their chest, eyes blazing with battle-rage.");

    addSpecification("stamina point cost", 15);
    addSpecification("spell point cost", 10);

    addSpecification("bonus damage", 4);
    addSpecification("bonus strength", 2);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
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
