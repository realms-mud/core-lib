//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Bennic");
    short("Bennic Harl, the farm smith");
    description("Bennic keeps a small repair forge beside the threshing "
        "yard. The old burn on his wrist is from a spring flood, not "
        "the forge; he remembers the apprentice his father could not "
        "pull from the Weir Mill race. He checks every bar by sound, "
        "and lately one cheap batch has answered with a dull cough.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("blacksmith", 4);
    addConversation("/areas/eledhel/central-rural/characters/"
        "bennic/startingConversation.c");
    registerEvent(load_object(
        "/areas/eledhel/central-rural/quests/resident-events.c"));
}
