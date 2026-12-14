//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/researchTree.c";

/////////////////////////////////////////////////////////////////////////////
public void StewardshipResearch()
{
    string root =
        "/lib/instances/research/domains/hiring/basicHiring.c";
    string holdings =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    string administration =
        "/lib/instances/research/domains/administration/"
        "basicAdministration.c";
    string tasks = "/lib/instances/research/domains/tasks/basicTasks.c";
    string building =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    string troops =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    string keep =
        "/lib/instances/research/domains/construction/keeps/buildKeep.c";
    string infantry =
        "/lib/instances/research/domains/troops/combat/infantry/root.c";

    addResearchElement(root);
    TreeRoot(root);

    string *basicResearch = ({ holdings, administration, tasks, building,
        troops });
    foreach (string research in basicResearch)
    {
        addResearchElement(research);
        addChild(research, root);
    }

    addResearchElement(keep);
    addChild(keep, building);
    addResearchElement(infantry);
    addChild(infantry, troops);
}

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Domain Stewardship");
    Description("This research tree covers the basic knowledge required to "
        "manage holdings, staff, construction, and troops.");
    Source("domains");
    StewardshipResearch();
}
