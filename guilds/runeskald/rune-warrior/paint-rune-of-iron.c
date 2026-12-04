//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Iron");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the rune of iron "
        "on their own skin, hardening their body against blows. Grants a "
        "timed armor class and constitution bonus that fades after several rounds.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/rune-warrior/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of iron");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## the rune of iron on their skin, flesh hardening like metal.");

    addSpecification("stamina point cost", 15);
    addSpecification("spell point cost", 10);

    addSpecification("bonus armor class", 4);
    addSpecification("bonus constitution", 2);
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
