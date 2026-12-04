//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Twin Spirit Aspect");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald simultaneously invokes "
        "both the warrior and guardian spirit aspects, gaining the combined "
        "benefits of both for a sustained period.");

    addPrerequisite("/guilds/runeskald/spirit-war/spirit-war-mastery.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "invoke twin spirit aspect");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::blaze## with two spirit-lights as warrior and guardian aspects merge within.");

    addSpecification("spell point cost", 60);
    addSpecification("stamina point cost", 20);

    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 7);
    addSpecification("bonus armor class", 6);
    addSpecification("bonus soak", 5);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "attribute",
            "name": "strength",
            "formula": "additive",
            "rate": 0.07
        ]),
        ([
            "type": "attribute",
            "name": "constitution",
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
