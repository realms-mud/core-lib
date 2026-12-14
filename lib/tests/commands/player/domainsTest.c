//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("domainentrytest");
    Player->addCommands();
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
void DomainsCommandOpensManagementForAnOwnedHolding()
{
    Player->addPlayerHolding("argalach castle");

    command("domains", Player);
    ExpectSubStringMatch("argalach castle",
        implode(Player->caughtMessages(), "\n"));

    command("1", Player);
    ExpectSubStringMatch("Domain Management.*Main Menu",
        implode(Player->caughtMessages(), "\n"));

    command("7", Player);
    ExpectSubStringMatch("Select a holding to manage",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void DomainsCommandExplainsWhenNoHoldingsAreOwned()
{
    command("domains", Player);

    ExpectSubStringMatch("You do not own any domain holdings",
        Player->caughtMessage());
    ExpectSubStringMatch("Exit Domain Management",
        Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void OwnedHoldingCanReachTroopManagement()
{
    ExpectTrue(Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c"));
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c"));
    ExpectTrue(Player->isResearched(
        "/lib/instances/research/domains/troops/troops/basicTroops.c"));
    ExpectTrue(Player->canApplyResearchBonus(
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        "persuasion"));
    Player->addPlayerHolding("argalach castle");
    ExpectTrue(Player->seedDomainUnitForTest("argalach castle",
        "argalach:keep:knight:1", "knight", ([
            "type": "domain section",
            "holding": "argalach castle",
            "section": "keep",
            "blueprint": "Tall Square Stone Keep"
        ]), 5));

    command("domains", Player);
    command("1", Player);
    command("6", Player);

    ExpectSubStringMatch("Muster knights for an expedition",
        implode(Player->caughtMessages(), "\n"));

    command("2", Player);
    ExpectEq("mustered",
        Player->getDomainUnitRoster("argalach castle")
            ["argalach:keep:knight:1"]["status"]);
}
