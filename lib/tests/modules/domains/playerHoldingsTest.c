//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Region;
object Player;
object SecondPlayer;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "startNpcCampaign", "commitNpcCampaignOrder",
        "resolveNpcCampaignRound", "removeRightmostSegment",
        "domainStationProjectionCount" });
}

/////////////////////////////////////////////////////////////////////////////
private int startNpcCampaign(object player, string location,
    string campaignId)
{
    int ret = getService("domain")->startNpcDomainCampaign(
        player->getDomainUnitRosterForService(location), campaignId);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int commitNpcCampaignOrder(object player, string location,
    string campaignId, string unitId, string order)
{
    int ret = getService("domain")->commitNpcDomainCampaignOrder(
        player->getDomainUnitRosterForService(location), campaignId, unitId,
        order);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping resolveNpcCampaignRound(object player, string location,
    string campaignId, string roundId)
{
    mapping ret = getService("domain")->resolveNpcDomainCampaignRound(
        player->getDomainUnitRosterForService(location), campaignId,
        roundId);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string removeRightmostSegment(string map)
{
    string ret = "";
    string *lines = explode(map, "\n");

    for (int i = 0; i < sizeof(lines); i++)
    {
        string line = lines[i];
        if (sizeof(line) >= 3)
        {
            line = line[0..sizeof(line) - 4];
        }
        ret += line;
        if (i < (sizeof(lines) - 1))
        {
            ret += "\n";
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int domainStationProjectionCount(object room)
{
    int ret = 0;
    if (objectp(room))
    {
        foreach (object item in all_inventory(room))
        {
            if (objectp(item) && function_exists("query", item) &&
                item->query("domain station projection"))
            {
                ret++;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");

    Region = clone_object("/lib/tests/support/environment/regionHelper.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(SecondPlayer))
    {
        destruct(SecondPlayer);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(Region))
    {
        destruct(Region);
    }
}

/////////////////////////////////////////////////////////////////////////////
void PlayerDomainViewsDoNotLeakUpgradesAcrossOwners()
{
    mapping ownerView = ([]);
    mapping otherView = ([]);

    Player.addPlayerHolding("argalach castle");
    Player.seedDomainUpgradeForTest("argalach castle", "keep",
        "stone keep");
    ownerView = getService("domain")->getPlayerDomain(
        Player, "argalach castle", "keep");
    ExpectTrue(member(ownerView["components"]["keep"], "constructed"));

    SecondPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    SecondPlayer->Name("alice");
    SecondPlayer->colorConfiguration("none");
    SecondPlayer->charsetConfiguration("ascii");
    otherView = getService("domain")->getPlayerDomain(
        SecondPlayer, "argalach castle", "keep");
    ExpectFalse(member(otherView["components"]["keep"], "constructed"),
        "Another owner's view must not inherit a prior upgrade");
}

void DisplaysPlayerHoldingInRegionMap()
{
    getService("environment");

    ToggleCallOutBypass();
    Player.addPlayerHolding("durthan castle");
    Player.seedDomainUpgradeForTest("durthan castle", "keep", "stone keep");
    Player.seedDomainUpgradeForTest("durthan castle", "northwest tower", "mage northwest tower");
    Player.seedDomainUpgradeForTest("durthan castle", "northeast tower", "mage northeast tower");
    Player.seedDomainUpgradeForTest("durthan castle", "southwest tower", "mage southwest tower");
    Player.seedDomainUpgradeForTest("durthan castle", "southeast tower", "mage southeast tower");
    Player.seedDomainUpgradeForTest("durthan castle", "northwest castle tower", "mage northwest castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "northeast castle tower", "mage northeast castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "southwest castle tower", "ballista southwest castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "north castle tower", "gate north castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "south castle tower", "gate south castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "west castle tower", "archer's west castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "east castle tower", "gate east castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "southeast castle tower", "mage southeast castle tower");
    Player.seedDomainUpgradeForTest("durthan castle", "north tower", "ballista north tower");
    Player.seedDomainUpgradeForTest("durthan castle", "south tower", "ballista south tower");
    Player.seedDomainUpgradeForTest("durthan castle", "west tower", "gate west tower");
    Player.seedDomainUpgradeForTest("durthan castle", "east tower", "ballista east tower");
    Player.seedDomainUpgradeForTest("durthan castle", "western north wall", "stone western north wall");
    Player.seedDomainUpgradeForTest("durthan castle", "eastern north wall", "stone eastern north wall");
    Player.seedDomainUpgradeForTest("durthan castle", "western south wall", "stone western south wall");
    Player.seedDomainUpgradeForTest("durthan castle", "eastern south wall", "stone eastern south wall");
    Player.seedDomainUpgradeForTest("durthan castle", "northern west wall", "stone northern west wall");
    Player.seedDomainUpgradeForTest("durthan castle", "southern west wall", "stone southern west wall");
    Player.seedDomainUpgradeForTest("durthan castle", "northern east wall", "stone northern east wall");
    Player.seedDomainUpgradeForTest("durthan castle", "southern east wall", "stone southern east wall");
    Player.seedDomainUpgradeForTest("durthan castle", "western north castle wall", "stone western north castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "western south castle wall", "stone western south castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "eastern north castle wall", "stone eastern north castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "eastern south castle wall", "stone eastern south castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "northern west castle wall", "stone northern west castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "northern east castle wall", "stone northern east castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "southern west castle wall", "stone southern west castle wall");
    Player.seedDomainUpgradeForTest("durthan castle", "southern east castle wall", "stone southern east castle wall");

    Region.loadDomain(Player, "durthan castle");

    ExpectEq("\n                                                                           \n"
        "                              +====+            +==---==+            +====+\n"
        "                              |+~~+|============| x x x |============|+~~+|\n"
        "                              |+~~+ .?.         +=======+         .?. +~~+|\n"
        "                              +=    ...                           ...    =+\n"
        "                               | ..    +====+      +-+      +====+    .. | \n"
        "                               | ?.    |+~~+|======+ +======|+~~+|    .? | \n"
        "                               | ..    |+~~+ .?.         .?. +~~+|    .. | \n"
        "                               |       +=    ...         ...    =+       | \n"
        "                               |        | ..                 .. |        | \n"
        "                              +==+      | ?.    +=======+    .? |      +==+\n"
        "                              |x |      | ..    | +---+ |    .. |      | x|\n"
        "                              |  |     +-+      | |   | |      +-+     |  |\n"
        "                              |  |     +-+      | +---+ |      +-+     |  |\n"
        "                              |x |      | ..    +=======+    .. |      | x|\n"
        "                              +==+      | ?.                 .? |      +==+\n"
        "                               |        | ..                 .. |        | \n"
        "                               |       +=    ...         ...    =+       | \n"
        "                               | ..    |+~~+ .?.         .?. +~~+|    .. | \n"
        "                               | ?.    |+~~+|======+ +======|+~~+|    .? | \n"
        "                               | ..    +====+      +-+      +====+    .. | \n"
        "                              +=    ...                           ...    =+\n"
        "                              |+~~+ .?.         +==---==+         .?. +~~+|\n"
        "                              |+~~+|============| x x x |============|+~~+|\n"
        "                              +====+            +=======+            +====+\n"
        "                                                                           \n"
        "                                                                           \n"
        "                                                                           \n"
        "                                                                           \n"
        "                                                                           \n", 
        removeRightmostSegment(Region.displayMap(Player)));

    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void GenericDomainLocationPersistsOwnerHoldingAndSegment()
{
    getService("environment");
    Player.addPlayerHolding("durthan castle");
    object region = Player.getDomainRegion("durthan castle");
    string *segments = objectp(region) ?
        region->getDomainSegmentKeys() : ({});
    object room = sizeof(segments) ?
        region->getEnvironment(segments[0]) : 0;

    ExpectTrue(objectp(room),
        "A generic holding must expose a projected room");
    if (objectp(room))
    {
        move_object(Player, room);
        ExpectEq(room, environment(Player),
            "The player must occupy the projected room before saving");
        ExpectEq(region, Player->getExistingDomainRegion("durthan castle"),
            "The holding keeps the region instance used by its room");
        ExpectEq("durthan castle", region->domainLocation(),
            "The projected region identifies its holding");
        ExpectTrue(region->isDomainRegion());
        ExpectEq(Player->RealName(), region->domainProjectionOwner());
        ExpectTrue(member(Player->getPlayerHoldingLocations(),
            "durthan castle") >= 0);
        ExpectTrue(region->isDomainSegment(room->getCoordinates()));
        ExpectTrue(mappingp(getService("domain")->getPlayerHolding(Player,
            "durthan castle")));
        mapping locationForPersistence =
            Player->getDomainLocationForPersistence();
        ExpectTrue(mappingp(locationForPersistence),
            sprintf("Domain location persistence data: %O",
                locationForPersistence));
        mapping savedData = Player->snapshotMaterialAttributesForTest();
        ExpectEq(sprintf("domain-location|%s:%s|%s|%s",
            locationForPersistence["owner"],
            locationForPersistence["holding"],
            locationForPersistence["segment"],
            locationForPersistence["fallback"]), savedData["location"],
            "The saved location uses the stable holding reference");
        mapping resolution = Player->resolveSavedDomainLocation(
            locationForPersistence["owner"],
            locationForPersistence["holding"],
            locationForPersistence["segment"]);
        ExpectEq(room, resolution["room"]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void GeneratedDomainProjectionPatchesComponentLayoutInPlace()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("durthan castle");
    Region.loadDomain(Player, "durthan castle");

    string *segments = Region.getDomainSegmentKeys();
    mapping previousIcons = ([]);
    mapping previousRooms = ([]);
    foreach (string segment in segments)
    {
        previousIcons[segment] =
            sprintf("%O", Region->getDomainMapIcon(segment));
        previousRooms[segment] = Region->getEnvironment(segment);
    }

    Player.seedDomainUpgradeForTest("durthan castle", "keep", "stone keep");
    Region->refreshDomainProjection(Player, "durthan castle");

    int changedIcons = 0;
    foreach (string segment in segments)
    {
        if (previousIcons[segment] !=
            sprintf("%O", Region->getDomainMapIcon(segment)))
        {
            changedIcons++;
        }
        ExpectEq(previousRooms[segment], Region->getEnvironment(segment),
            "Component layout refreshes must preserve stable room objects");
    }
    ExpectTrue(changedIcons > 0,
        "The committed keep component updates its projected map tiles");
    ExpectEq(sizeof(segments), sizeof(Region->getDomainSegmentKeys()));

    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void DomainSegmentsAreAddressableAndOnlyExitToMappedNeighbors()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("durthan castle");
    Region.loadDomain(Player, "durthan castle");

    string *segments = Region.getDomainSegmentKeys();
    ExpectEq(153, sizeof(segments));
    ExpectEq(26, Region->xDimension());
    ExpectEq(10, Region->yDimension());

    foreach (string segment in segments)
    {
        int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
        int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
        mapping cell = Region->coordinateToMapping(x, y);
        object room = Region->getEnvironment(segment);

        ExpectTrue(mappingp(cell));
        ExpectTrue(cell["is placed"]);
        ExpectTrue(objectp(room));
        ExpectEq(segment, room->getCoordinates());
        ExpectEq(Region, room->getRegion());
        ExpectTrue(member(inherit_list(room),
            "/lib/environment/environment.c") >= 0);
        ExpectFalse(member(inherit_list(room),
            "/lib/environment/generatedEnvironment.c") >= 0);

        mapping exits = room->getExitDirections()["default"];
        foreach (string direction in m_indices(exits))
        {
            mapping exit = exits[direction];
            ExpectTrue(member(segments, exit["destination"]) >= 0);
            ExpectEq(Region, exit["region"]);
        }
    }

    ExpectTrue(member(segments, "25x5") >= 0);
    ExpectTrue(objectp(Region->getEnvironment("25x5")));
    ExpectEq(0, Region->getEnvironment("26x5"));
    ExpectEq(0, Region->getEnvironment("8x5"));
    ExpectFalse(member(
        Region->getEnvironment("9x5")->getExitDirections()["default"],
        "west"));

    object westRoom = Region->getEnvironment("24x5");
    object eastRoom = Region->getEnvironment("25x5");
    ExpectTrue(member(westRoom->getExitDirections()["default"], "east"));
    ExpectFalse(member(eastRoom->getExitDirections()["default"], "east"));

    Region->setDomainEdge("24x5", "east", 0);
    Player.move("24x5", "west", 1, Region);
    SecondPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    SecondPlayer->Name("alice");
    SecondPlayer->addCommands();
    SecondPlayer->move("24x5", "west", 1, Region);
    ExpectEq(westRoom, environment(Player));
    ExpectEq(westRoom, environment(SecondPlayer));

    Region->setDomainEdge("24x5", "east", 1);
    command("east", Player);
    command("east", SecondPlayer);
    ExpectEq(eastRoom, environment(Player),
        "A new direction works without either player re-entering");
    ExpectEq(eastRoom, environment(SecondPlayer));

    command("west", Player);
    command("west", SecondPlayer);
    Region->setDomainEdge("24x5", "east", 0);
    command("east", Player);
    command("east", SecondPlayer);
    ExpectEq(westRoom, environment(Player),
        "Removing a live direction blocks both occupants");
    ExpectEq(westRoom, environment(SecondPlayer));
    ExpectFalse(member(westRoom->getExitDirections()["default"], "east"));
    ExpectFalse(member(eastRoom->getExitDirections()["default"], "west"));
    ExpectFalse(member(Region->coordinateToMapping(24, 5)["state exits"]
        ["default"], "east"));

    Region->setDomainEdge("24x5", "east", 1);
    command("east", Player);
    command("east", SecondPlayer);
    ExpectEq(eastRoom, environment(Player));
    ExpectEq(eastRoom, environment(SecondPlayer));
    ExpectTrue(member(eastRoom->getExitDirections()["default"], "west"));

    ToggleCallOutBypass();
}

void DomainRegionConstructionRevisionPreservesLiveProjection()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("argalen keep");
    object originalRegion = Player.getDomainRegion("argalen keep");
    object originalRoom = originalRegion->getEnvironment("5x3");
    string *originalSegments = originalRegion->getDomainSegmentKeys();

    ExpectEq(29, sizeof(originalSegments));
    ExpectTrue(objectp(originalRoom));
    move_object(Player, originalRoom);

    Player.seedDomainUpgradeForTest("argalen keep", "keep", "stone keep");
    object occupiedRegion = Player.getDomainRegion("argalen keep");
    ExpectEq(originalRegion, occupiedRegion);
    ExpectTrue(objectp(originalRoom),
        "A revision change must not retire an occupied room");

    object exterior = load_object("/areas/argalen-keep/surrounding/12x8.c");
    move_object(Player, exterior);
    ExpectEq(exterior, environment(Player));
    ExpectFalse(originalRegion->hasDomainPlayerOccupants());
    object refreshedRegion = Player.getDomainRegion("argalen keep");

    ExpectEq(originalRegion, refreshedRegion,
        "A revision refresh must patch the existing region");
    ExpectEq(29, sizeof(refreshedRegion->getDomainSegmentKeys()));
    ExpectTrue(objectp(refreshedRegion->getEnvironment("5x3")));
    ExpectEq(originalRoom, refreshedRegion->getEnvironment("5x3"),
        "An empty room must not be replaced during a revision refresh");
    ExpectTrue(Player.removePlayerHolding("argalen keep"));

    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void SealedDomainSegmentRetainsSafeReturnExit()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("argalen keep");
    object region = Player.getDomainRegion("argalen keep");
    object room = region->getEnvironment("5x3");
    string *directions = m_indices(
        room->getExitDirections()["default"]);
    object carriedItem = clone_object(
        "/lib/tests/support/items/testSword.c");

    foreach (string segment in region->getDomainSegmentKeys())
    {
        object segmentRoom = region->getEnvironment(segment);
        ExpectTrue(member(segmentRoom->getExitDirections()["default"],
            "out"), sprintf("Segment %s must have a return exit", segment));
    }

    ExpectTrue(member(room->getExitDirections()["default"], "out"));
    foreach (string direction in directions)
    {
        mapping exit = room->getExitDirections()["default"][direction];
        if (mappingp(exit) && exit["region"] == region)
        {
            region->setDomainEdge("5x3", direction, 0);
        }
    }
    ExpectTrue(member(room->getExitDirections()["default"], "out"));

    SecondPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    SecondPlayer->Name("alice");
    SecondPlayer->addCommands();
    move_object(carriedItem, SecondPlayer);
    move_object(Player, room);
    move_object(SecondPlayer, room);
    command("out", Player);
    object exterior = load_object("/areas/argalen-keep/surrounding/12x8.c");
    ExpectEq(exterior, environment(Player));

    ExpectFalse(Player.removePlayerHolding("argalen keep"),
        "A live occupant must prevent the holding room projection "
        "from being destroyed");
    ExpectEq(load_object("/areas/argalen-keep/surrounding/12x8.c"),
        environment(Player));
    ExpectEq(room, environment(SecondPlayer));
    ExpectEq(SecondPlayer, environment(carriedItem));

    command("out", SecondPlayer);
    ExpectEq(exterior, environment(Player));
    ExpectEq(exterior, environment(SecondPlayer));
    ExpectEq(SecondPlayer, environment(carriedItem));
    ExpectTrue(Player.removePlayerHolding("argalen keep"));
    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void DomainRegionRevisionRefreshPreservesEveryPlayerOccupant()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("argalen keep");
    object originalRegion = Player.getDomainRegion("argalen keep");
    object originalRoom = originalRegion->getEnvironment("5x3");
    SecondPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    SecondPlayer->Name("alice");
    SecondPlayer->addCommands();

    move_object(Player,
        load_object("/areas/argalen-keep/surrounding/12x8.c"));
    move_object(SecondPlayer, originalRoom);
    Player.seedDomainUpgradeForTest("argalen keep", "keep", "stone keep");

    object occupiedRegion = Player.getDomainRegion("argalen keep");
    ExpectEq(originalRegion, occupiedRegion,
        "A revision refresh must preserve a room occupied by another "
        "player");
    ExpectEq(originalRoom, environment(SecondPlayer));

    command("out", SecondPlayer);
    object refreshedRegion = Player.getDomainRegion("argalen keep");
    ExpectEq(originalRegion, refreshedRegion,
        "The region stays live after its last occupant leaves");
    ExpectTrue(objectp(refreshedRegion->getEnvironment("5x3")));
    ExpectEq(originalRoom, refreshedRegion->getEnvironment("5x3"),
        "The last occupant leaving must not replace the room");

    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void DomainUnitRosterSurvivesHoldingSnapshotAndRestore()
{
    ToggleCallOutBypass();
    Player.addPlayerHolding("argalach castle");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);

    ExpectTrue(Player.seedDomainUnitForTest("argalach castle",
        "argalach:keep:knight:1", "knight", provider, 5));

    mapping snapshot = Player.snapshotDomainsForTest();
    object restored = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    restored.restoreDomainsForTest(snapshot);
    mapping roster = restored.getDomainUnitRoster("argalach castle");
    mapping unit = getService("domain")->getDomainUnit(
        ([ "units": roster, "revision": 1 ]),
        "argalach:keep:knight:1");

    ExpectEq("knight", unit["troop type"]);
    ExpectEq(5, unit["strength"]);
    ExpectEq(provider, unit["home provider"]);
    ExpectEq("stationed", unit["status"]);

    destruct(restored);
    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void DomainUnitCannotBeAddedWithoutCommittedProvider()
{
    Player.addPlayerHolding("argalach castle");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);

    ExpectFalse(Player.addDomainUnit("argalach castle",
        "unbuilt:keep:knight:1", "knight", provider, 1));
    ExpectEq(0, sizeof(Player.getDomainUnitRoster("argalach castle")));
}

/////////////////////////////////////////////////////////////////////////////
void DomainUnitRequiresTheCurrentCommittedProviderIdentity()
{
    Player.addPlayerHolding("argalach castle");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);

    ExpectFalse(Player.addDomainUnit("argalach castle",
        "unbuilt-provider-unit", "knight", provider, 1));
    Player.seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    ExpectTrue(Player.addDomainUnit("argalach castle",
        "committed-provider-unit", "knight", provider, 1));

    Player.seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Simple Square Stone Keep");
    ExpectFalse(Player.addDomainUnit("argalach castle",
        "retired-provider-unit", "knight", provider, 1));

    mapping invalidProvider = provider + ([]);
    invalidProvider["section"] = "unbuilt tower";
    ExpectFalse(Player.addDomainUnit("argalach castle",
        "invalid-provider-unit", "knight", invalidProvider, 1));
}

/////////////////////////////////////////////////////////////////////////////
void StationedTroopsProjectOnlyAtMappedSegmentsAndRefreshAfterReassignment()
{
    string unitId = "argalach:keep:knight:room-projection";
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);

    ToggleCallOutBypass();
    Player.addPlayerHolding("argalach castle");
    Player.seedDomainCampaignProviderForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    ExpectTrue(Player.addDomainUnit("argalach castle", unitId, "knight",
        provider, 1));
    Region.loadDomain(Player, "argalach castle");

    object keepRoom = Region.getEnvironment("2x0");
    object unanchoredRoom = Region.getEnvironment("1x0");
    mixed roomFailure = catch(keepRoom->buildRoomSnapshot(Player); nolog);
    ExpectFalse(stringp(roomFailure),
        sprintf("The anchored room snapshot should build: %O", roomFailure));
    unanchoredRoom->buildRoomSnapshot(Player);
    move_object(Player, keepRoom);
    roomFailure = catch(keepRoom->long(0, Player); nolog);
    ExpectFalse(stringp(roomFailure),
        sprintf("The anchored room description should build: %O",
            roomFailure));
    ExpectEq(1, domainStationProjectionCount(keepRoom),
        "stationed troops appear at their explicit holding anchor");
    ExpectEq(0, domainStationProjectionCount(unanchoredRoom),
        "unmapped segments do not inherit a stationed force");

    mapping roster = Player->getDomainUnitRosterForService("argalach castle");
    roster["units"] = ([]);
    roomFailure = catch(keepRoom->buildRoomSnapshot(Player); nolog);
    ExpectFalse(stringp(roomFailure),
        sprintf("The refreshed room snapshot should build: %O",
            roomFailure));
    ExpectEq(0, domainStationProjectionCount(keepRoom),
        "roster changes remove stale live room projections");
    ExpectEq(0, domainStationProjectionCount(unanchoredRoom),
        "an unanchored new station is not projected into a guessed room");

    ToggleCallOutBypass();
}

/////////////////////////////////////////////////////////////////////////////
void NpcCampaignIsOwnerScopedAndSurvivesPersistenceRetry()
{
    object restored;
    object retry;
    mapping campaign;
    mapping result;
    mapping repeated;
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);

    ExpectFalse(startNpcCampaign(Player, "unowned castle",
        "unauthorized-campaign"));
    ExpectFalse(Player.getActiveDomainCampaign("unowned castle"));

    ToggleCallOutBypass();
    Player.addPlayerHolding("argalach castle");
    ExpectTrue(Player.seedDomainUnitForTest("argalach castle",
        "argalach:keep:knight:1", "knight", provider, 5));
    ExpectTrue(startNpcCampaign(Player, "argalach castle",
        "persisted-campaign"));
    campaign = Player.getActiveDomainCampaign("argalach castle");
    ExpectTrue(commitNpcCampaignOrder(Player, "argalach castle",
        "persisted-campaign", "argalach:keep:knight:1", "attack"));

    restored = clone_object("/lib/tests/support/services/mockPlayer.c");
    restored.restoreDomainsForTest(Player.snapshotDomainsForTest());
    campaign = restored.getActiveDomainCampaign("argalach castle");
    ExpectEq("orders", campaign["status"]);
    ExpectEq("attack", campaign["orders"]["argalach:keep:knight:1"]);

    result = resolveNpcCampaignRound(restored,
        "argalach castle", "persisted-campaign", campaign["round id"]);
    ExpectTrue(mappingp(result));
    ExpectEq(4, restored.getDomainUnitRoster("argalach castle")
        ["argalach:keep:knight:1"]["strength"]);

    retry = clone_object("/lib/tests/support/services/mockPlayer.c");
    retry.restoreDomainsForTest(restored.snapshotDomainsForTest());
    repeated = resolveNpcCampaignRound(retry,
        "argalach castle", "persisted-campaign", campaign["round id"]);
    ExpectEq(result["objective"], repeated["objective"]);
    ExpectEq(4, retry.getDomainUnitRoster("argalach castle")
        ["argalach:keep:knight:1"]["strength"]);

    destruct(retry);
    destruct(restored);
    ToggleCallOutBypass();
}
