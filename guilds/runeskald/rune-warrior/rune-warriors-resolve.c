//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Rune Warrior's Resolve");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald meditates briefly to "
        "reinforce their body runes, shoring up their defenses and "
        "stamina for the battles ahead.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 17]));
    addPrerequisite("/guilds/runeskald/rune-warrior/rune-warrior-stance.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke rune warrior's resolve");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::breathe## deeply and reinforce their body runes with focused will.");

    addSpecification("spell point cost", 30);
    addSpecification("stamina point cost", 15);

    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 4);
    addSpecification("bonus stamina points", 30);
    addSpecification("bonus heal stamina", 4);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
