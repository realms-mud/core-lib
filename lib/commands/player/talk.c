//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/commands/baseCommand.c";
#include "/lib/include/settings.h"

/////////////////////////////////////////////////////////////////////////////
public nomask void SetupCommand()
{
    CommandType = "Social";
    addCommandTemplate("talk to [##Target##]");
    addCommandTemplate("talk [##Target##]");
    addCommandTemplate("repeat [##Target##]");
}

/////////////////////////////////////////////////////////////////////////////
private void openDomainManagement(object initiator, string location)
{
    object selector =
        clone_object("/lib/modules/domains/seneschalSelector.c");
    selector->setLocation(location);
    move_object(selector, initiator);
    selector->registerEvent(this_object());
    selector->initiateSelector(initiator);
}

/////////////////////////////////////////////////////////////////////////////
private void openDomainStorehouse(object initiator, string location)
{
    object selector =
        clone_object("/lib/modules/domains/domainStorehouseSelector.c");
    selector->setLocation(location);
    move_object(selector, initiator);
    selector->registerEvent(this_object());
    selector->initiateSelector(initiator);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isCurrentStorehouseClerkProjection(object target,
    object initiator)
{
    int ret = 0;
    object room = objectp(initiator) ? environment(initiator) : 0;
    object region = objectp(room) && function_exists("getRegion", room) ?
        room->getRegion() : 0;
    object domainService = getService("domain");
    string location = objectp(target) && function_exists("query", target) ?
        target->query("domain station projection location") : 0;
    string reference = objectp(target) && function_exists("query", target) ?
        target->query("domain station projection") : 0;

    if (objectp(target) && objectp(initiator) && objectp(region) &&
        objectp(domainService) && environment(target) == room &&
        target->query("domain station projection interaction") ==
            "domain storehouse clerk" &&
        stringp(location) && stringp(reference) &&
        function_exists("domainLocation", region) &&
        function_exists("domainProjectionOwner", region) &&
        function_exists("RealName", initiator) &&
        function_exists("getPlayerHoldingLocations", initiator))
    {
        string ownerName = region->domainProjectionOwner();
        ret = region->domainLocation() == location &&
            stringp(ownerName) &&
            lower_case(ownerName) == lower_case(initiator->RealName()) &&
            member(initiator->getPlayerHoldingLocations(), location) >= 0;

        if (ret)
        {
            mapping *projections =
                domainService->getDomainStationProjectionsForPlayer(
                    initiator, location, room->getCoordinates());
            ret = 0;
            foreach (mapping projection in projections)
            {
                if (projection["reference"] == reference &&
                    projection["interaction"] ==
                        "domain storehouse clerk" &&
                    projection["roster id"] ==
                        target->query("domain storehouse clerk roster id"))
                {
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorAborted(object caller)
{
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
public nomask int execute(string command, object initiator)
{
    int ret = 0;

    if (canExecuteCommand(command))
    {
        object target = getTarget(initiator, command);
        int openedDomainManagement = target &&
            function_exists("isRealizationOfSeneschal", target) &&
            target->isRealizationOfSeneschal() &&
            target->leaderName() == initiator->RealName() &&
            stringp(target->location()) &&
            initiator->getDomainType(target->location()) &&
            environment(target) == environment(initiator);

        int isStorehouseClerk = target &&
            function_exists("query", target) &&
            target->query("domain station projection interaction") ==
                "domain storehouse clerk";

        if (isStorehouseClerk &&
            isCurrentStorehouseClerkProjection(target, initiator))
        {
            openDomainStorehouse(initiator,
                target->query("domain station projection location"));
            ret = 1;
        }
        else if (isStorehouseClerk)
        {
            notify_fail("The storehouse clerk is no longer available.\n");
        }
        else if (openedDomainManagement)
        {
            openDomainManagement(initiator, target->location());
            ret = 1;
        }
        else if (target && target->canConverse(initiator))
        {
            ret = target->beginConversation(initiator);
            if (!ret)
            {
                notify_fail(sprintf("%s has nothing to say at the moment.\n",
                    target->Name()));
            }
        }
        else
        {
            object *others = filter(all_inventory(environment(initiator)),
                (: $1->canConverse($2) :), initiator);


            if (sizeof(others))
            {
                ret = others[0]->beginConversation(initiator);
                if (!ret)
                {
                    notify_fail(sprintf("%s has nothing to say at the moment.\n",
                        others[0]->Name()));
                }
            }
            else
            {
                notify_fail("Nobody has anything to say at the moment.\n");
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string synopsis(string displayCommand, string colorConfiguration)
{
    return "Initiate a conversation with an NPC.";
}

/////////////////////////////////////////////////////////////////////////////
protected string description(string displayCommand, string colorConfiguration)
{
    return format("Talk initiates a conversation with an NPC provided that "
        "the NPC has something they wish to discuss.", 78);
}

/////////////////////////////////////////////////////////////////////////////
protected string notes(string displayCommand, string colorConfiguration)
{
    return "See also: say";
}
