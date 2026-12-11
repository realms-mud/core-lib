//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Region;
object Room;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Region = clone_object("/areas/eledhel/vargath-keep/canyon/region.c");
    Room = Region->getEnvironment("1x1");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Region))
    {
        destruct(Region);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int claimSite(object player, string location, mapping site)
{
    return getService("domain")->claimResourceSite(
        player->getDomainHoldingsForService(), player, location, site);
}

/////////////////////////////////////////////////////////////////////////////
void OnlyExplicitlyEnabledSitesHaveStableAuthoredIdentities()
{
    ExpectSubStringMatch(
        "/areas/eledhel/vargath-keep/canyon/region.c",
        Region->authoredRegionIdentity());
    ExpectEq("1x1", Room->getCoordinates());
    ExpectTrue(objectp(Room->getRegion()));
    object feature =
        Room->getEnvironmentalElement("claimable gold ore vein");
    ExpectTrue(objectp(feature));
    mapping featureConfiguration =
        feature->getCrewProductionConfiguration("gold ore");
    ExpectTrue(mappingp(featureConfiguration));
    ExpectEq("/lib/instances/items/materials/metal-ores/gold.c",
        featureConfiguration["product"]);

    mapping gold = Room->getCapturableHarvestSite("gold ore");
    mapping iron = Room->getCapturableHarvestSite("iron ore");

    ExpectTrue(mappingp(gold));
    ExpectEq("/lib/instances/items/materials/metal-ores/gold.c",
        gold["product"]);
    ExpectEq("gold-ore", gold["resource id"]);
    ExpectSubStringMatch(
        "/areas/eledhel/vargath-keep/canyon/region.c|1x1|gold-vein|gold-ore",
        gold["site identity"]);
    ExpectFalse(mappingp(iron),
        "Existing resource profiles remain unclaimable by default");

    object unplaced = clone_object(
        "/lib/tests/support/environment/claimableResourceRoom.c");
    ExpectFalse(mappingp(unplaced->getCapturableHarvestSite("gold ore")),
        "A capture-enabled feature without authored region coordinates "
        "must not produce a claim identity");
    destruct(unplaced);
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteClaimIsExclusiveIdempotentAndBoundToAnOwnedHolding()
{
    object service = getService("domain");
    object first = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    object second = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    first->resetClaimsForTesting();
    first->Name("site-owner-one");
    second->Name("site-owner-two");
    first->addPlayerHolding("argalach castle");
    second->addPlayerHolding("argalach castle");
    ExpectTrue(function_exists("claimResourceSite", service));
    ExpectFalse(function_exists("claimHarvestResourceSite", first));

    mapping site = Room->getCapturableHarvestSite("gold ore");
    string siteIdentity = site["site identity"] +
        "-test-" + to_string(random(1000000000));

    site["site identity"] = siteIdentity;
    ExpectFalse(claimSite(first, "hillgarath trading post", site),
        "Only an owned holding may staff a captured site");
    ExpectTrue(claimSite(first, "argalach castle", site));
    ExpectTrue(claimSite(first, "argalach castle", site),
        "Repeated claim requests by the same owner are idempotent");
    ExpectFalse(claimSite(second, "argalach castle", site),
        "A site already claimed by another owner cannot be acquired");

    mapping order = first->getDomainResourceSiteWorkOrder("argalach castle",
        siteIdentity);
    ExpectEq(site["product"], order["product"]);
    ExpectEq(site["reserve"], order["source remaining"]);

    mapping snapshot = first->snapshotDomainsForTest();
    object restarted = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    restarted->addPlayerHolding("argalach castle");
    restarted->restoreDomainsForTest(snapshot);
    ExpectEq(order, restarted->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity),
        "The site ledger survives a runtime snapshot restore");

    destruct(restarted);
    destruct(second);
    destruct(first);
}

/////////////////////////////////////////////////////////////////////////////
void CapturedSiteBlocksManualHarvestWithoutChangingUnclaimedHarvesting()
{
    object user = clone_object(
        "/lib/tests/support/services/mockHarvestUser.c");
    object capturedResource = Room->harvestResource("gold ore",
        user);
    ExpectFalse(objectp(capturedResource),
        "A globally claimed site cannot also yield manual harvest");
    ExpectSubStringMatch("tagged for crew production",
        Room->harvestStatistics(user, "gold ore"));
    destruct(user);
}
