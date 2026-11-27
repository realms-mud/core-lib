//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

private string QuestPath =
    "/areas/eledhel/southern-city/quests/pier-three-lamp.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    string outcome = player->questState(QuestPath);

    player->addExperience(50);
    if (outcome == "lamp reported")
    {
        tell_object(player, "Faler records your report and issues Taren "
            "a one-copper fine under lantern law.\n");
    }
    else if (outcome == "secret kept")
    {
        tell_object(player, "Irielle thanks you for letting Taren keep "
            "his private vigil.\n");
    }
    else if (outcome == "church lamp")
    {
        tell_object(player, "Caelwen records the pier lamp as a church "
            "light; Sileth will tend it for the lost.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Lamp at the End of Pier Three");
    setDescription("Irielle asks me to learn why the end-of-pier lamp "
        "keeps burning after she puts it out.");
    addState("started", "Irielle asked me to investigate the pier-three "
        "lamp after the midnight watch change.");
    addState("ready", "Taren relights the pier lamp for his "
        "lost son. It is a private vigil, not a ghost.");
    addResolution("lamp reported", "I reported Taren's vigil to Faler. "
        "He records a small fine under lantern law.", "reportPierLamp");
    addResolution("secret kept", "I kept Taren's vigil private at "
        "Irielle's request.", "keepTarenSecret");
    addResolution("church lamp", "I asked Caelwen to make the pier lamp "
        "a church light for the lost.", "makePierLampChurchLight");
    addTransition("started", "ready", "identifyTarenLamp");
    setInitialState("started");
}
