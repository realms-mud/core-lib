//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Dragon's Presence");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the ability to channel a dragon's majesty.");

    addPrerequisite("/guilds/ranger/natures-ally/eagles-might.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 33
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("cooldown", 10);
    addSpecification("stamina point cost", 60);
    addSpecification("command template", "dragons presence");
    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);

    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::channels## "
        "the presence of a dragon.");
}
