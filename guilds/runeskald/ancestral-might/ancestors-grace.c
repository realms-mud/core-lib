//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Ancestor's Grace");
    addSpecification("source", "runeskald");
    addSpecification("description", "An ancestor who was known for their "
        "agility and precision lends the runeskald their grace, improving "
        "attack, dodge, and dexterity.");

    addPrerequisite("level",
        (["type": "level", "guild": "runeskald", "value": 7]));
    addPrerequisite("/guilds/runeskald/ancestral-might/spirit-bond.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke ancestor's grace");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::move## with sudden ancestral grace, motions flowing with borrowed precision.");

    addSpecification("spell point cost", 28);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus attack", 3);
    addSpecification("bonus dodge", 3);
    addSpecification("bonus dexterity", 2);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "wisdom",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "skill",
            "name": "spellcraft",
            "formula": "logarithmic",
            "rate": 1.05
        ])
    }));
}
