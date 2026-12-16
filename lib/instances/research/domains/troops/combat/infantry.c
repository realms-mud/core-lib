//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/researchTree.c";

/////////////////////////////////////////////////////////////////////////////
public void AttackResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-attack.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/infantry/root.c");
}

/////////////////////////////////////////////////////////////////////////////
public void DamageResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-damage.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/infantry/root.c");
}

/////////////////////////////////////////////////////////////////////////////
public void DefenseResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-defense.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/infantry/root.c");
}


/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Infantry Research");
    Description("This research tree tracks the knowledge required to enhance "
        "ones infantry combat abilities.");
    Source("domains");
    addResearchElement(
        "/lib/instances/research/domains/troops/combat/infantry/root.c");
    TreeRoot("/lib/instances/research/domains/troops/combat/infantry/root.c");

    AttackResearch();
    DamageResearch();
    DefenseResearch();
}
