//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/commands/baseCommand.c";

/////////////////////////////////////////////////////////////////////////////
public nomask void SetupCommand()
{
    CommandType = "Interactions";
    addCommandTemplate("weather");
}

/////////////////////////////////////////////////////////////////////////////
public nomask int execute(string command, object initiator)
{
    int ret = 0;

    if (canExecuteCommand(command))
    {
        ret = 1;
        object room = environment(initiator);
        object weatherService = getService("weather");

        if (room && weatherService)
        {
            tell_object(initiator, weatherService->weatherReport(room));
        }
        else
        {
            tell_object(initiator, "You cannot determine the weather here.\n");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string synopsis(string displayCommand, string colorConfiguration)
{
    return "Report the visible weather and atmospheric conditions";
}

/////////////////////////////////////////////////////////////////////////////
protected string description(string displayCommand, string colorConfiguration)
{
    return format("The weather command reports the current local conditions "
        "when the area has configured weather and the sky is observable.",
        78);
}
