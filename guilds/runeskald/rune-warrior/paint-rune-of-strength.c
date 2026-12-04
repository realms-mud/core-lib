//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Strength");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the rune of "
        "strength on their own skin with blood and ash, channelling "
        "raw power into their body. Grants a timed attack and damage "
        "bonus that fades after several rounds.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/rune-warrior/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of strength");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## the rune of strength on their skin in blood and ash.");

    addSpecification("stamina point cost", 15);
    addSpecification("spell point cost", 10);

    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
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
