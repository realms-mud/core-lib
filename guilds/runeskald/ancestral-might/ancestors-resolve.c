//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's Resolve");
    addSpecification("source", "runeskald");
    addSpecification("description", "The unbreakable resolve of a legendary "
        "ancestor fills the runeskald, granting a bonus to maximum stamina "
        "points and stamina recovery.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 6]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-shield.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestor's resolve");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::draw## on an ancestor's resolve, breathing steadier and standing taller.");

    addSpecification("spell point cost", 25);
    addSpecification("stamina point cost", 8);

    addSpecification("bonus stamina points", 25);
    addSpecification("bonus heal stamina", 3);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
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
