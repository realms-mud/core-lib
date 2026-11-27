//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Saelwen points out the blue cloth "
        "on her left arm. @S@'The mark tells visitors that I guide this "
        "road. Keep to the dressed stone at the bends and ask before "
        "taking the stair down to the harbour.'");
    addTopic("the flags", "@S@'The lookouts use nautical flags to signal "
        "between the coast, the road, and the bay. Read the flags from "
        "the ledge before you set out; the harbor crew has the final "
        "word on a launch.'");
    addTopic("the Mouth", "@S@'The Mouth is not a shortcut. Its current "
        "crosses itself, and granite teeth lie just below the water. "
        "The small craft stay inside unless their crew knows the tide.'");
    addTopic("the road", "@D@She traces three turns along the stone. "
        "@S@'Wagons can make the bends if they take them slowly. "
        "A laden cart should not try to pass another on the narrow shelf.'");
    addTopic("the guide's mark", "@D@Saelwen ties the strip back above "
        "her wrist. @S@'Guides wear blue on the left arm with the "
        "house insignia. It lets visitors recognize us at a distance.'");
    addResponse("first conversation", "What does the blue cloth mean?",
        "@S@'Look for the blue strip on my left arm. It carries the "
        "house insignia and marks me as a guide.'");
    addResponseTopic("first conversation",
        "What does the blue cloth mean?", "the guide's mark");
    addResponse("first conversation", "How do I reach the boats?",
        "@S@'Follow the road east to the stair. At the landing, keep "
        "to the inner wall; the last turn opens onto the small-craft pier.'");
    addResponse("first conversation", "Can I sail through the Mouth?",
        "@S@'Ask the harbor crew. They will tell you whether the water "
        "is fit for a boat today.'");
    addResponseTopic("first conversation", "Can I sail through the Mouth?",
        "the Mouth");
    addResponse("the flags", "What do the flags say now?",
        "@D@She studies the signal line before answering. "
        "@S@'I can tell you what is flying, not what the tide will "
        "do by the time you reach the pier. Ask there before launching.'");
    addResponse("the road", "Why are the turns so tight?",
        "@S@'The road follows the granite, not the other way round. "
        "Keep to the cut track and do not lean over the outer edge.'");
}
