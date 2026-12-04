//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Endurance");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints runes of endurance "
        "along their spine, temporarily boosting maximum stamina and "
        "stamina recovery.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 6]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-warding.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of endurance");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## runes of endurance along their spine, breathing easier.");

    addSpecification("stamina point cost", 12);
    addSpecification("spell point cost", 10);

    addSpecification("bonus stamina points", 25);
    addSpecification("bonus heal stamina", 3);
    addSpecification("duration", 10);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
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
