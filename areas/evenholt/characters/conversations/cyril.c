//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Cyril studies your face, then "
        "writes on a slate: 'Aglaradan receives visitors after the "
        "morning round. The kitchen is open now.'");
    addTopic("the household", "@D@He writes: 'I keep the store list, "
        "the guest rooms, and the gate key. My sister Maudrey keeps "
        "the pot and reminds the house to eat.'");
    addTopic("the west trail", "@D@He draws a line west, then marks "
        "two streams. Beneath it he writes: 'Take the ridge in rain. "
        "The low ford floods without warning.'");
    addResponse("first conversation", "Who lives at Evenholt?",
        "@D@You ask about the house beyond the orchard.");
    addResponseTopic("first conversation", "Who lives at Evenholt?",
        "the household");
    addResponse("first conversation", "Which trail is safest?",
        "@D@You point toward the wooded trail.");
    addResponseTopic("first conversation", "Which trail is safest?",
        "the west trail");
}
