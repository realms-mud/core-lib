//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Owner;
object Guest;
object OtherGuest;
object OwnerRegion;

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
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Owner))
    {
        destruct(Owner);
    }
    if (objectp(Guest))
    {
        destruct(Guest);
    }
    if (objectp(OtherGuest))
    {
        destruct(OtherGuest);
    }
    if (objectp(OwnerRegion))
    {
        destruct(OwnerRegion);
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
    ret->configureDomainEntryKey("nobody", "argalach castle");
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
        ret = room->getEnvironmentalElement("door");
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
    object entrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    object authoredDoor = chamberDoor(entrance, "north");
    chamber->setupStateMachine(Owner->RealName(), Owner);
    chamberStateMachine = chamber->stateMachine();
    string ownerState = chamber->currentState();

    entrance->enterEnvironment(Guest);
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
    object entrance = clone_object(
        "/areas/argalen-keep/keep-interior/4x6.c");
    entrance->enterEnvironment(OtherGuest);
    command("east", OtherGuest);

    ExpectEq(chamber, environment(OtherGuest));
}

/////////////////////////////////////////////////////////////////////////////
void BothChamberEntrancesRejectMissingAndWrongKeys()
{
    createOwnerProjection();
    Guest->setOnlineDomainOwnerForTest(Owner);
    object northEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    object eastEntrance = clone_object(
        "/areas/argalen-keep/keep-interior/4x6.c");

    ExpectTrue(chamberDoor(northEntrance, "north")->isLockedFor(Guest));
    ExpectTrue(chamberDoor(eastEntrance, "east")->isLockedFor(Guest));

    makeWrongDomainKey();
    ExpectTrue(chamberDoor(northEntrance, "north")->isLockedFor(Guest));
    ExpectTrue(chamberDoor(eastEntrance, "east")->isLockedFor(Guest));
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

    object entrance = clone_object(
        "/areas/argalen-keep/keep-interior/5x5.c");
    ExpectTrue(chamberDoor(entrance, "north")->isLockedFor(Guest));
    ExpectFalse(mappingp(Guest->getDomainProjectionEntry(
        "/areas/argalen-keep/keep-interior/5x6.c")));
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
