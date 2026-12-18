//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/environment/modules/environment/core.c";

protected object StateMachineService = getService("stateMachine");

private string State = "default";
protected nosave object StateMachine = 0;
protected nosave string StateMachinePath = 0;

/////////////////////////////////////////////////////////////////////////////
public nomask varargs string currentState(string newState)
{
    if (newState && stringp(newState))
    {
        State = newState;
    }
    return State;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void pruneStateObjects()
{
    if (member(environmentalElements["objects"], currentState()) &&
        sizeof(environmentalElements["objects"][currentState()]))
    {
        foreach(string stateObjectBlueprint in 
            environmentalElements["objects"][currentState()])
        {
            object stateObject = present_clone(stateObjectBlueprint);
            if (stateObject)
            {
                if (StateMachine)
                {
                    StateMachine->unregisterStateActor(stateObject);
                }

                object *stateObjectItems = deep_inventory(stateObject);
                if (sizeof(stateObjectItems))
                {
                    foreach(object item in stateObjectItems)
                    {
                        destruct(item);
                    }
                }
                destruct(stateObject);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void createStateObjects()
{
    string *stateObjects = ({});
    if ((currentState() != "default") &&
        member(environmentalElements["objects"], currentState()) && 
        sizeof(environmentalElements["objects"][currentState()]))
    {
        stateObjects += environmentalElements["objects"][currentState()];
    }
    if ((currentState() != "default") &&
        member(environmentalElements["persistent objects"], currentState()) && 
        sizeof(environmentalElements["persistent objects"][currentState()]))
    {
        stateObjects += environmentalElements["persistent objects"][currentState()];
    }
    if (member(environmentalElements["objects"], "default") && 
        sizeof(environmentalElements["objects"]["default"]))
    {
        stateObjects += environmentalElements["objects"]["default"];
    }
    if (member(environmentalElements["persistent objects"], "default") && 
        sizeof(environmentalElements["persistent objects"]["default"]))
    {
        stateObjects += environmentalElements["persistent objects"]["default"];
    }

    if (pointerp(stateObjects) && sizeof(stateObjects))
    {
        stateObjects = filter(m_indices(mkmapping(stateObjects)),
            (: return !present_clone($1); :));

        foreach(string stateObjectBlueprint in stateObjects)
        {
            object stateObject = clone_object(stateObjectBlueprint);
            if (StateMachine)
            {
                StateMachine->registerStateActor(stateObject);
            }

            object location = this_object();

            if (member(environmentalElements, "clone owner") &&
                member(instances, environmentalElements["clone owner"]))
            {
                location = instances[environmentalElements["clone owner"]];
            }
            move_object(stateObject, location);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onStateChanged(object caller, string newState)
{
    if (caller == StateMachine && newState != currentState())
    {
        pruneStateObjects();
        currentState(newState);
        init();
        createStateObjects();
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string stateMachinePath()
{
    return StateMachinePath;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object stateMachine()
{
    return StateMachine;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs void setupStateMachine(string owner, object actor)
{
    int mayChangeState = 1;
    if (function_exists("isDomainEnvironment", this_object()) &&
        this_object()->isDomainEnvironment() &&
        function_exists("domainProjectionOwner", this_object()) &&
        objectp(actor) && function_exists("RealName", actor) &&
        actor->RealName() != this_object()->domainProjectionOwner())
    {
        mayChangeState = 0;
    }

    if (mayChangeState)
    {
        object newSM = StateMachineService->getStateMachine(
            StateMachinePath, owner);

        if (objectp(newSM))
        {
            if (newSM != StateMachine)
            {
                if (StateMachine)
                {
                    StateMachine->unregisterStateActor(this_object());
                }
                StateMachine = newSM;
                StateMachine->registerStateActor(this_object());
            }

            pruneStateObjects();
            string state = StateMachine->getCurrentState(actor);
            if (!state)
            {
                state = StateMachine->getCurrentState();
            }

            if (state != StateMachine->getCurrentState())
            {
                StateMachine->syncState(state);
            }
            currentState(state);
            createStateObjects();
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs void setStateMachine(string machinePath,
    int useSingleStateMachine)
{
    StateMachinePath = machinePath;

    if (useSingleStateMachine)
    {
        setupStateMachine();
    }
}
