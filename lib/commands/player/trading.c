//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/commands/baseCommand.c";

/////////////////////////////////////////////////////////////////////////////
private void openTradingSelector(object initiator)
{
    object selector =
        clone_object("/lib/modules/domains/trading/selectors/tradingSelector.c");

    move_object(selector, initiator);
    selector->registerEvent(this_object());
    selector->initiateSelector(initiator);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void SetupCommand()
{
    CommandType = "Player R&D";
    addCommandTemplate("trading");
    addCommandTemplate("trade");
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    object initiator = 0;
    int startTradingMenu = 0;

    if (objectp(caller) && function_exists("choiceWasMade", caller))
    {
        startTradingMenu = caller->choiceWasMade();
        initiator = environment(caller);
    }

    caller->cleanUp();

    if (startTradingMenu && objectp(initiator))
    {
        openTradingSelector(initiator);
    }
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
        if (getService("trading")->requiresStartingChoice(initiator))
        {
            object selector = clone_object(
                "/lib/modules/domains/trading/selectors/startingChoiceSelector.c");
            move_object(selector, initiator);
            selector->registerEvent(this_object());
            selector->initiateSelector(initiator);
        }
        else
        {
            openTradingSelector(initiator);
        }
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string synopsis(string displayCommand, string colorConfiguration)
{
    return "Enter the trading subsystem menu";
}

/////////////////////////////////////////////////////////////////////////////
protected string description(string displayCommand, string colorConfiguration)
{
    return format("The trading command is used to buy and sell goods, manage "
        "warehouses, travel between ports, and conduct merchant business. A menu is "
        "displayed through which the player can navigate to perform "
        "any trading activity - so long as they have the funds and "
        "meet the requirements.", 78);
}

/////////////////////////////////////////////////////////////////////////////
protected string notes(string displayCommand, string colorConfiguration)
{
    return "See also: research, guilds";
}
