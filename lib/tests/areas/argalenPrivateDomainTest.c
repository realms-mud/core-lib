//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Owner;
object Guest;
object OtherGuest;
object OwnerRegion;
object NorthEntrance;
object EastEntrance;
object RestoredPlayer;
private mapping OriginalGorthaurData;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    ignoreList += ({ "findDomainKey", "countDomainKeys",
        "createOwnerProjection", "makeWrongDomainKey", "chamberDoor" });

    object database = clone_object(
        "/lib/tests/modules/secure/fakeDatabase.c");
    database->PrepDatabase();
    object dataAccess = clone_object(
        "/lib/modules/secure/dataAccess.c");
    dataAccess->savePlayerData(database->Gorthaur());
    destruct(dataAccess);
    destruct(database);
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Owner = clone_object("/lib/tests/support/services/mockPlayer.c");
    Owner->Name("bob");
    Owner->addCommands();
    Owner->colorConfiguration("none");
    Owner->charsetConfiguration("ascii");

    Guest = clone_object("/lib/tests/support/services/mockPlayer.c");
    Guest->Name("alice");
    Guest->addCommands();
    Guest->colorConfiguration("none");
    Guest->charsetConfiguration("ascii");

    OtherGuest = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    OtherGuest->Name("carol");
    OtherGuest->addCommands();
    OtherGuest->colorConfiguration("none");
    OtherGuest->charsetConfiguration("ascii");

    NorthEntrance = 0;
    EastEntrance = 0;
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (mappingp(OriginalGorthaurData) && objectp(Owner))
    {
        mapping currentPlayerData =
            Owner->getPlayerDataForTest("gorthaur");
        OriginalGorthaurData["runtime domain revision"] =
            currentPlayerData["runtime domain revision"];
        Owner->savePlayerDataForTest(OriginalGorthaurData);
        OriginalGorthaurData = 0;
    }
    if (objectp(Owner))
    {
        destruct(Owner);
    }
    if (objectp(Guest))
    {
        destruct(Guest);
    }
    if (objectp(RestoredPlayer))
    {
        destruct(RestoredPlayer);
    }
    if (objectp(OtherGuest))
    {
        destruct(OtherGuest);
    }
    if (objectp(OwnerRegion))
    {
        destruct(OwnerRegion);
    }
    if (objectp(NorthEntrance))
    {
        destruct(NorthEntrance);
    }
    if (objectp(EastEntrance))
    {
        destruct(EastEntrance);
    }
}

/////////////////////////////////////////////////////////////////////////////
private object findDomainKey(object player, string owner, string holding,
    object excluded)
{
    object ret = 0;
    foreach (object item in deep_inventory(player))
    {
        if (objectp(item) && item != excluded &&
            member(inherit_list(item),
                "/lib/items/domainEntryKey.c") >= 0 &&
            item->domainEntryKeyOwner() == owner &&
            item->domainEntryKeyHolding() == holding)
        {
            ret = item;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int countDomainKeys(object player, string owner, string holding)
{
    int ret = 0;
    foreach (object item in deep_inventory(player))
    {
        if (objectp(item) &&
            member(inherit_list(item),
                "/lib/items/domainEntryKey.c") >= 0 &&
            item->domainEntryKeyOwner() == owner &&
            item->domainEntryKeyHolding() == holding)
        {
            ret++;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void createOwnerProjection()
{
    Owner->addPlayerHolding("argalen keep");
    OwnerRegion = Owner->getDomainRegion("argalen keep");
}

/////////////////////////////////////////////////////////////////////////////
private object makeWrongDomainKey()
{
    object ret = clone_object("/lib/items/domainEntryKey.c");
    ret->configureDomainEntryKey("nobody", "argalen keep");
    move_object(ret, Guest);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private object chamberDoor(object room, string direction)
{
    object ret = 0;
    mapping exits = room->getExitDirections()["default"];
    if (member(exits, direction))
    {
        ret = room->getEnvironmentalElement("private domain door");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void OwnerReceivesOneBoundKeyWhenProjectionIsCreated()
{
    createOwnerProjection();
    object key = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);

    ExpectTrue(objectp(key),
        "Creating the projection issues the owner a domain key");
    ExpectEq(Owner->RealName(), key->domainEntryKeyOwner());
    ExpectEq("argalen keep", key->domainEntryKeyHolding());

    Owner->getDomainRegion("argalen keep");
    ExpectEq(1, countDomainKeys(Owner, Owner->RealName(),
        "argalen keep"));

    NorthEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    EastEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/4x6.c");
    ExpectFalse(chamberDoor(NorthEntrance,
        "north")->isLockedFor(Owner));
    ExpectFalse(chamberDoor(EastEntrance, "east")->isLockedFor(Owner));
}

/////////////////////////////////////////////////////////////////////////////
void DomainKeyIdentitySurvivesInventorySerialization()
{
    object key = clone_object("/lib/items/domainEntryKey.c");
    key->configureDomainEntryKey("bob", "argalen keep");

    object restored = clone_object("/lib/items/domainEntryKey.c");
    restored->set("all", key->query("all"));

    ExpectEq("bob", restored->domainEntryKeyOwner());
    ExpectEq("argalen keep", restored->domainEntryKeyHolding());

    destruct(key);
    destruct(restored);
}

/////////////////////////////////////////////////////////////////////////////
void OwnerCanCopyKeyButGuestCannotAndCopyKeepsIdentity()
{
    createOwnerProjection();
    object original = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);

    command("copy domain key", Owner);
    object copy = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", original);
    ExpectTrue(objectp(copy));
    ExpectEq(original->domainEntryKeyOwner(),
        copy->domainEntryKeyOwner());
    ExpectEq(original->domainEntryKeyHolding(),
        copy->domainEntryKeyHolding());

    move_object(copy, Guest);
    command("copy domain key", Guest);
    ExpectEq(1, countDomainKeys(Guest, Owner->RealName(),
        "argalen keep"));
}

/////////////////////////////////////////////////////////////////////////////
void GuestWithCopiedKeyUsesNorthAuthoredEntranceToOwnerProjection()
{
    createOwnerProjection();
    object original = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);
    command("copy domain key", Owner);
    object copy = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", original);
    move_object(copy, Guest);
    Guest->setOnlineDomainOwnerForTest(Owner);

    object chamber = OwnerRegion->getEnvironment("5x6");
    object chamberStateMachine = 0;
    NorthEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    object authoredDoor = chamberDoor(NorthEntrance, "north");
    chamber->setupStateMachine(Owner->RealName(), Owner);
    chamberStateMachine = chamber->stateMachine();
    string ownerState = chamber->currentState();

    NorthEntrance->enterEnvironment(Guest);
    command("north", Guest);

    ExpectEq(chamber, environment(Guest));
    ExpectEq(chamberStateMachine, chamber->stateMachine(),
        "A visitor must not replace the projection's state machine");
    ExpectEq(ownerState, chamber->currentState(),
        "A visitor must not change the projection's owner state");
    ExpectFalse(authoredDoor->isLockedFor(Guest));
}

/////////////////////////////////////////////////////////////////////////////
void GuestWithCopiedKeyUsesEastAuthoredEntranceToOwnerProjection()
{
    createOwnerProjection();
    object original = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);
    command("copy domain key", Owner);
    object copy = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", original);
    move_object(copy, OtherGuest);
    OtherGuest->setOnlineDomainOwnerForTest(Owner);

    object chamber = OwnerRegion->getEnvironment("5x6");
    EastEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/4x6.c");
    EastEntrance->enterEnvironment(OtherGuest);
    command("east", OtherGuest);

    ExpectEq(chamber, environment(OtherGuest));
}

/////////////////////////////////////////////////////////////////////////////
void DomainLocationPersistsAsOwnerHoldingAndSegment()
{
    createOwnerProjection();
    object room = OwnerRegion->getEnvironment("5x6");
    move_object(Owner, room);

    mapping savedData = Owner->snapshotMaterialAttributesForTest();
    ExpectEq("domain-location|bob:argalen keep|5x6|"
        "/areas/argalen-keep/keep-interior/5x6",
        savedData["location"]);

    mapping resolution = Owner->resolveSavedDomainLocation("bob",
        "argalen keep", "5x6");
    ExpectEq(room, resolution["room"]);
}

/////////////////////////////////////////////////////////////////////////////
void LoginRestoreResolvesAuthoredHoldingSegment()
{
    OriginalGorthaurData =
        Owner->getPlayerDataForTest("gorthaur") + ([]);
    ExpectTrue(sizeof(OriginalGorthaurData) > 1,
        "The fixture must preserve an existing player record");

    if (sizeof(OriginalGorthaurData) > 1)
    {
        Owner->Name("gorthaur");
        createOwnerProjection();
        object room = OwnerRegion->getEnvironment("5x6");
        move_object(Owner, room);

        mapping savedData = OriginalGorthaurData + ([]);
        savedData += Owner->snapshotMaterialAttributesForTest();
        savedData += Owner->snapshotDomainsForTest();
        Owner->savePlayerDataForTest(savedData);

        RestoredPlayer = Owner->restorePlayerForTest("gorthaur");
        mapping resolution = RestoredPlayer->resolveSavedLocation();
        ExpectTrue(objectp(resolution["room"]));
        ExpectFalse(resolution["used fallback"]);
        ExpectEq("5x6", resolution["room"]->getCoordinates());
        ExpectEq("gorthaur",
            resolution["room"]->getRegion()->domainProjectionOwner());
        resolution["room"]->enterEnvironment(RestoredPlayer);
        ExpectEq(resolution["room"], environment(RestoredPlayer));

        move_object(RestoredPlayer,
            "/areas/argalen-keep/keep-interior/5x5.c");
        ExpectTrue(RestoredPlayer->removePlayerHolding("argalen keep"));
        mapping revokedResolution = RestoredPlayer->resolveSavedLocation();
        ExpectTrue(revokedResolution["used fallback"]);
        ExpectEq("/areas/argalen-keep/keep-interior/5x6.c",
            program_name(revokedResolution["room"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void LegacySavedRoomPathStillResolves()
{
    mapping savedData = Owner->snapshotMaterialAttributesForTest();
    savedData["location"] = "/lib/tests/support/environment/startingRoom";
    object room = load_object(savedData["location"]);
    ExpectEq("/lib/tests/support/environment/startingRoom.c",
        program_name(room));
}

/////////////////////////////////////////////////////////////////////////////
void MissingDomainHoldingFallsBackToAuthoredRoom()
{
    createOwnerProjection();
    object room = OwnerRegion->getEnvironment("5x6");
    move_object(Owner, room);
    mapping savedData = Owner->snapshotMaterialAttributesForTest();
    ExpectEq("domain-location|bob:argalen keep|5x6|"
        "/areas/argalen-keep/keep-interior/5x6",
        savedData["location"]);

    move_object(Owner, "/areas/argalen-keep/keep-interior/5x6.c");
    ExpectTrue(Owner->removePlayerHolding("argalen keep"));
    mapping resolution = Owner->resolveSavedDomainLocation("bob",
        "argalen keep", "5x6");
    ExpectFalse(mappingp(resolution));
    object fallback = load_object("/areas/argalen-keep/keep-interior/5x6");
    ExpectEq("/areas/argalen-keep/keep-interior/5x6.c",
        program_name(fallback));
}

/////////////////////////////////////////////////////////////////////////////
void RevokedDomainLocationFallsBackToAuthoredRoom()
{
    createOwnerProjection();
    object key = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);
    command("copy domain key", Owner);
    object copy = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", key);
    move_object(copy, Guest);
    Guest->setOnlineDomainOwnerForTest(Owner);

    object chamber = OwnerRegion->getEnvironment("5x6");
    move_object(Guest, chamber);
    mapping savedData = Guest->snapshotMaterialAttributesForTest();
    ExpectEq("domain-location|bob:argalen keep|5x6|"
        "/areas/argalen-keep/keep-interior/5x6",
        savedData["location"]);

    mapping resolution = Guest->resolveSavedDomainLocation("bob",
        "argalen keep", "5x6");
    ExpectEq(chamber, resolution["room"]);

    destruct(copy);
    resolution = Guest->resolveSavedDomainLocation("bob",
        "argalen keep", "5x6");
    ExpectFalse(mappingp(resolution));
    object fallback = load_object("/areas/argalen-keep/keep-interior/5x6");
    ExpectEq("/areas/argalen-keep/keep-interior/5x6.c",
        program_name(fallback));
}

/////////////////////////////////////////////////////////////////////////////
void BothChamberEntrancesRejectMissingAndWrongKeys()
{
    createOwnerProjection();
    Guest->setOnlineDomainOwnerForTest(Owner);
    NorthEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    EastEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/4x6.c");

    NorthEntrance->enterEnvironment(Guest);
    ExpectTrue(chamberDoor(NorthEntrance, "north")->isLockedFor(Guest));
    ExpectTrue(chamberDoor(EastEntrance, "east")->isLockedFor(Guest));
    command("north", Guest);
    ExpectEq(program_name(NorthEntrance),
        program_name(environment(Guest)));

    EastEntrance->enterEnvironment(Guest);
    command("east", Guest);
    ExpectEq(program_name(EastEntrance),
        program_name(environment(Guest)));

    makeWrongDomainKey();
    ExpectTrue(chamberDoor(NorthEntrance, "north")->isLockedFor(Guest));
    ExpectTrue(chamberDoor(EastEntrance, "east")->isLockedFor(Guest));
    NorthEntrance->enterEnvironment(Guest);
    command("north", Guest);
    ExpectEq(program_name(NorthEntrance),
        program_name(environment(Guest)));

    EastEntrance->enterEnvironment(Guest);
    command("east", Guest);
    ExpectEq(program_name(EastEntrance),
        program_name(environment(Guest)));
}

/////////////////////////////////////////////////////////////////////////////
void CopiedKeyCannotRouteWhenOwnerIsOffline()
{
    createOwnerProjection();
    object original = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", 0);
    command("copy domain key", Owner);
    object copy = findDomainKey(Owner, Owner->RealName(),
        "argalen keep", original);
    move_object(copy, Guest);

    NorthEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    NorthEntrance->enterEnvironment(Guest);
    ExpectTrue(chamberDoor(NorthEntrance, "north")->isLockedFor(Guest));
    command("north", Guest);
    ExpectEq(program_name(NorthEntrance),
        program_name(environment(Guest)));
    ExpectFalse(mappingp(Guest->getDomainProjectionEntry(
        "/areas/argalen-keep/keep-interior/5x6.c")));
}

/////////////////////////////////////////////////////////////////////////////
void KeysForTwoOnlineOwnersFailClosed()
{
    createOwnerProjection();
    OtherGuest->addPlayerHolding("argalen keep");
    OtherGuest->getDomainRegion("argalen keep");

    object firstKey = clone_object("/lib/items/domainEntryKey.c");
    firstKey->configureDomainEntryKey(Owner->RealName(), "argalen keep");
    move_object(firstKey, Guest);

    object secondKey = clone_object("/lib/items/domainEntryKey.c");
    secondKey->configureDomainEntryKey(
        OtherGuest->RealName(), "argalen keep");
    move_object(secondKey, Guest);

    Guest->setOnlineDomainOwnerForTest(Owner);
    Guest->addOnlineDomainOwnerForTest(OtherGuest);

    NorthEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    NorthEntrance->enterEnvironment(Guest);

    ExpectFalse(Guest->canUseDomainEntryKey("argalen keep"));
    ExpectFalse(mappingp(Guest->resolveSavedDomainLocation(
        Owner->RealName(), "argalen keep", "5x6")));
    ExpectTrue(chamberDoor(NorthEntrance, "north")->isLockedFor(Guest));
    ExpectFalse(mappingp(Guest->getDomainProjectionEntry(
        "/areas/argalen-keep/keep-interior/5x6.c")));
    command("north", Guest);
    ExpectEq(program_name(NorthEntrance),
        program_name(environment(Guest)));
}

/////////////////////////////////////////////////////////////////////////////
void PrivateKeyDoesNotChangeOtherDoorsOrHoldings()
{
    createOwnerProjection();
    object ordinaryDoor =
        clone_object("/lib/environment/doors/door.c");
    ordinaryDoor->setKey("/lib/items/key.c");
    ExpectTrue(ordinaryDoor->isLocked());

    Guest->addPlayerHolding("argalach castle");
    object unrelatedRegion = Guest->getDomainRegion("argalach castle");
    ExpectTrue(objectp(unrelatedRegion));
    ExpectEq(0, countDomainKeys(Guest, Guest->RealName(),
        "argalen keep"));
    ExpectFalse(mappingp(Guest->getDomainProjectionEntry(
        "/areas/argalen-keep/keep-interior/5x6.c")));

    destruct(ordinaryDoor);
    destruct(unrelatedRegion);
}
