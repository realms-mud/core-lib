//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#define RESOURCE_SITE_DAY_SECONDS (24 * 60 * 60)
#define RESOURCE_SITE_WEEK_SECONDS (7 * RESOURCE_SITE_DAY_SECONDS)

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
void OreVeinsHaveStableAuthoredCaptureIdentities()
{
    ExpectSubStringMatch(
        "/areas/eledhel/vargath-keep/canyon/region.c",
        Region->authoredRegionIdentity());
    ExpectEq("1x1", Room->getCoordinates());
    ExpectTrue(objectp(Room->getRegion()));
    object feature = Room->getEnvironmentalElement("gold ore vein");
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
    ExpectTrue(mappingp(iron));
    ExpectEq("iron-ore", iron["resource id"]);
    ExpectSubStringMatch(
        "/areas/eledhel/vargath-keep/canyon/region.c|1x1|iron-vein|iron-ore",
        iron["site identity"]);

    object unplaced = clone_object(
        "/lib/tests/support/environment/claimableResourceRoom.c");
    ExpectFalse(mappingp(unplaced->getCapturableHarvestSite("gold ore")),
        "A capture-enabled feature without authored region coordinates "
        "must not produce a claim identity");
    destruct(unplaced);
}

/////////////////////////////////////////////////////////////////////////////
void EveryOreVeinHasAWorkerProductionProfile()
{
    string *resources = ({
        "admantite ore", "aluminum ore", "antimony ore", "bismuth ore",
        "cobalt ore", "copper ore", "gold ore", "graphite ore",
        "iridium ore", "iron ore", "kirdarium ore", "lead ore",
        "lunarite ore", "magnesium ore", "nickel ore", "obsynite ore",
        "nurilium ore", "osmium ore", "palladium ore", "platinum ore",
        "silver ore", "tantalum ore", "tin ore", "titanium ore",
        "tungsten ore", "zinc ore"
    });
    string *features = ({
        "/lib/environment/features/ore-veins/admantite.c",
        "/lib/environment/features/ore-veins/aluminum.c",
        "/lib/environment/features/ore-veins/antimony.c",
        "/lib/environment/features/ore-veins/bismuth.c",
        "/lib/environment/features/ore-veins/cobalt.c",
        "/lib/environment/features/ore-veins/copper.c",
        "/lib/environment/features/ore-veins/gold.c",
        "/lib/environment/features/ore-veins/graphite.c",
        "/lib/environment/features/ore-veins/iridium.c",
        "/lib/environment/features/ore-veins/iron.c",
        "/lib/environment/features/ore-veins/kirdarium.c",
        "/lib/environment/features/ore-veins/lead.c",
        "/lib/environment/features/ore-veins/lunarite.c",
        "/lib/environment/features/ore-veins/magnesium.c",
        "/lib/environment/features/ore-veins/nickel.c",
        "/lib/environment/features/ore-veins/nightiron.c",
        "/lib/environment/features/ore-veins/nurilium.c",
        "/lib/environment/features/ore-veins/osmium.c",
        "/lib/environment/features/ore-veins/palladium.c",
        "/lib/environment/features/ore-veins/platinum.c",
        "/lib/environment/features/ore-veins/silver.c",
        "/lib/environment/features/ore-veins/tantalum.c",
        "/lib/environment/features/ore-veins/tin.c",
        "/lib/environment/features/ore-veins/titanium.c",
        "/lib/environment/features/ore-veins/tungsten.c",
        "/lib/environment/features/ore-veins/zinc.c"
    });
    mapping expected = ([
        "admantite ore": ([ "reserve": 12, "output": 1,
            "capacity": 3, "cycle": 4 * RESOURCE_SITE_DAY_SECONDS ]),
        "aluminum ore": ([ "reserve": 12, "output": 1,
            "capacity": 2, "cycle": 2 * RESOURCE_SITE_DAY_SECONDS ]),
        "antimony ore": ([ "reserve": 12, "output": 1,
            "capacity": 3, "cycle": 3 * RESOURCE_SITE_DAY_SECONDS ]),
        "bismuth ore": ([ "reserve": 80, "output": 1,
            "capacity": 8, "cycle": 12 * 60 * 60 ]),
        "cobalt ore": ([ "reserve": 24, "output": 1,
            "capacity": 4, "cycle": 2 * RESOURCE_SITE_DAY_SECONDS ]),
        "copper ore": ([ "reserve": 900, "output": 10,
            "capacity": 40, "cycle": 60 * 60 ]),
        "gold ore": ([ "reserve": 24, "output": 1,
            "capacity": 4, "cycle": 3 * RESOURCE_SITE_DAY_SECONDS ]),
        "graphite ore": ([ "reserve": 24, "output": 1,
            "capacity": 4, "cycle": RESOURCE_SITE_DAY_SECONDS ]),
        "iridium ore": ([ "reserve": 8, "output": 1,
            "capacity": 2, "cycle": 5 * RESOURCE_SITE_DAY_SECONDS ]),
        "iron ore": ([ "reserve": 1200, "output": 12,
            "capacity": 48, "cycle": 60 * 60 ]),
        "kirdarium ore": ([ "reserve": 4, "output": 1,
            "capacity": 2, "cycle": RESOURCE_SITE_WEEK_SECONDS ]),
        "lead ore": ([ "reserve": 12, "output": 1,
            "capacity": 3, "cycle": 2 * RESOURCE_SITE_DAY_SECONDS ]),
        "lunarite ore": ([ "reserve": 8, "output": 1,
            "capacity": 2, "cycle": 5 * RESOURCE_SITE_DAY_SECONDS ]),
        "magnesium ore": ([ "reserve": 240, "output": 2,
            "capacity": 12, "cycle": 60 * 60 ]),
        "nickel ore": ([ "reserve": 24, "output": 1,
            "capacity": 4, "cycle": RESOURCE_SITE_DAY_SECONDS ]),
        "obsynite ore": ([ "reserve": 6, "output": 1,
            "capacity": 2, "cycle": 6 * RESOURCE_SITE_DAY_SECONDS ]),
        "nurilium ore": ([ "reserve": 4, "output": 1,
            "capacity": 2, "cycle": 6 * RESOURCE_SITE_DAY_SECONDS ]),
        "osmium ore": ([ "reserve": 6, "output": 1,
            "capacity": 2, "cycle": 6 * RESOURCE_SITE_DAY_SECONDS ]),
        "palladium ore": ([ "reserve": 60, "output": 1,
            "capacity": 8, "cycle": 6 * 60 * 60 ]),
        "platinum ore": ([ "reserve": 12, "output": 1,
            "capacity": 3, "cycle": 3 * RESOURCE_SITE_DAY_SECONDS ]),
        "silver ore": ([ "reserve": 120, "output": 1,
            "capacity": 12, "cycle": 4 * 60 * 60 ]),
        "tantalum ore": ([ "reserve": 10, "output": 1,
            "capacity": 3, "cycle": 4 * RESOURCE_SITE_DAY_SECONDS ]),
        "tin ore": ([ "reserve": 600, "output": 4,
            "capacity": 24, "cycle": 60 * 60 ]),
        "titanium ore": ([ "reserve": 12, "output": 1,
            "capacity": 3, "cycle": 4 * RESOURCE_SITE_DAY_SECONDS ]),
        "tungsten ore": ([ "reserve": 8, "output": 1,
            "capacity": 2, "cycle": 5 * RESOURCE_SITE_DAY_SECONDS ]),
        "zinc ore": ([ "reserve": 600, "output": 4,
            "capacity": 24, "cycle": 60 * 60 ])
    ]);

    ExpectEq(sizeof(resources), sizeof(features));
    for (int index = 0; index < sizeof(features); index++)
    {
        object feature = clone_object(features[index]);
        mapping profile =
            feature->getCrewProductionConfiguration(resources[index]);
        mapping expectedProfile = expected[resources[index]];

        ExpectTrue(mappingp(profile) && sizeof(profile),
            sprintf("%s is enabled for crew production", resources[index]));
        ExpectEq("miner", profile["worker role"]);
        ExpectEq(expectedProfile["reserve"], profile["reserve"]);
        ExpectEq(expectedProfile["output"], profile["output per cycle"]);
        ExpectEq(expectedProfile["capacity"], profile["capacity"]);
        ExpectEq(expectedProfile["cycle"], profile["cycle seconds"]);
        destruct(feature);
    }
}

/////////////////////////////////////////////////////////////////////////////
void EveryHarvestableFeatureResourceHasProductionProfile()
{
    mapping categoryFeatures = ([
        "crystal-deposits": ({
            "agate.c", "amber.c", "amethyst.c", "aquamarine.c",
            "asurluin.c", "bloodstone.c", "citrine.c", "crystal.c",
            "diamond.c", "durluin.c", "emerald.c", "florite.c",
            "garnet.c", "gwyrluin.c", "jade.c", "kirluin.c",
            "magical-crystal.c", "magical-ice.c", "marnluin.c",
            "melynuin.c", "onyx.c", "opal.c", "quartz.c",
            "rhudluin.c", "ruby.c", "sapphire.c", "topaz.c",
            "trynluin.c", "turquoise.c"
        }),
        "ore-veins": ({
            "admantite.c", "aluminum.c", "antimony.c", "bismuth.c",
            "cobalt.c", "copper.c", "gold.c", "graphite.c", "iridium.c",
            "iron.c", "kirdarium.c", "lead.c", "lunarite.c",
            "magnesium.c", "nickel.c", "nightiron.c", "nurilium.c",
            "osmium.c", "palladium.c", "platinum.c", "silver.c",
            "tantalum.c", "tin.c", "titanium.c", "tungsten.c", "zinc.c"
        }),
        "plants": ({
            "barley-field.c", "blackberry-bramble.c",
            "common-grain-strips.c", "common-kitchen-garden.c",
            "common-pulse-rows.c", "common-root-beds.c", "oat-field.c",
            "raspberry-canes.c", "rye-field.c"
        }),
        "quarries": ({
            "basalt.c", "bauxite.c", "chalk.c", "coal.c", "dolomite.c",
            "flint.c", "granite.c", "limestone.c", "marble.c",
            "quartzite.c", "sandstone.c", "shale.c", "slate.c", "stone.c"
        }),
        "trees": ({
            "McIntosh-apple-stand.c", "alder-stand.c", "almond-stand.c",
            "ambrosia-apple-stand.c", "apple-stand.c", "apricot-stand.c",
            "ash-stand.c", "aspen-stand.c", "balsam-fir-stand.c",
            "basswood-stand.c", "beech-stand.c", "bing-cherry-stand.c",
            "birch-stand.c", "black-cherry-stand.c",
            "black-locust-stand.c", "black-walnut-stand.c",
            "bloodwood-stand.c", "bubinga-stand.c", "buckeye-stand.c",
            "buckthorn-stand.c", "cedar-stand.c", "cherry-stand.c",
            "chestnut-stand.c", "chokecherry-stand.c",
            "cortland-apple-stand.c", "cottonwood-stand.c",
            "crabapple-stand.c", "cypress-stand.c", "dogwood-stand.c",
            "douglas-fir-stand.c", "ebony-stand.c", "elder-stand.c",
            "elm-stand.c", "fig-stand.c", "fir-stand.c",
            "golden-apple-stand.c", "grape-stand.c",
            "green-apple-stand.c", "hazel-stand.c", "hemlock-stand.c",
            "hickory-stand.c", "holly-stand.c",
            "honeycrisp-apple-stand.c", "hornbeam-stand.c",
            "ironwood-stand.c", "juniper-shrubs.c", "kingwood-stand.c",
            "koa-stand.c", "lacewood-stand.c", "larch-stand.c",
            "lilac-stand.c", "linden-stand.c", "magnolia-stand.c",
            "mahogany-stand.c", "malorn-stand.c", "maple-stand.c",
            "marblewood-stand.c", "mesquite-stand.c",
            "montmorency-cherry-stand.c", "mulberry-stand.c",
            "nectarine-stand.c", "oak-stand.c", "olive-stand.c",
            "papaw-stand.c", "paper-birch-stand.c", "peach-stand.c",
            "pear-stand.c", "pecan-stand.c", "persimmon-stand.c",
            "pine-stand.c", "plum-stand.c", "poplar-stand.c",
            "purple-heart-stand.c", "red-apple-stand.c",
            "red-oak-stand.c", "redbud-stand.c", "redwood-stand.c",
            "rosewood-stand.c", "rowan-stand.c", "sassafras-stand.c",
            "scots-pine-stand.c", "serviceberry-stand.c",
            "spruce-stand.c", "sugar-maple-stand.c", "swamp-ash-stand.c",
            "sycamore-stand.c", "tamarack-stand.c", "teak-stand.c",
            "tulip-tree-stand.c", "walnut-stand.c", "white-pine-stand.c",
            "willow-stand.c", "winesap-apple-stand.c", "yew-stand.c"
        }),
        "vegetation": ({
            "ash-coppice.c", "charcoal-clamp.c",
            "claimable-ash-coppice.c", "marked-timber.c", "peat-bog.c"
        })
    ]);
    int resourcesChecked = 0;

    foreach (string category, string *features in categoryFeatures)
    {
        mapping profileSignatures = ([]);
        int categoryResourcesChecked = 0;
        foreach (string featureFile in features)
        {
            string featurePath = "/lib/environment/features/" + category +
                "/" + featureFile;
            object feature = clone_object(featurePath);
            ExpectTrue(objectp(feature), sprintf("%s loads", featurePath));
            if (objectp(feature) &&
                function_exists("harvestableResources", feature))
            {
                string *resources = feature->harvestableResources(1);
                foreach (string resource in resources)
                {
                    categoryResourcesChecked++;
                    if (function_exists("getCrewProductionConfiguration",
                        feature))
                    {
                        mapping profile =
                            feature->getCrewProductionConfiguration(resource);
                        ExpectTrue(mappingp(profile) && sizeof(profile),
                            sprintf("%s in %s has a crew schedule", resource,
                                featurePath));
                        if (mappingp(profile) && sizeof(profile))
                        {
                            string signature = sprintf("%d:%d:%d:%d",
                                profile["reserve"],
                                profile["output per cycle"],
                                profile["capacity"],
                                profile["cycle seconds"]);
                            ExpectTrue(intp(profile["reserve"]) &&
                                profile["reserve"] > 0);
                            ExpectTrue(intp(profile["output per cycle"]) &&
                                profile["output per cycle"] > 0);
                            ExpectTrue(intp(profile["capacity"]) &&
                                profile["capacity"] > 0);
                            ExpectTrue(intp(profile["cycle seconds"]) &&
                                profile["cycle seconds"] > 0);
                            profileSignatures[signature] = 1;
                        }
                    }
                    else
                    {
                        ExpectTrue(0, sprintf("%s supports crew production",
                            featurePath));
                    }
                    resourcesChecked++;
                }
            }
            if (objectp(feature))
            {
                destruct(feature);
            }
        }
        ExpectTrue(categoryResourcesChecked > 0,
            sprintf("%s contains harvestable resources", category));
        if (category != "vegetation")
        {
            ExpectTrue(sizeof(profileSignatures) > 1,
                sprintf("%s schedules are not all identical", category));
        }
    }

    ExpectTrue(resourcesChecked > 0);
}

/////////////////////////////////////////////////////////////////////////////
void SeasonalResourcesKeepTheirExistingHarvestWindows()
{
    object region = clone_object(
        "/areas/eledhel/estates/eolach/approach/region.c");
    object room = region->getEnvironment("4x1");
    mapping site = room->getCapturableHarvestSite("ash");

    ExpectTrue(mappingp(site),
        "A winter-limited resource can be captured with a matching schedule");
    ExpectEq(({ "winter" }), site["seasons"]);
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void SugarMapleProductionKeepsSeasonalProductsSeparate()
{
    object feature = clone_object(
        "/lib/environment/features/trees/sugar-maple-stand.c");
    mapping wood = feature->getCrewProductionConfiguration("sugar maple");
    mapping sap = feature->getCrewProductionConfiguration("maple sap");
    mapping samara = feature->getCrewProductionConfiguration("maple samara");

    ExpectTrue(mappingp(wood) && sizeof(wood));
    ExpectTrue(mappingp(sap) && sizeof(sap));
    ExpectTrue(mappingp(samara) && sizeof(samara));
    ExpectFalse(member(wood, "seasons"));
    ExpectFalse(member(sap, "seasons"));
    ExpectEq(({ "summer" }), samara["seasons"]);
    destruct(feature);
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
void ManualHarvestAndCrewProductionShareOnlineSiteReserve()
{
    string siteIdentity = "/areas/test/region.c|1x1|granite|stone";
    mapping workOrder = ([
        "site identity": siteIdentity,
        "resource id": "granite",
        "source remaining": 2,
        "quantity per hour": 1,
        "last processed": time() - 3600,
        "stock": 0,
        "capacity": 10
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

    ExpectEq(1, getService("dueWork")->processDomainResourceSiteWorkOrder(
        workOrder, time(), 1));
    ExpectEq(0, workOrder["source remaining"]);
    ExpectEq(1, workOrder["stock"]);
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

    mixed failure = catch(
        getService("domain")->consumeManualHarvestReserveForPlayer(
            owner, site); nolog);

    ExpectTrue(failure, "A failed save rejects the reserve debit");
    ExpectEq(2, workOrder["source remaining"]);
    ExpectEq(1, owner->saveCallsForTest());
    destruct(owner);
}

/////////////////////////////////////////////////////////////////////////////
void RejectedClaimedHarvestDoesNotConsumeLocalResource()
{
    object region = clone_object("/areas/minlach/surrounding/region.c");
    object quarryRoom = region->getEnvironment("3x5");
    mapping site = quarryRoom->getCapturableHarvestSite("granite");
    string siteIdentity = site["site identity"];
    mapping workOrder = ([
        "site identity": siteIdentity,
        "resource id": "granite",
        "source remaining": 9
    ]);
    object owner = clone_object(
        "/lib/tests/support/services/mockManualResourceSiteOwner.c");
    owner->setup("manual-site-owner", siteIdentity, workOrder);
    owner->failSaveForTest(1);

    object resource = clone_object("/lib/environment/harvestableResource.c");
    object harvestedItem;
    object *harvestedItems;
    resource->setup("granite", 8,
        "/lib/instances/items/materials/stone/granite.c",
        "a split granite face", ({ "stone" }));
    resource->resetQuantity(quarryRoom);

    mixed failure = catch(resource->harvestResource("granite", owner,
        quarryRoom); nolog);
    ExpectTrue(failure, "The failed reserve save rejects harvesting");
    ExpectEq(9, workOrder["source remaining"]);
    ExpectEq(0, sizeof(all_inventory(owner)));

    owner->failSaveForTest(0);
    int harvested = 0;
    for (int i = 0; i < 8; i++)
    {
        harvestedItem = resource->harvestResource("granite", owner,
            quarryRoom);
        if (objectp(harvestedItem))
        {
            harvested++;
            move_object(harvestedItem, owner);
        }
    }
    ExpectEq(8, harvested,
        "A failed save leaves all local resource units available");
    harvestedItems = all_inventory(owner);
    ExpectEq(1, sizeof(harvestedItems));
    if (sizeof(harvestedItems) == 1)
    {
        ExpectEq(8, harvestedItems[0]->query("quantity"));
    }

    resource->resetQuantity(quarryRoom);
    mapping exhaustedOrder = ([
        "site identity": siteIdentity,
        "resource id": "granite",
        "source remaining": 0
    ]);
    object exhaustedOwner = clone_object(
        "/lib/tests/support/services/mockManualResourceSiteOwner.c");
    exhaustedOwner->setup("exhausted-site-owner", siteIdentity,
        exhaustedOrder);
    ExpectFalse(objectp(resource->harvestResource("granite", exhaustedOwner,
        quarryRoom)), "An exhausted reserve cannot produce an item");
    ExpectEq(0, sizeof(all_inventory(exhaustedOwner)));

    exhaustedOrder["source remaining"] = 1;
    harvestedItem = resource->harvestResource("granite", exhaustedOwner,
        quarryRoom);
    ExpectTrue(objectp(harvestedItem),
        "A rejected exhausted-site harvest leaves local stock available");
    if (objectp(harvestedItem))
    {
        move_object(harvestedItem, exhaustedOwner);
    }

    destruct(exhaustedOwner);
    destruct(resource);
    destruct(owner);
    destruct(region);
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
        mapping profile =
            quarry->getCrewProductionConfiguration(material);
        ExpectFalse(member(quarryDescriptions, description), sprintf(
            "%s has distinct authored quarry details", material));
        ExpectTrue(mappingp(profile) && sizeof(profile),
            sprintf("%s has a crew production profile", material));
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
                ExpectEq(profile["reserve"], site["reserve"]);
                ExpectEq(profile["output per cycle"],
                    site["output per cycle"]);
                ExpectEq(profile["cycle seconds"], site["cycle seconds"]);
                ExpectEq(profile["capacity"], site["capacity"]);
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

    workOrder = user->getDomainResourceSiteWorkOrder(location,
        site["site identity"]);
    workOrder["seasons"] = ({ "winter" });
    workOrder["last processed world minute"] =
        getService("environment")->worldMinute() - 120;
    workOrder["seasonal cycle progress"] = 1800;
    user->seedDomainResourceSiteWorkOrderForTest(location,
        site["site identity"], workOrder);
    int currentWorldMinute = getService("environment")->worldMinute();
    ExpectTrue(getService("domain")->removeHenchmanForPlayer(user, location,
        mason->rosterId()));
    mapping removedWorkerOrder = user->getDomainResourceSiteWorkOrder(
        location, site["site identity"]);
    ExpectFalse(stringp(removedWorkerOrder["assigned workers"]
        ["stonemason"]));
    ExpectEq(currentWorldMinute,
        removedWorkerOrder["last processed world minute"]);
    ExpectEq(0, removedWorkerOrder["seasonal cycle progress"]);

    destruct(user);
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void ResourceSiteToolProvisioningMatchesTheSiteAndReturnsOnRelease()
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
    object owner = clone_object(
        "/lib/tests/support/services/mockResourceSitePlayer.c");
    owner->resetClaimsForTesting();
    owner->Name(sprintf("tool-site-owner-%d", random(1000000000)));
    owner->Race("human");
    owner->addPlayerHolding(location);
    ExpectTrue(owner->addResearchTree(researchTree),
        "The owner can add the resource-site research tree");
    ExpectTrue(owner->initiateResearch(holdingsResearch),
        "The owner can initiate holdings research");
    ExpectTrue(owner->initiateResearch(tasksResearch),
        "The owner can initiate task research");

    mapping site = room->getCapturableHarvestSite("granite");
    ExpectTrue(claimSite(owner, location, site),
        "The owner can claim the granite site");
    object mason = owner->addHenchman(location, ([
        "name": "Tool Test Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = owner->addHenchman(location, ([
        "name": "Tool Test Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object service = getService("domain");
    object dueWork = getService("dueWork");
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "The mason can be assigned to the resource site");
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(owner,
        location, site["site identity"], foreman->rosterId()),
        "The foreman can be assigned to the resource site");

    mapping orders = owner->getDomainHoldingsForService()[location]
        ["resource site work orders"];
    orders[site["site identity"]]["required equipment"] = ({
        ([ "blueprint": "pick axe" ]),
        ([ "blueprint": "helmet" ])
    });
    mapping order = owner->getDomainResourceSiteWorkOrder(location,
        site["site identity"]);
    mixed requiredEquipment = order["required equipment"];
    ExpectTrue(pointerp(requiredEquipment) &&
        sizeof(requiredEquipment) > 0 &&
        mappingp(requiredEquipment[0]),
        "The work order has an equipment blueprint requirement");
    ExpectEq(2, sizeof(requiredEquipment),
        "The work order retains every distinct equipment requirement");
    ExpectEq("pick axe", requiredEquipment[0]["blueprint"]);
    ExpectEq("helmet", requiredEquipment[1]["blueprint"]);
    ExpectFalse(dueWork->domainResourceSiteWorkOrderIsStaffed(location,
        site["site identity"], order, owner->getDomainHenchmenForService(),
        owner), "An assigned worker without the required tool cannot work");
    mapping taskMenu = service->getTaskMenu(owner, location);
    string statusDescriptions = "";
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "status" &&
            stringp(option["description"]))
        {
            statusDescriptions += option["description"];
        }
    }
    ExpectSubStringMatch("equip the assigned worker",
        statusDescriptions);
    int startingReserve = order["source remaining"];
    int startingStock = order["stock"];
    ExpectEq(0, dueWork->processDomainResourceSiteWorkOrder(order,
        time() + 3600, 0));
    ExpectEq(startingReserve, order["source remaining"]);
    ExpectEq(startingStock, order["stock"]);

    object wrongTool =
        clone_object("/lib/instances/items/weapons/axes/axe.c");
    move_object(wrongTool, owner);
    ExpectFalse(service->provisionHenchmanForResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "A merely similar tool does not satisfy the exact blueprint");
    ExpectTrue(member(all_inventory(owner), wrongTool) >= 0,
        "The mismatched axe remains with the owner before transfer");
    move_object(wrongTool, mason);
    ExpectTrue(mason->equip(wrongTool),
        "The worker can equip the deliberately mismatched axe");
    ExpectFalse(dueWork->domainResourceSiteWorkOrderIsStaffed(location,
        site["site identity"],
        owner->getDomainResourceSiteWorkOrder(location,
            site["site identity"]),
        owner->getDomainHenchmenForService(), owner),
        "An equipped but wrong tool still blocks the site worker");
    ExpectEq(0, dueWork->processDomainResourceSiteWorkOrder(order,
        time() + 7200, 0));
    ExpectEq(startingReserve, order["source remaining"]);
    ExpectEq(startingStock, order["stock"]);

    object pickaxe = clone_object(
        "/lib/instances/items/weapons/hammers/pick-axe.c");
    object helmet = clone_object(
        "/lib/instances/items/armor/accessories/helmet.c");
    move_object(pickaxe, owner);
    move_object(helmet, owner);
    ExpectEq("pick axe", pickaxe->query("blueprint"));
    ExpectTrue(mason->canEquip(pickaxe),
        "The assigned worker can equip the required pick axe");
    ExpectTrue(mason->canEquip(helmet),
        "The assigned worker can equip the additional required helmet");
    owner->failDomainProjectPersistenceForTest(1);
    ExpectFalse(service->provisionHenchmanForResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "A failed worker-inventory save rejects provisioning");
    ExpectTrue(member(all_inventory(owner), pickaxe) >= 0,
        "A failed provision restores the tool to the owner");
    ExpectTrue(member(all_inventory(owner), helmet) >= 0,
        "A failed provision restores every selected tool");
    ExpectFalse(mason->isEquipped(pickaxe),
        "A failed provision leaves the tool unequipped");
    ExpectFalse(mason->isEquipped(helmet),
        "A failed provision leaves the entire tool set unequipped");
    owner->resetPlayerSaveOutcomeForTest();

    ExpectTrue(service->provisionHenchmanForResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "The owner can provision the complete matching tool set");
    ExpectTrue(mason->isEquipped(pickaxe),
        "The provisioned pick axe is equipped on the worker");
    ExpectTrue(mason->isEquipped(helmet),
        "The additional required equipment is equipped on the worker");
    ExpectTrue(dueWork->domainResourceSiteWorkOrderIsStaffed(location,
        site["site identity"],
        owner->getDomainResourceSiteWorkOrder(location,
            site["site identity"]),
        owner->getDomainHenchmenForService(), owner),
        "The equipped tool allows the assigned worker to work");

    mapping persisted = owner->snapshotDomainDataForService();
    mapping workerRecord = persisted["henchmen"][location]
        [mason->rosterId()];
    mapping inventory = workerRecord["inventory data"]["inventory"];
    int savedEquippedPickaxe = 0;
    int savedEquippedHelmet = 0;
    foreach (string itemName, mapping itemData in inventory)
    {
        savedEquippedPickaxe ||= itemData["isEquipped"] &&
            stringp(itemData["data"]) &&
            strstr(itemData["data"], "pick axe") >= 0;
        savedEquippedHelmet ||= itemData["isEquipped"] &&
            stringp(itemData["data"]) &&
            strstr(itemData["data"], "helmet") >= 0;
    }
    ExpectTrue(savedEquippedPickaxe,
        "The equipped pick axe is included in persisted henchman inventory");
    ExpectTrue(savedEquippedHelmet,
        "Every equipped tool is included in persisted henchman inventory");

    ExpectTrue(service->releaseHenchmanFromResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "The mason can be released from the resource site");
    ExpectFalse(mason->isEquipped(pickaxe));
    ExpectFalse(mason->isEquipped(helmet));
    ExpectTrue(member(all_inventory(owner), pickaxe) >= 0,
        "Releasing the assigned worker returns the provisioned pick axe");
    ExpectTrue(member(all_inventory(owner), helmet) >= 0,
        "Releasing the assigned worker returns every provisioned tool");
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "The released mason can be reassigned to the site");
    ExpectTrue(service->provisionHenchmanForResourceSiteForPlayer(owner,
        location, site["site identity"], mason->rosterId()),
        "A reassigned worker can be provisioned again");
    ExpectTrue(service->removeHenchmanForPlayer(owner, location,
        mason->rosterId()),
        "The mason can be removed after releasing the site assignment");
    ExpectTrue(member(all_inventory(owner), pickaxe) >= 0,
        "Removing the worker returns the provisioned pick axe");
    ExpectTrue(member(all_inventory(owner), helmet) >= 0,
        "Removing the worker returns every provisioned tool");
    destruct(owner);
    destruct(region);
}
