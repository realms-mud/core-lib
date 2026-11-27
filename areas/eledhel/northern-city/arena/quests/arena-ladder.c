//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/quests/questItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void advanceState(object player, string state)
{
    questItem::advanceState(player, state);
    player->onStateChanged(this_object(), state);
}

/////////////////////////////////////////////////////////////////////////////
public void rewardArenaLadder(object player)
{
    if (objectp(player))
    {
        player->addExperience(150);
        tell_object(player, "You gain 150 experience for the Arena Ladder.\n");
    }
}

/////////////////////////////////////////////////////////////////////////////
protected void addResolution(string state, string description, string event,
    string fromState)
{
    addState(state, description);
    addTransition(fromState, state, event);
    addFinalState(state, "success");
    addEntryAction(state, "rewardArenaLadder");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setName("The Arena Ladder");
    setDescription("Join Hardwin Vell's optional, nonlethal practice "
        "ladder. Each bout begins only when you choose to enter.");
    addState("started", "I agreed to enter Hardwin Vell's Arena Ladder. "
        "The first practice bout will begin only when I ask for it.");
    addState("staff bout", "I chose to enter the staff practice bout and "
        "completed it safely.");
    addState("spear bout", "I chose to enter the spear practice bout and "
        "completed it safely.");
    addState("bribe offered", "Garth offered coin to fix the ladder. I "
        "can refuse, report him, or accept and withdraw.");
    addState("bribe refused", "I refused Garth's offer and kept the "
        "contest honest.");
    addState("bribe reported", "I reported Garth's attempt to fix the "
        "bouts to Hardwin.");
    addState("bribe accepted", "I accepted Garth's coin and withdrew "
        "from the ladder before another bout.");
    addState("swordsman bout", "I chose the swordsman practice bout and "
        "completed it safely.");
    addState("flail bout", "I chose the flail practice bout and "
        "completed it safely.");
    addState("final offered", "The ladder is complete. Kesta's friendly "
        "practice bout is optional.");
    addTransition("started", "staff bout", "takeStaffBout");
    addTransition("staff bout", "spear bout", "takeSpearBout");
    addTransition("spear bout", "bribe offered", "offerBribe");
    addTransition("bribe offered", "bribe refused", "refuseBribe");
    addTransition("bribe offered", "bribe reported", "reportBribe");
    addTransition("bribe offered", "bribe accepted", "acceptBribe");
    addTransition("bribe refused", "swordsman bout", "takeSwordsmanBout");
    addTransition("bribe reported", "swordsman bout", "takeSwordsmanBout");
    addTransition("swordsman bout", "flail bout", "takeFlailBout");
    addTransition("flail bout", "final offered", "offerKestaBout");
    addFinalState("bribe accepted", "failure");
    addResolution("champion ribbon", "I completed the Arena Ladder and "
        "chose Kesta's friendly, nonlethal practice bout. Hardwin awarded "
        "me a champion's ribbon.", "acceptKestaBout", "final offered");
    addResolution("ladder complete", "I completed the four ladder bouts "
        "and chose not to challenge Kesta. Hardwin awarded me a ribbon "
        "for the ladder.", "declineKestaBout", "final offered");
    setInitialState("started");
}
