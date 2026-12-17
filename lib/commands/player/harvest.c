//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/commands/baseCommand.c";

/////////////////////////////////////////////////////////////////////////////
public nomask void SetupCommand()
{
    CommandType = "General";
    addCommandTemplate("harvest tag .*");
    addCommandTemplate("harvest [-s(tatus|)] [.*]");
}

/////////////////////////////////////////////////////////////////////////////
public nomask int execute(string command, object initiator)
{
    int ret = 0;

    if (canExecuteCommand(command))
    {
        int tagging = sizeof(regexp(({ command }),
            "^harvest tag .+ for .+$")) > 0;
        int tagCommand = sizeof(regexp(({ command }),
            "^harvest tag .*$")) > 0;
        if (tagCommand && !tagging)
        {
            tell_object(initiator, "Use: harvest tag <resource> for "
                "<owned holding>\n");
            ret = 1;
        }
        else if (tagging)
        {
            string resource = regreplace(command,
                "^harvest tag (.+) for (.+)$", "\\1", 1);
            string holding = regreplace(command,
                "^harvest tag (.+) for (.+)$", "\\2", 1);
            object location = environment(initiator);
            mapping site = objectp(location) &&
                function_exists("getCapturableHarvestSite", location) ?
                location->getCapturableHarvestSite(resource) : 0;
            object domainService = getService("domain");
            string *holdings = function_exists(
                "getPlayerHoldingLocations", initiator) ?
                initiator->getPlayerHoldingLocations() : ({});

            if (!mappingp(site))
            {
                tell_object(initiator, "That resource is not a capture-enabled "
                    "site in a stable authored region.\n");
            }
            else if (!objectp(domainService) ||
                !domainService->canCaptureResourceSite(initiator))
            {
                tell_object(initiator, "You need Basic Holdings research to "
                    "claim and manage a resource site.\n");
            }
            else if (member(holdings, holding) < 0 ||
                !domainService->claimResourceSite(
                    initiator->getDomainHoldingsForService(), initiator,
                    holding, site))
            {
                tell_object(initiator, "The site could not be claimed for "
                    "that owned holding. It may already belong to another "
                    "owner or the claim could not be saved.\n");
            }
            else
            {
                tell_object(initiator, sprintf("You tag the %s site for %s. "
                    "Manual harvesting is now closed; staff it from the "
                    "holding's task menu.\n", resource, holding));
                catch(initiator->notifyCustomEvent(
                    "onResourceSiteCaptured"); nolog);
            }
            ret = 1;
        }
        else
        {
            string resource = 0;
            int showStatus = 0;
            if (sizeof(regexp(({ command }), "^harvest (-s(tatus|))")) ||
                (command == "harvest"))
            {
                resource = (command == "harvest") ? 0 :
                    regreplace(command, "harvest (-s(tatus|)) (.*)",
                        "\\3", 1);

                showStatus = 1;
            }
            else
            {
                resource = regreplace(command, "harvest (.*)", "\\1", 1);
            }
            object location = environment(initiator);

            if (showStatus)
            {
                ret = 1;
                tell_object(initiator, location->harvestStatistics(
                    initiator, resource));
            }
            else
            {
                mapping site = location->getCapturableHarvestSite(resource);
                object service = getService("domain");
                int captured = mappingp(site) &&
                    objectp(service) &&
                    service->isResourceSiteClaimed(initiator,
                        site["site identity"]);
                object element = captured ? 0 :
                    location->harvestResource(resource, initiator);
                if (element)
                {
                    string message;
                    if (initiator->canCarry(element))
                    {
                        move_object(element, initiator);
                        initiator->notifyCustomEvent("onResourceHarvested",
                            element);
                        message = sprintf("##InitiatorName## "
                            "##Infinitive::harvest## some %s.", resource);
                    }
                    else
                    {
                        move_object(element, environment(initiator));
                        message = sprintf("##InitiatorName## "
                            "##Infinitive::harvest## some %s and sets it "
                            "on the ground.", resource);
                    }
                    displayMessage(message, initiator);
                }
                else if (captured)
                {
                    tell_object(initiator, "This site is tagged for crew "
                        "production; manual harvesting is disabled.\n");
                }
                else
                {
                    tell_object(initiator, sprintf(
                        "You cannot harvest %s.\n", resource));
                }
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string synopsis(string displayCommand, string colorConfiguration)
{
    return "";
}

/////////////////////////////////////////////////////////////////////////////
protected string description(string displayCommand, string colorConfiguration)
{
    return "";
}

/////////////////////////////////////////////////////////////////////////////
protected string notes(string displayCommand, string colorConfiguration)
{
    return "";
}
