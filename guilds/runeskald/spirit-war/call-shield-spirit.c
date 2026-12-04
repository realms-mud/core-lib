//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Call Shield Spirit");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald calls a guardian spirit "
        "to form an unseen shield, granting a sustained bonus to armor "
        "class and soak as the spirit deflects blows.");

    addPrerequisite("/guilds/runeskald/spirit-war/root.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke call shield spirit");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::summon## a guardian spirit that coils protectively around them.");

    addSpecification("spell point cost", 35);
    addSpecification("stamina point cost", 10);

    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 4);
    addSpecification("duration", 30);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "constitution",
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
