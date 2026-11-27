//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Lethiel sets a clean cloth "
        "beside the basin. @S@'The aid tent is for small injuries and "
        "sensible questions. The city has a proper healer for anything "
        "that needs more than clean water.'");
    addTopic("camp", "@S@'The training square is roped off when it is "
        "in use. The rest of the camp is quiet enough to hear the "
        "stream, if no one is hammering a tent peg.'");
    addTopic("care", "@S@'Wash a cut before you wrap it. A clean "
        "bandage is worth more than a brave story about ignoring it.'");
    addResponse("first conversation", "What is this tent for?",
        "@D@She points to the orderly shelf of linen.");
    addResponseTopic("first conversation", "What is this tent for?",
        "care");
    addResponse("first conversation", "Is the camp on alert?",
        "@D@She glances across the calm drill square.");
    addResponseTopic("first conversation", "Is the camp on alert?",
        "camp");
}
