//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Old Skipper");
    short("Old Skipper, a one-eared harbor tomcat");
    description("The sea-grey tomcat watches Beryn's fish baskets with "
        "one bright eye. A nick removes the tip of his left ear.");
    Gender("male");
    Race("cat");
    SetUpPersonaOfLevel("cat", 2);
    addAlias("tomcat");
    addTrait("/lib/instances/traits/personality/timid.c");
    addConversation("/areas/eledhel/southern-city/characters/docks/"
        "old-skipperConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c"));
}
