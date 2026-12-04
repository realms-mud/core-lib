//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's Clarity");
    addSpecification("source", "runeskald");
    addSpecification("description", "A scholarly ancestor lends the "
        "runeskald their focused mind, improving spell point recovery "
        "and reducing the spell point cost of invocations.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 5]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-vigil.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestor's clarity");
    addSpecification("use ability message",
        "##InitiatorName##'s thoughts sharpen as an ancestor's focused mind overlays their own.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 6);

    addSpecification("bonus heal spell points", 4);
    addSpecification("bonus spell points", 15);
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
