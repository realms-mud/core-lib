//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's Eye");
    addSpecification("source", "runeskald");
    addSpecification("description", "An ancestor's watchful eye guides the "
        "runeskald's perception, granting improved awareness and the "
        "ability to sense nearby spirits.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 3]));
    addPrerequisite("/guilds/runeskald/ancestral-might/spirit-tongue.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestor's eye");
    addSpecification("use ability message",
        "##InitiatorName##'s gaze sharpens with borrowed ancestral sight.");

    addSpecification("spell point cost", 20);
    addSpecification("stamina point cost", 6);

    addSpecification("bonus perception", 4);
    addSpecification("bonus wisdom", 1);
    addSpecification("duration", 40);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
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
