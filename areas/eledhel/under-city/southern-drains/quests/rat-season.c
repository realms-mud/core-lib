//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

private string QuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/rat-season.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    string outcome = player->questState(QuestPath);

    player->addExperience(50);
    player->addMoney(5);

    if (outcome == "reported to Sabeth")
    {
        tell_object(player, "Sabeth pays five coins for the count. "
            "She will pass the feeding evidence to Fethil, and Pinch "
            "settles beside your boot as a friend.\n");
    }
    else
    {
        tell_object(player, "Sabeth pays five coins for the count. "
            "The warning reaches the feeders, who move their bread "
            "away from the old dry chamber.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Rat Season");
    setDescription("Sabeth asks for evidence explaining why the rats "
        "are fat when she is finding so few tails.");
    addState("started", "Sabeth asked me to follow the rat tracks and "
        "check the old dry chamber before deciding what to do.");
    addState("tracks checked", "The tracks repeatedly converge on the "
        "old dry chamber instead of following the runoff.");
    addState("ready", "A deliberately placed bread cache confirms that "
        "someone is feeding the rats. I can report the evidence or warn "
        "the feeders.");
    addTransition("started", "tracks checked", "inspectRatTracks");
    addTransition("tracks checked", "ready", "inspectBreadCache");
    addResolution("reported to Sabeth", "I showed Sabeth the evidence. "
        "She will sell the finding to Fethil and keep Pinch on the trail.",
        "tellSabeth");
    addResolution("feeders warned", "I asked Sabeth to warn the feeders. "
        "They moved the bread, leaving no name or route to trace.",
        "warnFeeders");
    setInitialState("started");
}
