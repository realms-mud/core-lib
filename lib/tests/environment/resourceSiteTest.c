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
    string tree = "/lib/instances/research/domains/domainStewardship.c";
    string research =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    ExpectTrue(first->addResearchTree(tree));
    ExpectTrue(first->initiateResearch(research));
    ExpectTrue(second->addResearchTree(tree));
    ExpectTrue(second->initiateResearch(research));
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
void ResourceSiteCaptureRequiresBasicHoldingsResearch()
{
    object user = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    string tree = "/lib/instances/research/domains/domainStewardship.c";
    string research =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    user->resetClaimsForTesting();
    user->Name("site-research-owner");
    user->Race("human");
    user->addCommands();
    user->addPlayerHolding("argalach castle");
    move_object(user, Room);

    command("harvest tag gold ore for argalach castle", user);
    ExpectEq("You need Basic Holdings research to claim and manage a "
        "resource site.\n", user->caughtMessage());

    mapping site = Room->getCapturableHarvestSite("gold ore");
    ExpectFalse(getService("domain")->claimResourceSite(
        user->getDomainHoldingsForService(), user, "argalach castle", site),
        "The service rejects a claim without the required research");

    ExpectTrue(user->addResearchTree(tree),
        "The character can access domain stewardship research");
    ExpectTrue(user->initiateResearch(research),
        "Basic Holdings can be learned from its normal tree");
    ExpectTrue(user->canApplyResearchBonus(research),
        "Learned Basic Holdings satisfies the capture prerequisite");

    command("harvest tag gold ore for argalach castle", user);
    ExpectEq("You tag the gold ore site for argalach castle. Staff it from "
        "the holding's task menu; anyone can still harvest it by hand.\n",
        user->caughtMessage());
    ExpectTrue(mappingp(user->getDomainResourceSiteWorkOrder(
        "argalach castle", site["site identity"])));
    destruct(user);
}

/////////////////////////////////////////////////////////////////////////////
void CapturedSiteStillAllowsManualHarvestByANonOwner()
{
    string tree = "/lib/instances/research/domains/domainStewardship.c";
    string research =
        "/lib/instances/research/domains/holdings/basicHoldings.c";
    object region = clone_object("/areas/minlach/surrounding/region.c");
    object quarryRoom = region->getEnvironment("3x5");
    object owner = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    owner->resetClaimsForTesting();
    owner->Name("manual-site-owner");
    owner->Race("human");
    owner->addPlayerHolding("argalach castle");
    ExpectTrue(owner->addResearchTree(tree));
    ExpectTrue(owner->initiateResearch(research));
    mapping goldSite = Room->getCapturableHarvestSite("gold ore");
    mapping quarrySite =
        quarryRoom->getCapturableHarvestSite("granite");
    ExpectTrue(claimSite(owner, "argalach castle", goldSite));
    ExpectTrue(claimSite(owner, "argalach castle", quarrySite));
    ExpectTrue(mappingp(owner->getDomainResourceSiteWorkOrder(
        "argalach castle", goldSite["site identity"])));
    ExpectTrue(mappingp(owner->getDomainResourceSiteWorkOrder(
        "argalach castle", quarrySite["site identity"])));

    object user = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    user->Name("site-intruder");
    user->Race("human");
    user->addCommands();
    user->addSkillPoints(50);
    user->advanceSkill("hammer", 5);
    ExpectEq(0, sizeof(user->getPlayerHoldingLocations()));
    object pickaxe = clone_object(
        "/lib/instances/items/weapons/hammers/pick-axe.c");
    move_object(pickaxe, user);
    command("equip pick axe", user);
    ExpectTrue(user->isEquipped(pickaxe),
        "The visitor has equipped the pick axe");
    ExpectTrue(user->usingEquipmentMatching(([
        "blueprint": "pick axe"
    ])),
        "The visitor meets the quarry tool requirement");
    move_object(user, Room);
    command("harvest gold ore", user);
    ExpectEq("You harvest some gold ore.\n", user->caughtMessage(),
        "A non-owner can hand-harvest an owned gold vein");

    user->resetCatchList();
    move_object(user, quarryRoom);
    command("harvest granite", user);

    ExpectEq("You harvest some granite.\n", user->caughtMessage(),
        "A non-owner can manually harvest an owned quarry");
    destruct(user);
    destruct(owner);
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void ManualHarvestDebitsAnOnlineOwnersPersistedReserve()
{
    string siteIdentity = "/areas/test/region.c|1x1|granite|stone";
    mapping workOrder = ([
        "site identity": siteIdentity,
        "resource id": "granite",
        "source remaining": 2
    ]);
    mapping site = ([
        "site identity": siteIdentity,
        "resource id": "granite"
    ]);
    object owner = clone_object(
        "/lib/tests/support/services/mockManualResourceSiteOwner.c");
    owner->setup("manual-site-owner", siteIdentity, workOrder);

    ExpectTrue(getService("domain")->consumeManualHarvestReserveForPlayer(
        owner, site));
    ExpectEq(1, workOrder["source remaining"]);
    ExpectEq(1, owner->saveCallsForTest());
    destruct(owner);
}

/////////////////////////////////////////////////////////////////////////////
void ManualHarvestRestoresOnlineReserveWhenSavingFails()
{
    string siteIdentity = "/areas/test/region.c|1x1|granite|stone";
    mapping workOrder = ([
        "site identity": siteIdentity,
        "resource id": "granite",
        "source remaining": 2
    ]);
    mapping site = ([
        "site identity": siteIdentity,
        "resource id": "granite"
    ]);
    object owner = clone_object(
        "/lib/tests/support/services/mockManualResourceSiteOwner.c");
    owner->setup("manual-site-owner", siteIdentity, workOrder);
    owner->failSaveForTest(1);

    string failure = catch(
        getService("domain")->consumeManualHarvestReserveForPlayer(
            owner, site); nolog);

    ExpectTrue(stringp(failure));
    ExpectEq(2, workOrder["source remaining"]);
    ExpectEq(1, owner->saveCallsForTest());
    destruct(owner);
}

/////////////////////////////////////////////////////////////////////////////
void StoneQuarriesCoverEveryStoneMaterialAcrossAuthoredLands()
{
    mapping quarryLocations = ([
        "basalt": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|2x2",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-snowmelt-foothills/region.c|14x1"
        }),
        "bauxite": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|2x2",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-snowmelt-foothills/region.c|16x5"
        }),
        "coal": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|2x1"
        }),
        "chalk": ({
            "/areas/evenholt/limestone-caves/region.c|0x0"
        }),
        "dolomite": ({
            "/areas/eledhel/vargath-keep/limestone-caves/region.c|3x2",
            "/areas/evenholt/limestone-caves/region.c|2x1"
        }),
        "flint": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|1x1"
        }),
        "granite": ({
            "/areas/minlach/surrounding/region.c|3x5",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-granite-bends/region.c|11x3"
        }),
        "limestone": ({
            "/areas/eledhel/vargath-keep/limestone-caves/region.c|2x2",
            "/areas/evenholt/limestone-caves/region.c|1x1"
        }),
        "marble": ({
            "/areas/evenholt/limestone-caves/region.c|3x2"
        }),
        "quartzite": ({
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-granite-bends/region.c|13x5",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-snowmelt-foothills/region.c|14x0"
        }),
        "sandstone": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|4x2",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-granite-bends/region.c|5x4"
        }),
        "shale": ({
            "/areas/eledhel/vargath-keep/canyon/region.c|4x2",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-snowmelt-foothills/region.c|14x2"
        }),
        "slate": ({
            "/areas/minlach/surrounding/region.c|3x4",
            "/areas/northern-road/ethyl-corridor/"
                "arthellyn-granite-bends/region.c|9x4"
        }),
        "stone": ({
            "/areas/minlach/surrounding/region.c|3x5"
        })
    ]);
    mapping regions = ([]);
    mapping seenIdentities = ([]);
    mapping quarryDescriptions = ([]);

    ExpectEq(14, sizeof(m_indices(quarryLocations)));
    foreach (string material, string *locations in quarryLocations)
    {
        object quarry = clone_object(sprintf(
            "/lib/environment/features/quarries/%s.c", material));
        string description = quarry->long(0);
        ExpectFalse(member(quarryDescriptions, description), sprintf(
            "%s has distinct authored quarry details", material));
        quarryDescriptions[description] = material;
        destruct(quarry);

        string product = sprintf(
            "/lib/instances/items/materials/stone/%s.c", material);
        foreach (string location in locations)
        {
            string *parts = explode(location, "|");
            string regionPath = parts[0];
            string coordinates = parts[1];
            object region = regions[regionPath];
            if (!objectp(region))
            {
                region = clone_object(regionPath);
                regions[regionPath] = region;
            }

            object room = region->getEnvironment(coordinates);
            mapping site = room->getCapturableHarvestSite(material);
            ExpectTrue(mappingp(site), sprintf(
                "%s is claimable at %s", material, location));
            if (mappingp(site))
            {
                string identity = sprintf(
                    "%s|%s|stone-quarry-%s|%s",
                    regionPath, coordinates, material, material);
                ExpectEq(product, site["product"]);
                ExpectEq(material, site["resource id"]);
                ExpectEq("stonemason", site["worker role"]);
                ExpectEq(120, site["reserve"]);
                ExpectEq(4, site["quantity per hour"]);
                ExpectEq(24, site["capacity"]);
                ExpectEq(identity, site["site identity"]);
                ExpectFalse(member(seenIdentities, identity));
                seenIdentities[identity] = 1;
            }
        }
    }

    foreach (string regionPath, object region in regions)
    {
        destruct(region);
    }
}

/////////////////////////////////////////////////////////////////////////////
void QuarryCanBeClaimedAndStaffedThroughDomainControls()
{
    string location = "argalach castle";
    string researchTree =
    "/lib/instances/research/domains/domainStewardship.c";
    string holdingsResearch =
    "/lib/instances/research/domains/holdings/basicHoldings.c";
    string tasksResearch =
    "/lib/instances/research/domains/tasks/basicTasks.c";
    object region = clone_object("/areas/minlach/surrounding/region.c");
    object room = region->getEnvironment("3x5");
    object user = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    user->resetClaimsForTesting();
    user->Name(sprintf("quarry-owner-%d", random(1000000000)));
    user->Race("human");
    user->addCommands();
    user->addPlayerHolding(location);
    ExpectTrue(user->addResearchTree(researchTree));
    ExpectTrue(user->initiateResearch(holdingsResearch));
    ExpectTrue(user->initiateResearch(tasksResearch));
    move_object(user, room);

    command("harvest tag granite for argalach castle", user);
    ExpectEq("You tag the granite site for argalach castle. Staff it from "
        "the holding's task menu; anyone can still harvest it by hand.\n",
        user->caughtMessage());

    mapping site = room->getCapturableHarvestSite("granite");
    mapping workOrder = user->getDomainResourceSiteWorkOrder(location,
        site["site identity"]);
    object mason = user->addHenchman(location, ([
        "name": "Quarry Mason",
        "gender": "male",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = user->addHenchman(location, ([
        "name": "Quarry Foreman",
        "gender": "female",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));

    ExpectEq("/lib/instances/items/materials/stone/granite.c",
        workOrder["product"]);
    ExpectEq("stonemason", workOrder["worker role"]);
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        user, location, site["site identity"], mason->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        user, location, site["site identity"], foreman->rosterId()));

    destruct(user);
    destruct(region);
}
