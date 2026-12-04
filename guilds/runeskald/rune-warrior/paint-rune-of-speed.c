//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Paint Rune of Speed");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald paints the rune of speed "
        "on their legs, granting a temporary bonus to attack and dodge.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 2]));
    addPrerequisite("/guilds/runeskald/rune-warrior/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "paint rune of speed");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::trace## the rune of speed down their legs, moving with sudden quickness.");

    addSpecification("stamina point cost", 12);
    addSpecification("spell point cost", 8);

    addSpecification("bonus attack", 3);
    addSpecification("bonus dodge", 2);
    addSpecification("duration", 8);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "dexterity",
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
