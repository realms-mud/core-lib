//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/linwaeth/quests/local-quest.c";

protected void Setup()
{
    setName("The Black Beam");
    setDescription("Help Hesta Inaeus brace the old beam and recover "
        "the keepsake hidden in the cellar beneath the Looming Stag.");
    addState("started", "Hesta asked you to help with the black beam.");
    addState("beam braced", "Johan the Younger set a sound brace beneath "
        "the scorched beam.");
    addState("cellar opened", "Doran opened the old hatch beneath the "
        "Looming Stag.");
    addState("ready", "You found the child's knife and the list of names "
        "from young Inaeus's old feud.");
    addTransition("started", "beam braced", "braceBeam");
    addTransition("beam braced", "cellar opened", "openOldCellar");
    addTransition("cellar opened", "ready", "findChildKnife");
    addResolution("kept the knife", "You kept the knife and its list "
        "of names as a reminder of a boyhood feud.", "keepKnife");
    addResolution("returned the knife", "You returned the keepsake to "
        "Hesta, who will decide what to tell her son.", "returnKnifeToHesta");
    addResolution("sent the knife", "Cass will send the knife and the "
        "names to her brother in the capital.", "sendKnifeWithCass");
    setInitialState("started");
}
