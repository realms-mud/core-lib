//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Target;
object Seneschal;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    object database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    database.PrepDatabase();

    object dataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    dataAccess.savePlayerData(database.Gorthaur());

    destruct(dataAccess);
    destruct(database);
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("gorthaur");
    Player.Race("human");
    Player.create();

    Target = clone_object("/lib/tests/support/conversations/testNPC.c");
    Target.resetConversationState();
    Target.create();

    move_object(Player, this_object());
    move_object(Target, this_object());
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
    destruct(Target);
    if (Seneschal)
    {
        destruct(Seneschal);
    }
}

/////////////////////////////////////////////////////////////////////////////
void TalkToTargetInitiatesConversation()
{
    ExpectTrue(Player.executeCommand("talk to fred"));
    ExpectSubStringMatch("We start talking for the first time.*1.*OK", 
        implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void TalkTargetInitiatesConversation()
{
    ExpectTrue(Player.executeCommand("talk fred"));
    ExpectSubStringMatch("We start talking for the first time.*1.*OK",
        implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void TalkWithoutTargetInitiatesConversation()
{
    ExpectTrue(Player.executeCommand("talk"));
    ExpectSubStringMatch("We start talking for the first time.*1.*OK",
        implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void RepeatWillRepeatConversation()
{
    ExpectTrue(Player.executeCommand("talk fred"));
    ExpectSubStringMatch("We start talking for the first time.*1.*OK",
        implode(Player.caughtMessages(), " "));

    Player.resetCatchList();
    ExpectFalse(Player.caughtMessage());
    ExpectTrue(Player.executeCommand("repeat fred"));
    ExpectSubStringMatch("We start talking for the first time.*1.*OK",
        implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void CanTraverseConversationTree()
{
    command("talk to fred", Player);
    ExpectSubStringMatch("We start talking for the first time.*1.*OK",
        implode(Player.caughtMessages(), " "));

    Player.resetCatchList();
    command("1", Player);
    ExpectSubStringMatch("Then let's talk", Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CanTraverseConversationSecondTimeWithDifferentConversation()
{
    command("talk to fred", Player);
    command("1", Player);
    command("1", Player);
    Player.resetCatchList();

    command("talk to fred", Player);
    command("2", Player);
    ExpectSubStringMatch("A bitterly frigid chill emanates from the thing", 
        implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void OwnerCanOpenDomainManagementThroughSeneschal()
{
    Player.addPlayerHolding("argalach castle");

    Seneschal = clone_object("/lib/realizations/seneschal.c");
    Seneschal.create();
    Seneschal.Name("seneschal");
    Seneschal.addAlias("seneschal");
    Seneschal.setLeader(Player, 1);
    Seneschal.setLocation("argalach castle");
    move_object(Seneschal, this_object());

    ExpectTrue(Player.executeCommand("talk to seneschal"));
    ExpectSubStringMatch("Domain Management.*Main Menu",
    implode(Player.caughtMessages(), " "));
}

/////////////////////////////////////////////////////////////////////////////
void NonOwnerCannotOpenDomainManagementThroughSeneschal()
{
    object visitor = clone_object("/lib/tests/support/services/mockPlayer.c");
    visitor.Name("visitor");
    visitor.Race("human");
    visitor.create();
    move_object(visitor, this_object());

    Player.addPlayerHolding("argalach castle");
    Seneschal = clone_object("/lib/realizations/seneschal.c");
    Seneschal.create();
    Seneschal.Name("seneschal");
    Seneschal.addAlias("seneschal");
    Seneschal.setLeader(Player, 1);
    Seneschal.setLocation("argalach castle");
    move_object(Seneschal, this_object());

    ExpectTrue(visitor.executeCommand("talk to seneschal"));
    ExpectSubStringMatch("We start talking for the first time",
    implode(visitor.caughtMessages(), " "));

    destruct(visitor);
}
