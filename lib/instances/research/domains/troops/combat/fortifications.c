//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/research/researchTree.c";

/////////////////////////////////////////////////////////////////////////////
public void EmplacementResearch()
{
    string research =
        "/lib/instances/research/domains/troops/combat/fortifications/"
        "emplacement-command.c";

    addResearchElement(research);
    addChild(research,
        "/lib/instances/research/domains/troops/combat/fortifications/root.c");
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Fortification Command");
    Description("This research tree tracks the knowledge required to "
        "coordinate staffed fixed emplacements.");
    Source("domains");
    addPrerequisite(
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        (["type": "research"]));
    addResearchElement(
        "/lib/instances/research/domains/troops/combat/fortifications/root.c");
    TreeRoot(
        "/lib/instances/research/domains/troops/combat/fortifications/root.c");

    EmplacementResearch();
}
