//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Warding");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints a ward rune "
        "across their torso, temporarily improving their soak against "
        "physical blows.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/rune-warrior/paint-rune-of-iron.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of warding");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::paint## a ward rune across their torso, skin shimmering with protection.");

    addSpecification("stamina point cost", 15);
    addSpecification("spell point cost", 10);

    addSpecification("bonus soak", 4);
    addSpecification("bonus armor class", 3);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.05
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
