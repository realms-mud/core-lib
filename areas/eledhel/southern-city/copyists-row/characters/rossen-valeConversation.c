//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/modules/conversations/baseConversation.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addTopic("first conversation", "@D@Rossen turns a book carefully "
        "in both hands. @S@'A binding can be repaired without hiding "
        "the age of its pages.'");
    addTopic("book repair", "@S@'Bring me a loose board or split seam. "
        "I mend what I can and leave old annotations legible.'");
    addResponse("first conversation", "Can you mend this binding?",
        "@D@Rossen points to the workbench.");
    addResponseTopic("first conversation", "Can you mend this binding?",
        "book repair");
}
