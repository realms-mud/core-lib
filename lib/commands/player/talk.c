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

        if (openedDomainManagement)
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
