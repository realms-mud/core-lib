//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Primal Beast Eternal");
    addSpecification("source", "druid");
    addSpecification("description", "This research marks the druid as a primal beast eternal - the apex of wild shape mastery.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "druid",
            "value": 69
        ]));

    addPrerequisite("/guilds/druid/wild-shape/root.c",
        ([ "type": "research" ]));

    addPrerequisite("/guilds/druid/wild-shape/avatar-eternal.c",
        ([ "type": "research" ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus strength", 3);
    addSpecification("bonus constitution", 3);
    addSpecification("bonus dexterity", 3);
    addSpecification("bonus attack", 3);
    addSpecification("bonus damage", 3);
    addSpecification("bonus dodge", 3);
    addSpecification("bonus hit points", 75);
}
