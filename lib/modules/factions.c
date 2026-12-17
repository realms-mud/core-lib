//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/core/organizations.c";
#include "/lib/modules/secure/factions.h"

/////////////////////////////////////////////////////////////////////////////
private void recordFactionObservation(string type, string faction,
    string previousDisposition)
{
    if (function_exists("recordsObservations", this_object()) &&
        this_object()->recordsObservations())
    {
        this_object()->recordObservation(([
            "type": type,
            "subject": faction,
            "context": ([
                "previous disposition": previousDisposition,
                "disposition": factions[faction]["disposition"],
                "reputation": factions[faction]["reputation"]
            ])
        ]));
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int memberOfFaction(string faction)
{
    return (member(factions, faction) &&
        (member(memberOfFactions, faction) > -1));
}

/////////////////////////////////////////////////////////////////////////////
public nomask string *Factions()
{
    return memberOfFactions + ({ });
}

/////////////////////////////////////////////////////////////////////////////
private nomask int dispositionTime()
{
    return getModule("materialAttributes") ?
        getModule("materialAttributes")->Age() : time();
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isValidFaction(string faction)
{
    object Service = getService("factions");
    return Service && Service->isValidFaction(faction);
}

/////////////////////////////////////////////////////////////////////////////
private nomask varargs int isKnownFaction(string faction, int whenNotMember)
{
    int ret = 0;
    if(isValidFaction(faction))
    {
        if (!member(factions, faction))
        {
            factions[faction] = ([
                "disposition": "neutral",
                "reputation": 0,
                "last interaction": dispositionTime(),
                "last interaction reputation": 0,
                "number of interactions": 0,
                "disposition time": dispositionTime()
            ]);
            ret = whenNotMember;
        }
        else
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string factionDispositionToward(string faction)
{
    string ret = "invalid";

    if(isKnownFaction(faction, 1))
    {
        ret = factions[faction]["disposition"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int factionReputationToward(string faction)
{
    int ret = 0;

    if (isKnownFaction(faction))
    {
        ret = factions[faction]["reputation"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping snapshotFactionStateForTravel(string faction)
{
    mapping ret = ([]);

    if (program_name(previous_object()) ==
        "/lib/services/travelService.c" && isValidFaction(faction))
    {
        ret = ([ "exists": member(factions, faction) ]);
        if (member(factions, faction))
        {
            ret["state"] = factions[faction] + ([]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int restoreFactionStateForTravel(string faction,
    mapping snapshot)
{
    int ret = 0;

    if (program_name(previous_object()) ==
        "/lib/services/travelService.c" && isValidFaction(faction) &&
        mappingp(snapshot) && intp(snapshot["exists"]))
    {
        if (snapshot["exists"] && mappingp(snapshot["state"]))
        {
            factions[faction] = snapshot["state"] + ([]);
            ret = 1;
        }
        else if (!snapshot["exists"])
        {
            m_delete(factions, faction);
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int joinFaction(string faction)
{
    int ret = 0;
    object Service = getService("factions");

    if (Service && isValidFaction(faction) &&
        (member(memberOfFactions, faction) < 0) &&
        Service->canJoinFaction(faction, this_object()))
    {
        ret = 1;
        int reputation = 0;
        int interactions = 0;
        string previousDisposition = member(factions, faction) ?
            factions[faction]["disposition"] : 0;

        if (member(factions, faction))
        {
            reputation = factions[faction]["reputation"];
            interactions = factions[faction]["number of interactions"];
        }

        factions[faction] = ([
            "disposition": "ally",
            "reputation": reputation,
            "last interaction": dispositionTime(),
            "last interaction reputation": reputation,
            "number of interactions": interactions + 1,
            "disposition time": dispositionTime()
        ]);

        memberOfFactions += ({ faction });
        recordFactionObservation("faction.joined", faction,
            previousDisposition);
        if (previousDisposition != factions[faction]["disposition"])
        {
            recordFactionObservation("faction.dispositionChanged", faction,
                previousDisposition);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int leaveFaction(string faction)
{
    int ret = 0;
    object Service = getService("factions");

    if (Service && isValidFaction(faction) &&
        Service->canLeaveFaction(faction, this_object()) &&
        memberOfFaction(faction))
    {
        ret = 1;
        int reputation = factions[faction]["reputation"];
        int interactions = factions[faction]["number of interactions"];
        string previousDisposition = factions[faction]["disposition"];

        factions[faction] = ([
            "disposition": "betrayed",
            "reputation": reputation - 1000,
            "number of interactions": interactions + 1,
            "last interaction": dispositionTime(),
            "last interaction reputation": reputation - 1000,
            "disposition time": dispositionTime()
        ]);

        memberOfFactions -= ({ faction });
        if (reputation != factions[faction]["reputation"] &&
            function_exists("recordsObservations", this_object()) &&
            this_object()->recordsObservations())
        {
            this_object()->recordObservation(([
                "type": "faction.reputationChanged",
                "subject": faction,
                "context": ([
                    "previous reputation": reputation,
                    "reputation": factions[faction]["reputation"]
                ])
            ]));
        }
        recordFactionObservation("faction.left", faction,
            previousDisposition);
        if (previousDisposition != factions[faction]["disposition"])
        {
            recordFactionObservation("faction.dispositionChanged", faction,
                previousDisposition);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask varargs void checkForDispositionChange(string faction, int killedMember)
{
    float reputationTrend = (to_float(factions[faction]["reputation"]) - 
        to_float(factions[faction]["last interaction reputation"])) /
        to_float(factions[faction]["number of interactions"]);
    
    // if there's a general trend toward positive or negative
    // after 8 hours in a disposition OR there is a very large single
    // event, change it.
    if (((factions[faction]["last interaction"] >
        (factions[faction]["disposition time"] + 28800)) &&
        (abs(reputationTrend) > 1.25)) || (abs(reputationTrend) > 25.25))
    {
        string newDisposition = getService("factions")->getDisposition(
                factions[faction]["disposition"], reputationTrend);

        factions[faction] = ([
            "disposition": newDisposition,
            "reputation": 0,
            "number of interactions": 1,
            "last interaction": dispositionTime(),
            "disposition time": dispositionTime()
        ]);
    }
    else if (killedMember)
    {
        factions[faction] = ([
            "disposition":getService("factions")->dispositionFromMurder(faction,
                factions[faction]["disposition"]),
            "reputation": factions[faction]["reputation"],
            "number of interactions": 1,
            "last interaction": dispositionTime(),
            "disposition time": dispositionTime()
        ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs void updateFactionDisposition(string faction,
    int reputation, int killedMember, object witness)
{
    if (isValidFaction(faction))
    {
        int previousReputation = member(factions, faction) ?
            factions[faction]["reputation"] : 0;
        string previousDisposition = member(factions, faction) ?
            factions[faction]["disposition"] : "neutral";
        if (!member(factions, faction))
        {
            factions[faction] = ([
                "disposition": "neutral",
                "reputation" : reputation,
                "number of interactions" : 1,
                "last interaction" : dispositionTime(),
                "disposition time" : dispositionTime()
            ]);
        }
        else
        {
            factions[faction]["reputation"] += reputation;
            factions[faction]["number of interactions"] += 1;
            factions[faction]["last interaction"] = dispositionTime();
        }
        checkForDispositionChange(faction, killedMember);

        factions[faction]["last interaction reputation"] =
            factions[faction]["reputation"];
        if (previousReputation != factions[faction]["reputation"] &&
            function_exists("recordsObservations", this_object()) &&
            this_object()->recordsObservations())
        {
            this_object()->recordObservation(([
                "type": "faction.reputationChanged",
                "subject": faction,
                "context": ([
                    "previous reputation": previousReputation,
                    "reputation": factions[faction]["reputation"]
                ])
            ]));
        }
        if (previousDisposition != factions[faction]["disposition"])
        {
            recordFactionObservation("faction.dispositionChanged", faction,
                previousDisposition);
        }
        if (objectp(witness) && witness != this_object() &&
            previousReputation != factions[faction]["reputation"] &&
            function_exists("relationshipInteraction", witness))
        {
            witness->relationshipInteraction(this_object(),
                (reputation > 0 ? "faction.helped:" : "faction.harmed:") +
                    faction, ([ "faction":faction, "reputation":reputation ]));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void toggleUnsafeFactionInteractions()
{

}

/////////////////////////////////////////////////////////////////////////////
public nomask int unsafeFactionInteractions()
{
    return 0;
}
