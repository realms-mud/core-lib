//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/research/researchTree.c";

/////////////////////////////////////////////////////////////////////////////
public void AttackResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-attack.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/cavalry/root.c");
}

/////////////////////////////////////////////////////////////////////////////
public void DamageResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-damage.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/cavalry/root.c");
}

/////////////////////////////////////////////////////////////////////////////
public void DefenseResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-defense.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/cavalry/root.c");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Cavalry Research");
    Description("This research tree tracks the knowledge required to "
        "improve cavalry formations.");
    Source("domains");
    addPrerequisite(
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        (["type": "research"]));
    addResearchElement(
        "/lib/instances/research/domains/troops/combat/cavalry/root.c");
    TreeRoot("/lib/instances/research/domains/troops/combat/cavalry/root.c");

    AttackResearch();
    DamageResearch();
    DefenseResearch();
}
