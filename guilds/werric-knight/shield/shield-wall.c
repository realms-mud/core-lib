//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/sustainedResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Shield Wall");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "This research provides the user with the "
        "ability to raise their shield in a defensive posture, significantly "
        "increasing defense at the cost of reduced mobility.");

    addSpecification("limited by", (["equipment":({ "shield" }) ]));

    addPrerequisite("/guilds/werric-knight/shield/defensive-stance.c",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 7
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 10);
    addSpecification("bonus shield", 5);
    addSpecification("bonus defense", 10);
    addSpecification("bonus armor class", 5);
    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name" : "shield",
            "formula" : "logarithmic",
            "rate" : 1.05
        ])
    }));

    addSpecification("command template", "shield wall");
    addSpecification("use ability activate message", "##InitiatorName## "
        "##Infinitive::raise## ##InitiatorPossessive## shield in a defensive wall!");
    addSpecification("use ability deactivate message", "##InitiatorName## "
        "##Infinitive::lower## ##InitiatorPossessive## shield.");
}
