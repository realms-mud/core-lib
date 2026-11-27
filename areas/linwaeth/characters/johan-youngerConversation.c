//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/areas/linwaeth/characters/quest-conversation.c";

protected void Setup()
{
    addTopic("first conversation", "@S@'My father is at the forge. "
        "I am helping the Stag keep its roof and beams above the horses.'");
    addTopic("beam bracing", "@S@'I can wedge the black beam while "
        "Doran opens the hatch. Keep clear until the brace holds.'");
    addTopicEvent("beam bracing", "braceBeam");
    addResponse("first conversation", "Can you help Hesta with the beam?",
        "@S@'Yes. I know where to set the brace so it carries the load.'");
    addResponseTopic("first conversation",
        "Can you help Hesta with the beam?", "beam bracing");
}
