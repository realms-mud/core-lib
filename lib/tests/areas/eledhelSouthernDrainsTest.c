//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/areas/eledhelCountrysideTest.c";

private string QuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/"
    "rain-in-physic-garden.c";
private string RatSeasonQuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/rat-season.c";
private string WatsWayOutQuestPath =
    "/areas/eledhel/under-city/southern-drains/quests/wats-way-out.c";

void Init()
{
    selectTestMethods(({
        "SouthernDrainsHavePublicSharedEntrances",
        "ExpandedDrainNetworkReachesPublicCellarAndSealedOutfall",
        "OutfallTideCycleWarnsAndKeepsEscapeOpen",
        "SouthernDrainWildlifeAndDryChamberStayPublic",
        "RatSeasonRequiresEvidenceAndResolvesPerPlayer",
        "WatsWayOutAllowsBothStartersAndResolvesPerPlayer",
        "DrainReviewNeedsEvidenceAndOffersFairResolutions"
    }));
}

void Setup()
{
    Region = 0;
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Harvested = ({});
    Spawned = ({});
}

void SouthernDrainsHavePublicSharedEntrances()
{
    object region = load_object(
        "/areas/eledhel/under-city/southern-drains/region.c");
    object halls = load_object(
        "/areas/eledhel/southern-city/halls-of-justice/3x3.c");
    object street = load_object("/areas/eledhel/southern-city/12x4.c");
    object drainEntry = region->getEnvironment("12x4");
    object streetEntry = region->getEnvironment("12x8");
    object spill = region->getEnvironment("13x6");
    string *coordinates = ({
        "12x4", "12x5", "12x6", "12x7", "12x8", "13x6", "13x7",
        "10x5", "11x5", "10x6", "11x6", "10x7", "11x7",
        "14x7", "15x7", "16x7", "16x6", "17x5", "17x6", "18x5",
        "19x5", "19x6", "17x7", "18x7", "19x7", "20x7", "21x7",
        "22x7", "23x7", "24x7"
    });

    ExpectEq(2, region->regionLevel());
    ExpectEq(30, sizeof(coordinates));
    foreach (string coordinate in coordinates)
    {
        ExpectTrue(objectp(region->getEnvironment(coordinate)), coordinate);
    }

    ExpectEq("/areas/eledhel/under-city/southern-drains/12x4.c",
        halls->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/southern-city/halls-of-justice/3x3.c",
        drainEntry->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/12x8.c",
        street->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/southern-city/12x4.c",
        streetEntry->getExitDirections()["default"]["up"]);
    ExpectFalse(drainEntry->cloneOwner());
    ExpectTrue(member(inherit_list(drainEntry),
        "/lib/environment/environment.c") >= 0);
    ExpectEq(-1, member(inherit_list(drainEntry),
        "/areas/eledhel/under-city/underCityRoom.c"));
    ExpectEq("/areas/eledhel/under-city/southern-drains/12x6.c",
        spill->getExitDirections()["default"]["west"]);
    ExpectEq(1, sizeof(spill->getExitDirections()["default"]));
    Harvested += ({ region, halls, street });
}

void ExpandedDrainNetworkReachesPublicCellarAndSealedOutfall()
{
    object region = load_object(
        "/areas/eledhel/under-city/southern-drains/region.c");
    object westJunction = clone_object(
        "/areas/eledhel/under-city/southern-drains/12x5.c");
    object runoffPool = clone_object(
        "/areas/eledhel/under-city/southern-drains/10x6.c");
    object cellarJunction = clone_object(
        "/areas/eledhel/under-city/southern-drains/16x6.c");
    object cellarPassage = clone_object(
        "/areas/eledhel/under-city/southern-drains/17x6.c");
    object cellar = clone_object(
        "/areas/eledhel/under-city/southern-drains/19x6.c");
    object cellarTurn = clone_object(
        "/areas/eledhel/under-city/southern-drains/19x5.c");
    object outfallApproach = clone_object(
        "/areas/eledhel/under-city/southern-drains/19x7.c");
    object outfall = clone_object(
        "/areas/eledhel/under-city/southern-drains/24x7.c");
    object inn = clone_object(
        "/areas/eledhel/southern-city/inn/0x1.c");
    object innStore = clone_object(
        "/areas/eledhel/southern-city/inn/1x0.c");

    ExpectEq("/areas/eledhel/under-city/southern-drains/11x5.c",
        westJunction->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/10x5.c",
        runoffPool->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/11x6.c",
        runoffPool->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/10x7.c",
        runoffPool->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/17x6.c",
        cellarJunction->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/17x5.c",
        cellarPassage->getExitDirections()["default"]["north"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/19x6.c",
        cellarTurn->getExitDirections()["default"]["south"]);
    ExpectEq("/areas/eledhel/southern-city/inn/1x0.c",
        cellar->getExitDirections()["default"]["up"]);
    ExpectEq("/areas/eledhel/southern-city/inn/1x0.c",
        inn->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/southern-city/inn/0x1.c",
        innStore->getExitDirections()["default"]["west"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/19x6.c",
        innStore->getExitDirections()["default"]["down"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/20x7.c",
        outfallApproach->getExitDirections()["default"]["east"]);
    ExpectEq("/areas/eledhel/under-city/southern-drains/23x7.c",
        outfall->getExitDirections()["default"]["west"]);
    ExpectFalse(member(outfall->getExitDirections()["default"], "east"));
    ExpectTrue(outfall->isEnvironmentalElement("barred outfall"));
    ExpectTrue(outfall->isEnvironmentalElement("outfall tide marks"));

    ExpectFalse(cellar->cloneOwner());
    ExpectFalse(outfall->cloneOwner());
    ExpectEq(-1, member(inherit_list(cellar),
        "/areas/eledhel/under-city/underCityRoom.c"));
    ExpectEq(-1, member(inherit_list(outfall),
        "/areas/eledhel/under-city/underCityRoom.c"));
    ExpectFalse(objectp(innStore->getShop()));

    Harvested += ({
        region, westJunction, runoffPool, cellarJunction, cellarPassage,
        cellar, cellarTurn, outfallApproach, outfall, inn, innStore
    });
}

void OutfallTideCycleWarnsAndKeepsEscapeOpen()
{
    string root = "/areas/eledhel/under-city/southern-drains/";
    object tideSchedule = load_object(root + "tideSchedule.c");
    object approach = clone_object(root + "21x7.c");
    object firstFloodRoom = clone_object(root + "22x7.c");
    object secondFloodRoom = clone_object(root + "23x7.c");
    object outfall = clone_object(root + "24x7.c");
    int timestamp = time();
    int ingressAllowed = !tideSchedule->isHighWaterAt(timestamp);

    ExpectEq("low", tideSchedule->stateAt(0));
    ExpectEq("rising", tideSchedule->stateAt(900));
    ExpectEq("high", tideSchedule->stateAt(1800));
    ExpectEq("falling", tideSchedule->stateAt(2700));
    ExpectEq("low", tideSchedule->stateAt(3600));
    ExpectEq(1, tideSchedule->secondsUntilNextPhaseAt(899));
    ExpectEq(900, tideSchedule->secondsUntilNextPhaseAt(0));

    ExpectFalse(tideSchedule->allowsEntryAt(
        root + "22x7.c", root + "21x7.c", 1800));
    ExpectFalse(tideSchedule->allowsEntryAt(
        root + "23x7.c", root + "22x7.c", 1800));
    ExpectFalse(tideSchedule->allowsEntryAt(
        root + "24x7.c", root + "23x7.c", 1800));
    ExpectTrue(tideSchedule->allowsEntryAt(
        root + "22x7.c", root + "21x7.c", 1799));
    ExpectTrue(tideSchedule->allowsEntryAt(
        root + "22x7.c", root + "23x7.c", 1800));
    ExpectTrue(tideSchedule->allowsEntryAt(
        root + "23x7.c", root + "24x7.c", 1800));
    ExpectEq(ingressAllowed,
        firstFloodRoom->moveFromIsAllowed(Player, approach));
    ExpectEq(ingressAllowed,
        secondFloodRoom->moveFromIsAllowed(Player, firstFloodRoom));
    ExpectEq(ingressAllowed,
        outfall->moveFromIsAllowed(Player, secondFloodRoom));
    ExpectTrue(firstFloodRoom->moveFromIsAllowed(Player, secondFloodRoom));
    ExpectTrue(secondFloodRoom->moveFromIsAllowed(Player, outfall));
    ExpectFalse(member(outfall->getExitDirections()["default"], "east"));
    ExpectTrue(approach->isEnvironmentalElement("outfall tide schedule"));

    Harvested += ({
        tideSchedule, approach, firstFloodRoom, secondFloodRoom, outfall
    });
}

private object findAmbientCreature(object room, string *species)
{
    object creature = 0;

    foreach (object inhabitant in all_inventory(room))
    {
        if (inhabitant != Player &&
            function_exists("isRealizationOfNpc", inhabitant) &&
            inhabitant->isRealizationOfNpc() &&
            member(species, inhabitant->persona()) >= 0)
        {
            creature = inhabitant;
        }
    }

    return creature;
}

void SouthernDrainWildlifeAndDryChamberStayPublic()
{
    string root = "/areas/eledhel/under-city/southern-drains/";
    object upperRunoff = clone_object(root + "10x6.c");
    object culvert = clone_object(root + "17x6.c");
    object dryChamber = clone_object(root + "18x7.c");
    object outfallChannel = clone_object(root + "23x7.c");
    object outfallGate = clone_object(root + "24x7.c");
    object tideSchedule = load_object(root + "tideSchedule.c");
    object creature = 0;

    ExpectTrue(dryChamber->isEnvironmentalElement("wood plank floor"));
    ExpectTrue(dryChamber->isEnvironmentalElement("sleeping cot"));
    ExpectFalse(dryChamber->isEnvironmentalElement("salt sacks"));
    ExpectFalse(dryChamber->isEnvironmentalElement("false-bottomed barrel"));
    ExpectFalse(dryChamber->isEnvironmentalElement("Lorian's seal"));
    ExpectFalse(dryChamber->isEnvironmentalElement("label press"));

    set_this_player(Player);
    move_object(Player, upperRunoff);
    creature = findAmbientCreature(upperRunoff, ({ "rat", "muskrat" }));
    ExpectTrue(objectp(creature), "upper runoff wildlife");
    if (objectp(creature))
    {
        ExpectEq(1, creature->effectiveLevel());
        Spawned += ({ creature });
    }

    move_object(Player, culvert);
    creature = findAmbientCreature(culvert, ({ "rat", "raccoon" }));
    ExpectTrue(objectp(creature), "cellar culvert wildlife");
    if (objectp(creature))
    {
        ExpectEq(3, creature->effectiveLevel());
        Spawned += ({ creature });
    }

    move_object(Player, dryChamber);
    creature = findAmbientCreature(dryChamber, ({ "rat" }));
    ExpectTrue(objectp(creature), "dry chamber wildlife");
    if (objectp(creature))
    {
        ExpectEq(1, creature->effectiveLevel());
        Spawned += ({ creature });
    }

    move_object(Player, outfallChannel);
    creature = findAmbientCreature(outfallChannel,
        ({ "otter", "mink", "rat" }));
    ExpectTrue(objectp(creature), "outfall wildlife");
    if (objectp(creature))
    {
        ExpectEq(2, creature->effectiveLevel());
        Spawned += ({ creature });
    }

    ExpectTrue(outfallGate->isEnvironmentalElement("barred outfall"));
    ExpectFalse(member(outfallGate->getExitDirections()["default"],
        "east"));
    ExpectFalse(tideSchedule->allowsEntryAt(root + "22x7.c",
        root + "21x7.c", 1800));
    ExpectTrue(tideSchedule->allowsEntryAt(root + "22x7.c",
        root + "23x7.c", 1800));
    ExpectTrue(tideSchedule->allowsEntryAt(root + "23x7.c",
        root + "24x7.c", 1800));

    Harvested += ({
        upperRunoff, culvert, dryChamber, outfallChannel, outfallGate
    });
}

void RatSeasonRequiresEvidenceAndResolvesPerPlayer()
{
    string root = "/areas/eledhel/under-city/southern-drains/";
    object station = clone_object(root + "11x6.c");
    object tracks = clone_object(root + "17x7.c");
    object dryChamber = clone_object(root + "18x7.c");
    object events = load_object(root + "quests/resident-events.c");
    object ratSeason = load_object(root + "quests/rat-season.c");
    object sabeth = 0;
    object pinch = 0;
    object duchess = 0;
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    foreach (object inhabitant in all_inventory(station))
    {
        string path = program_name(inhabitant);
        if (path == root + "characters/sabeth.c")
        {
            sabeth = inhabitant;
        }
        else if (path == root + "characters/pinch.c")
        {
            pinch = inhabitant;
        }
        else if (path == root + "characters/duchess.c")
        {
            duchess = inhabitant;
        }
    }

    ExpectTrue(objectp(sabeth));
    ExpectTrue(objectp(pinch));
    ExpectTrue(objectp(duchess));
    ExpectEq("dog", pinch->persona());
    ExpectEq("dog", duchess->persona());

    set_this_player(Player);
    move_object(Player, station);
    ExpectTrue(events->receiveEvent(sabeth, "beginRatSeason", Player));
    ExpectEq("started", Player->questState(RatSeasonQuestPath));
    ExpectTrue(events->receiveEvent(sabeth, "tellSabeth", Player));
    ExpectEq("started", Player->questState(RatSeasonQuestPath));

    move_object(Player, tracks);
    command("investigate rat tracks", Player);
    ExpectEq("tracks checked", Player->questState(RatSeasonQuestPath));
    move_object(Player, station);
    ExpectTrue(events->receiveEvent(sabeth, "warnFeeders", Player));
    ExpectEq("tracks checked", Player->questState(RatSeasonQuestPath));

    move_object(Player, dryChamber);
    command("investigate bread cache", Player);
    ExpectEq("ready", Player->questState(RatSeasonQuestPath));
    move_object(Player, station);
    ExpectTrue(events->receiveEvent(sabeth, "tellSabeth", Player));
    ExpectEq("reported to Sabeth",
        Player->questState(RatSeasonQuestPath));
    ExpectEq(5, Player->Money());

    otherPlayer.Name("alice");
    ExpectTrue(otherPlayer->beginQuest(RatSeasonQuestPath));
    ExpectTrue(ratSeason->receiveEvent(otherPlayer, "inspectRatTracks"));
    ExpectTrue(ratSeason->receiveEvent(otherPlayer, "inspectBreadCache"));
    move_object(otherPlayer, station);
    ExpectTrue(events->receiveEvent(sabeth, "warnFeeders", otherPlayer));
    ExpectEq("feeders warned",
        otherPlayer->questState(RatSeasonQuestPath));
    ExpectEq(5, otherPlayer->Money());
    ExpectEq("reported to Sabeth",
        Player->questState(RatSeasonQuestPath));

    Harvested += ({ station, tracks, dryChamber, otherPlayer });
    Spawned += ({ sabeth, pinch, duchess });
}

void DrainReviewNeedsEvidenceAndOffersFairResolutions()
{
    object station = clone_object(
        "/areas/eledhel/under-city/southern-drains/12x6.c");
    object sump = clone_object(
        "/areas/eledhel/under-city/southern-drains/12x7.c");
    object events = load_object(
        "/areas/eledhel/under-city/southern-drains/quests/"
        "resident-events.c");
    object quest = load_object(QuestPath);
    object ottilie = 0;
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    foreach (object inhabitant in all_inventory(station))
    {
        if (inhabitant != Player && inhabitant->id("Mother Ottilie"))
        {
            ottilie = inhabitant;
            Spawned += ({ inhabitant });
        }
    }

    ExpectTrue(objectp(ottilie));
    ExpectTrue(ottilie->hasTopic("garden runoff") > -1);
    set_this_player(Player);
    move_object(Player, station);
    ExpectTrue(events->receiveEvent(ottilie, "beginRainReview", Player));
    ExpectEq("started", Player->questState(QuestPath));
    ExpectTrue(events->receiveEvent(ottilie, "fitSharedSluice", Player));
    ExpectEq("started", Player->questState(QuestPath));

    command("investigate tally wall", Player);
    ExpectEq("tally checked", Player->questState(QuestPath));
    move_object(Player, sump);
    command("investigate dye sump", Player);
    ExpectEq("ready", Player->questState(QuestPath));
    move_object(Player, station);
    ExpectTrue(events->receiveEvent(ottilie, "fitSharedSluice", Player));
    ExpectEq("shared sluice", Player->questState(QuestPath));

    ExpectTrue(otherPlayer->beginQuest(QuestPath));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectTallyWall"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "inspectDyeSump"));
    ExpectTrue(quest->receiveEvent(otherPlayer, "breakTheDam"));
    ExpectEq("dam broken", otherPlayer->questState(QuestPath));
    ExpectEq("shared sluice", Player->questState(QuestPath));
    destruct(otherPlayer);
    Harvested += ({ station, sump });
}

void WatsWayOutAllowsBothStartersAndResolvesPerPlayer()
{
    string drainRoot = "/areas/eledhel/under-city/southern-drains/";
    object quay = clone_object("/areas/eledhel/southern-city/22x3.c");
    object station = clone_object(drainRoot + "11x6.c");
    object outfall = clone_object(drainRoot + "23x7.c");
    object halls = clone_object(
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c");
    object drainEvents = load_object(drainRoot + "quests/"
        "resident-events.c");
    object cityEvents = load_object(
        "/areas/eledhel/southern-city/quests/resident-events.c");
    object oldSkipper = 0;
    object sabeth = 0;
    object wat = 0;
    object averin = 0;
    object otherPlayer = clone_object(
        "/lib/tests/support/services/mockPlayer.c");

    foreach (object inhabitant in all_inventory(quay))
    {
        if (program_name(inhabitant) ==
            "/areas/eledhel/southern-city/characters/docks/"
            "old-skipper.c")
        {
            oldSkipper = inhabitant;
        }
    }

    foreach (object inhabitant in all_inventory(station))
    {
        string path = program_name(inhabitant);
        if (path == drainRoot + "characters/sabeth.c")
        {
            sabeth = inhabitant;
        }
    }

    foreach (object inhabitant in all_inventory(outfall))
    {
        if (program_name(inhabitant) ==
            drainRoot + "characters/wat.c")
        {
            wat = inhabitant;
        }
    }

    foreach (object inhabitant in all_inventory(halls))
    {
        if (program_name(inhabitant) ==
            "/areas/eledhel/southern-city/halls-of-justice/characters/"
            "judge-clerk.c")
        {
            averin = inhabitant;
        }
    }

    ExpectTrue(objectp(oldSkipper), "Old Skipper spawns at the quay");
    ExpectTrue(objectp(sabeth), "Sabeth spawns at the drain station");
    ExpectTrue(objectp(wat), "Wat spawns at the outfall");
    ExpectTrue(objectp(averin), "Averin spawns in the Halls");
    ExpectEq("cat", oldSkipper->persona());
    ExpectTrue(oldSkipper->hasTopic("wat trail") > -1,
        "Old Skipper offers Wat's trail");
    ExpectTrue(wat->id("Wat"), "Wat is identifiable");

    set_this_player(Player);
    move_object(Player, quay);
    ExpectTrue(cityEvents->receiveEvent(
        oldSkipper, "beginWatRescue", Player),
        "Old Skipper can start the rescue");
    ExpectEq("started", Player->questState(WatsWayOutQuestPath));
    move_object(Player, station);
    ExpectTrue(drainEvents->receiveEvent(
        sabeth, "takeWatToSabeth", Player),
        "Sabeth can direct the player to Wat");
    ExpectEq("started", Player->questState(WatsWayOutQuestPath));

    move_object(Player, outfall);
    ExpectTrue(drainEvents->receiveEvent(wat, "findWat", Player),
        "Wat can confirm he was found");
    ExpectEq("ready", Player->questState(WatsWayOutQuestPath));
    move_object(Player, station);
    ExpectTrue(drainEvents->receiveEvent(
        sabeth, "beginWatRescue", Player),
        "Sabeth can repeat the rescue prompt");
    ExpectEq("ready", Player->questState(WatsWayOutQuestPath));
    ExpectTrue(drainEvents->receiveEvent(
        sabeth, "takeWatToSabeth", Player),
        "Sabeth accepts Wat");
    ExpectEq("apprenticed to Sabeth",
        Player->questState(WatsWayOutQuestPath));
    move_object(Player, quay);
    ExpectTrue(cityEvents->receiveEvent(
        oldSkipper, "beginWatRescue", Player),
        "Completed rescue stays complete");
    ExpectEq("apprenticed to Sabeth",
        Player->questState(WatsWayOutQuestPath));
    move_object(Player, station);
    ExpectTrue(drainEvents->receiveEvent(
        sabeth, "takeWatToSabeth", Player),
        "Sabeth keeps the completed outcome");
    ExpectEq("apprenticed to Sabeth",
        Player->questState(WatsWayOutQuestPath));

    otherPlayer.Name("alice");
    move_object(otherPlayer, station);
    ExpectTrue(drainEvents->receiveEvent(
        sabeth, "beginWatRescue", otherPlayer),
        "Second player can start independently");
    move_object(otherPlayer, halls);
    ExpectTrue(cityEvents->receiveEvent(
        averin, "takeWatToHalls", otherPlayer),
        "Averin cannot resolve before Wat is found");
    ExpectEq("started", otherPlayer->questState(WatsWayOutQuestPath));

    move_object(otherPlayer, outfall);
    ExpectTrue(drainEvents->receiveEvent(wat, "findWat", otherPlayer),
        "Second player can find Wat");
    move_object(otherPlayer, halls);
    ExpectTrue(cityEvents->receiveEvent(
        averin, "takeWatToHalls", otherPlayer),
        "Averin accepts Wat's testimony");
    ExpectEq("testified at the Halls",
        otherPlayer->questState(WatsWayOutQuestPath));
    ExpectEq("apprenticed to Sabeth",
        Player->questState(WatsWayOutQuestPath));
    ExpectTrue(member(all_inventory(outfall), wat) >= 0);

    Harvested += ({ quay, station, outfall, halls, otherPlayer });
    Spawned += ({ oldSkipper, sabeth, wat, averin });
}
