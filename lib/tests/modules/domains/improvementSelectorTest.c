//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
private string Location = "argalach castle";
private string SiteIdentity =
    "/areas/test-resource-sites/region.c|4x2|ash-coppice|ash-wood";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "resourceSiteWorkOrder", "findOption" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("improvementselectortest");
    Player->addPlayerHolding(Location);

    Selector = clone_object("/lib/modules/domains/improvementSelector.c");
    Selector->setLocation(Location);
    move_object(Selector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Player))
    {
        foreach (object item in all_inventory(Player))
        {
            if (program_name(item) ==
                "/lib/modules/domains/facilityStockSelector.c")
            {
                destruct(item);
            }
        }
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping resourceSiteWorkOrder()
{
    return ([
        "version": 1,
        "site identity": SiteIdentity,
        "site key": "ash-coppice",
        "resource id": "ash-wood",
        "resource name": "ash",
        "region identity": "/areas/test-resource-sites/region.c",
        "coordinates": "4x2",
        "product": "/lib/instances/items/materials/wood/ash.c",
        "worker role": "forester",
        "source total": 96,
        "source remaining": 96,
        "quantity per hour": 3,
        "stock": 0,
        "capacity": 24,
        "last processed": time(),
        "assigned workers": ([
            "forester": 0,
            "foreman": 0
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private string findOption(mapping menu, string type)
{
    string ret = 0;
    foreach (string key, mapping option in menu)
    {
        if (option["type"] == type)
        {
            ret = key;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void EmptyResourceMenuExplainsHowToEnrollAnAuthoredSite()
{
    object service = getService("domain");
    mapping menu = ([]);
    string statusOption = 0;

    menu = service->getHoldingsMenu(Player, Location);
    statusOption = findOption(menu, "status");

    ExpectTrue(stringp(statusOption));
    ExpectSubStringMatch("harvest tag",
        menu[statusOption]["description"]);
}

/////////////////////////////////////////////////////////////////////////////
void ResourceMenuOpensTheExistingSiteStockWorkflow()
{
    object service = getService("domain");
    mapping menu = ([]);
    string stockOption = 0;
    object stockSelector = 0;

    Player->seedDomainResourceSiteWorkOrderForTest(Location, SiteIdentity,
        resourceSiteWorkOrder());
    menu = service->getHoldingsMenu(Player, Location);
    stockOption = findOption(menu, "resource site stock");

    ExpectTrue(stringp(stockOption));
    ExpectEq(SiteIdentity, menu[stockOption]["site identity"]);

    Selector->initiateSelector(Player);
    command(stockOption, Player);

    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/facilityStockSelector.c")
        {
            stockSelector = item;
        }
    }

    ExpectTrue(objectp(stockSelector));
    ExpectSubStringMatch("Resource Site Stock",
        stockSelector->displayMessage());
}

/////////////////////////////////////////////////////////////////////////////
void ResourceMenuDoesNotExposeAnotherHoldingsWorkOrders()
{
    object service = getService("domain");
    mapping menu = ([]);

    Player->seedDomainResourceSiteWorkOrderForTest(Location, SiteIdentity,
        resourceSiteWorkOrder());
    menu = service->getHoldingsMenu(Player, "hillgarath trading post");

    ExpectFalse(findOption(menu, "resource site stock"));
}
