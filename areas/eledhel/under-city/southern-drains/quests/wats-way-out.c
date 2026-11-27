//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/minlach/quests/local-quest.c";

private string QuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/wats-way-out.c";

/////////////////////////////////////////////////////////////////////////////
public void rewardLocalWork(object player)
{
    string outcome = player->questState(QuestPath);

    player->addExperience(75);
    if (outcome == "apprenticed to Sabeth")
    {
        tell_object(player, "Sabeth takes Wat on as an apprentice. He "
            "shares a sketch of the public drain route he knows; it "
            "shows no concealed passages.\n");
    }
    else
    {
        tell_object(player, "Averin records Wat's testimony in a "
            "protected hearing. Wat gives you his account of the public "
            "drains, and the crew will know he spoke.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("Wat's Way Out");
    setDescription("Help Wat leave the outfall rooms before the rising "
        "tide cuts off his route.");
    addState("started", "Sabeth or Old Skipper pointed me toward Wat, "
        "who is hiding in the outfall rooms and wants to leave the crew.");
    addState("ready", "Wat is hiding on a raised shelf in the "
        "outfall channel. I can take him to Sabeth or the Halls.");
    addResolution("apprenticed to Sabeth", "I brought Wat to Sabeth. "
        "He becomes her apprentice and is no longer a witness against "
        "the crew.", "takeWatToSabeth");
    addResolution("testified at the Halls", "I brought Wat to the Halls. "
        "Averin records his testimony, and the crew knows who spoke.",
        "takeWatToHalls");
    addTransition("started", "ready", "findWat");
    setInitialState("started");
}
