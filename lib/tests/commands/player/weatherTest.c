//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Command;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("weather tester");
    Player.addCommands();
    Command = load_object("/lib/commands/player/weather.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CommandIsRegisteredAndRejectsExtraArguments()
{
    ExpectTrue(Player.executeCommand("weather"));
    ExpectFalse(Player.executeCommand("weather tomorrow"));
}

