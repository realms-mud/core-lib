//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/linwaeth/quests/werric-local-quest.c";

protected void Setup()
{
    setName("Grain and Knot");
    setDescription("Help the Werric chapter replace splitting ironwood "
        "practice swords and decide Davy Turner's next step.");
    addState("started", "Corin asked you to help replace the splitting "
        "practice swords.");
    addState("blanks supplied", "Ironwood blanks from Aelwen Wood are "
        "ready for Davy to turn.");
    addState("swords turned", "Davy has turned the new practice swords.");
    addState("weight set", "Johan has set the swords' balance.");
    addState("ready", "Corin has tested the swords and heard no flaw "
        "along the grain.");
    addTransition("started", "blanks supplied", "bringIronwoodBlanks");
    addTransition("blanks supplied", "swords turned", "turnPracticeSwords");
    addTransition("swords turned", "weight set", "balancePracticeSwords");
    addTransition("weight set", "ready", "testPracticeSwords");
    addWerricResolution("squire candidate", "Corin will let Davy try as "
        "a squire candidate, while Sion is told his apprentice has found "
        "a place in Linwaeth.", "recommendDavy");
    addWerricResolution("commissioned home", "Davy will return to Sion "
        "with a commission to turn ironwood practice swords for the "
        "Werric chapter.", "commissionDavyHome");
    setInitialState("started");
}
