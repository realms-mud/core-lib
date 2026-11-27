//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

protected void Setup()
{
    addTopic("first conversation", "@D@Ulla straightens the tenure "
        "board. @S@'The board says a rider, not a son. Lowri knows that.'");
    addTopic("the tenure", "@S@'Our rent is lighter because we send "
        "one rider and one horse for a season. I will not let the men "
        "pretend the word means only one thing.'");
    addResponse("first conversation", "Is Bram riding this season?",
        "@S@'He fell hard last year. Let him mend without shame.'");
    addResponseTopic("first conversation", "Is Bram riding this season?",
        "the tenure");
}
