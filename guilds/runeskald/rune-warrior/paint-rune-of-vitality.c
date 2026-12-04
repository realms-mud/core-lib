//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Vitality");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints a rune of vitality "
        "across their torso and back, dramatically improving hit point "
        "recovery and maximum hit points.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 9]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-resilience.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke paint rune of vitality");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::inscribe## a glowing rune of vitality across their torso.");

    addSpecification("spell point cost", 28);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus hit points", 25);
    addSpecification("bonus heal hit points", 4);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
