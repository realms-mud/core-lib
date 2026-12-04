//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedRitualResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Greater Swiftness");
    addSpecification("source", "druid");
    addSpecification("description", "This research grants the druid "
        "knowledge of the greater swiftness rite - using tansy and "
        "marjoram for significantly enhanced evasiveness and agility.");

    addPrerequisite("/guilds/druid/primal-rites/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/primal-rites/rite-of-swiftness.c",
        ([ "type": "research" ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 23
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("consumables", ([
        "tansy": 1,
        "marjoram": 1,
    ]));

    addSpecification("duration", 400);
    addSpecification("bonus dodge", 4);
    addSpecification("bonus parry", 3);
    addSpecification("bonus dexterity", 2);

    addSpecification("cooldown", 180);
    addSpecification("command template", "greater swiftness");
    addSpecification("use ability message", "##InitiatorName## "
        "##Infinitive::invoke## a greater swiftness, the grace of "
        "the wild cat ##Infinitive::flow## through "
        "##InitiatorPossessive## limbs.");
    addSpecification("use ability fail message", "##InitiatorName## "
        "##Infinitive::lack## the required tansy and marjoram for "
        "the greater swiftness rite.");
}
