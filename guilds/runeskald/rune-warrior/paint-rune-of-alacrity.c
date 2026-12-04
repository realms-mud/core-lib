//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Alacrity");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints runes of alacrity "
        "across their arms and shoulders, temporarily granting a powerful "
        "attack bonus and improving combat accuracy.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 6]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-speed.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of alacrity");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## runes of alacrity across their arms, movements sharpening instantly.");

    addSpecification("stamina point cost", 18);
    addSpecification("spell point cost", 12);

    addSpecification("bonus attack", 4);
    addSpecification("bonus dexterity", 2);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "dexterity",
            "formula": "additive",
            "rate": 0.06
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/rune-warrior/paint-rune-of-speed.c",
            "name": "Paint Rune of Speed",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.20
        ])
    }));
}
