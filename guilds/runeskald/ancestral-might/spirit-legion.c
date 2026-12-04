//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Spirit Legion");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald summons a full legion of "
        "ancestor spirits to encircle them, reflecting spiritual damage "
        "back at attackers and granting a sustained defensive and "
        "recovery bonus.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 11]));
    addPrerequisite("/guilds/runeskald/ancestral-might/voice-of-the-dead.c",
        (["type": "research"]));
    addPrerequisite("/guilds/runeskald/ancestral-might/ancestors-fortitude.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke spirit legion");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::summon## a legion of ancestor spirits that swirl in a protective ring.");

    addSpecification("spell point cost", 45);
    addSpecification("stamina point cost", 18);

    addSpecification("bonus damage reflection", 6);
    addSpecification("bonus armor class", 5);
    addSpecification("bonus heal hit points", 3);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.08
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "research",
            "research item": "/guilds/runeskald/ancestral-might/ancestral-blessing.c",
            "name": "Ancestral Blessing",
            "formula": "multiplicative",
            "base value": 1,
            "rate": 1.25
        ])
    }));
}
