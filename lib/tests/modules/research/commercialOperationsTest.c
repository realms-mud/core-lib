//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Research;
string TreePath = "/lib/instances/research/trading/commercialOperations.c";
string RootPath = "/lib/instances/research/trading/basicCommerce.c";
string MarketPath =
    "/lib/instances/research/trading/market-analysis.c";
string RoutePath =
    "/lib/instances/research/trading/route-planning.c";

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Research = clone_object(
        "/lib/tests/support/services/researchWithMockServices.c");
    Research.Name("Merchant");
    Research.addSkillPoints(100);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Research);
}

/////////////////////////////////////////////////////////////////////////////
void CommercialTreeContainsAllRegisteredKnowledgeItems()
{
    object tree = getService("research")->researchTree(TreePath);
    string *paths = tree->getResearchPaths();

    ExpectEq("Commercial Operations", tree->Name());
    ExpectEq("trading", tree->Source());
    ExpectEq(20, sizeof(paths));
    ExpectEq(RootPath, tree->TreeRoot());
    ExpectTrue(member(paths, MarketPath) > -1);
    ExpectTrue(member(paths, RoutePath) > -1);
    ExpectEq(({ MarketPath }), tree->getParents(RoutePath));

    foreach(string path in paths)
    {
        ExpectTrue(getService("research")->validResearch(path));
    }
}

/////////////////////////////////////////////////////////////////////////////
void BarterSkillMakesCommercialTreeAvailableAndOpensItsRoot()
{
    Research.advanceSkill("barter", 1);
    ExpectFalse(member(Research.availableResearchTrees(), TreePath) > -1);

    Research.advanceSkill("barter", 1);
    ExpectTrue(member(Research.availableResearchTrees(), TreePath) > -1);
    ExpectTrue(member(getService("research")->getResearchSourcesForUser(
        Research), "trading") > -1);
    ExpectTrue(Research.addResearchTree(TreePath));
    ExpectTrue(Research.isResearched(RootPath));
}

/////////////////////////////////////////////////////////////////////////////
void SkillBonusesDoNotMeetTreeAvailabilityPrerequisites()
{
    Research.ToggleMockGuilds();

    ExpectTrue(Research.getSkill("barter") >= 2);
    ExpectEq(0, Research.getSkill("barter", 1));
    ExpectFalse(member(Research.availableResearchTrees(), TreePath) > -1);
}

/////////////////////////////////////////////////////////////////////////////
void CommercialKnowledgeUsesNormalPointAndParentResearchFlow()
{
    Research.advanceSkill("barter", 2);
    ExpectTrue(Research.addResearchTree(TreePath));
    Research.addResearchPoints(2);

    ExpectFalse(Research.canResearch(RoutePath));
    ExpectTrue(Research.initiateResearch(MarketPath));
    ExpectTrue(Research.canResearch(RoutePath));
    ExpectTrue(Research.initiateResearch(RoutePath));
    ExpectTrue(Research.isResearched(RoutePath));
    ExpectEq(0, Research.researchPoints());

    object marketResearch =
        getService("research")->researchObject(MarketPath);
    ExpectEq(0, marketResearch->query("bonus barter"));
    ExpectEq(0, marketResearch->query("bonus damage"));
}
