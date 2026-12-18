//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/commands/baseCommand.c";

/////////////////////////////////////////////////////////////////////////////
public nomask void SetupCommand()
{
    CommandType = "General";
    addCommandTemplate("copy domain key");
}

/////////////////////////////////////////////////////////////////////////////
public nomask int execute(string command, object initiator)
{
    int ret = 0;
    if (canExecuteCommand(command))
    {
        ret = 1;
        object key = 0;
        string ownerName = initiator->RealName();
        foreach (object item in deep_inventory(initiator))
        {
            if (objectp(item) &&
                member(inherit_list(item),
                    "/lib/items/domainEntryKey.c") >= 0 &&
                item->domainEntryKeyOwner() == ownerName &&
                item->domainEntryKeyHolding() == "argalen keep")
            {
                key = item;
                break;
            }
        }

        if (objectp(key))
        {
            object copy = clone_object("/lib/items/domainEntryKey.c");
            copy->configureDomainEntryKey(
                key->domainEntryKeyOwner(),
                key->domainEntryKeyHolding());
            move_object(copy, initiator);
            tell_object(initiator, "You make a copy of your domain key.\n");
        }
        else
        {
            tell_object(initiator,
                "You do not own an Argalen Keep domain key to copy.\n");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string synopsis(string displayCommand, string colorConfiguration)
{
    return "Make a free copy of your Argalen Keep domain key";
}

/////////////////////////////////////////////////////////////////////////////
protected string description(string displayCommand, string colorConfiguration)
{
    return format("Owners of the Argalen Keep domain can make a free copy "
        "of their bound entry key.", 78);
}

/////////////////////////////////////////////////////////////////////////////
protected string notes(string displayCommand, string colorConfiguration)
{
    return "The key remains bound to its owner's Argalen Keep domain.";
}
