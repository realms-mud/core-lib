//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Basil;
object Conversation;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("basilcanontest");
    Player->colorConfiguration("none");
    Basil = clone_object("/areas/minlach/characters/basil/basil.c");
    Conversation = load_object(
        "/areas/minlach/characters/basil/startingConversation.c");
    set_this_player(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Basil))
    {
        destruct(Basil);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
void BasilUsesTheDalthrenAegisIdentityAndPersona()
{
    ExpectEq("maegenstryd", Basil->Race());
    ExpectEq("aegis guard", Basil->persona());
}

/////////////////////////////////////////////////////////////////////////////
void BasilAndHalgaladhHaveAGuardedTharlenConversation()
{
    ExpectTrue(Conversation->speakMessage(
        "first conversation", Player, Basil));
    ExpectTrue(Conversation->speakMessage("Tharlen", Player, Basil));
}
