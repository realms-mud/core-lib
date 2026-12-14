//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_VEHICLE_COMPONENT_WORK_PER_OWNER 16

/////////////////////////////////////////////////////////////////////////////
private nomask int validOfflineVehicleComponent(object vehicle,
    string slot, string componentName)
{
    int ret = 0;
    object vehicleService = getService("vehicle");
    mapping blueprint = vehicle->getBlueprint();
    mapping slots = mappingp(blueprint) &&
        mappingp(blueprint["slots"]) ? blueprint["slots"] : ([]);
    mapping component = vehicleService->queryComponent(componentName);

    if (member(slots, slot) && mappingp(component) &&
        sizeof(component) && component["class"] == slots[slot] &&
        member(vehicleService->queryValidComponentsForVehicle(
            vehicle->query("vehicle type")), componentName) >= 0)
    {
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping processOfflineVehicleComponentRecord(
    mapping record, int now, int limit)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    object vehicle = 0;
    mixed errors = 0;
    int changed = 0;

    if (!mappingp(record) || !stringp(record["item data"]) ||
        !intp(record["current structure"]))
    {
        errors = "Invalid saved vehicle record.";
    }
    else
    {
        errors = catch(vehicle =
            clone_object("/lib/items/vehicle.c"); nolog);
        if (!errors && !objectp(vehicle))
        {
            errors = "Could not create vehicle for recovery.";
        }
        if (!errors && objectp(vehicle))
        {
            errors = catch(vehicle->set("all", record["item data"]);
                nolog);
        }
        if (errors)
        {
            if (objectp(vehicle))
            {
                destruct(vehicle);
                vehicle = 0;
            }
        }
        if (!errors && objectp(vehicle))
        {
            mapping pending = ([]);
            errors = catch(pending =
                vehicle->query("pending construction"); nolog);
            if (mappingp(pending))
            {
                int dueWork = 0;
                foreach (string slot, mixed work in pending)
                {
                    if (mappingp(work) &&
                        intp(work["construction completion"]) &&
                        work["construction completion"] <= now)
                    {
                        dueWork++;
                    }
                }
                string *slots = sort_array(m_indices(pending),
                    (: $1 > $2 :));
                if (dueWork &&
                    (record["current structure"] < 0 ||
                        record["current structure"] >
                            vehicle->getMaxStructure()))
                {
                    errors = "Invalid saved vehicle condition.";
                }
                else if (dueWork)
                {
                    errors = catch(vehicle->set("current structure",
                        record["current structure"]); nolog);
                }
                foreach (string slot in slots)
                {
                    mapping work = pending[slot];
                    if (!errors && ret["processed"] < limit &&
                        mappingp(work) &&
                        intp(work["construction completion"]) &&
                        work["construction completion"] <= now)
                    {
                        if (!stringp(work["component"]) ||
                            !validOfflineVehicleComponent(vehicle, slot,
                                work["component"]))
                        {
                            errors = sprintf("Invalid pending vehicle "
                                "component in slot %s.", slot);
                        }
                        else
                        {
                            int installed = 0;
                            errors = catch(installed =
                                vehicle->installComponent(slot,
                                    work["component"]); nolog);
                            if (!errors && !installed)
                            {
                                errors = sprintf("Could not install "
                                    "pending vehicle component in slot "
                                    "%s.", slot);
                            }
                            if (!errors &&
                                mappingp(work["materials"]) &&
                                sizeof(work["materials"]))
                            {
                                errors = catch(
                                    vehicle->setComponentMaterials(slot,
                                        work["materials"]); nolog);
                            }
                            if (!errors)
                            {
                                m_delete(pending, slot);
                                changed = 1;
                                ret["processed"]++;
                            }
                        }
                    }
                }
                if (!errors && changed)
                {
                    errors = catch(vehicle->set("pending construction",
                        pending); nolog);
                    if (!errors)
                    {
                        errors = catch(record["item data"] =
                            vehicle->query("all"); nolog);
                    }
                }
            }
        }
    }

    if (errors)
    {
        ret["success"] = 0;
        ret["processed"] = 0;
        ret["error"] = sprintf("Could not stage vehicle component "
            "recovery: %O", errors);
    }
    if (objectp(vehicle))
    {
        destruct(vehicle);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping processOfflineVehicleComponents(mapping trader,
    int now)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    mixed *vehicles = mappingp(trader) && pointerp(trader["vehicles"]) ?
        trader["vehicles"] : ({});

    foreach (mapping record in vehicles)
    {
        if (!sizeof(ret["error"]) &&
            ret["processed"] < MAX_VEHICLE_COMPONENT_WORK_PER_OWNER)
        {
            mapping result = processOfflineVehicleComponentRecord(record,
                now, MAX_VEHICLE_COMPONENT_WORK_PER_OWNER -
                    ret["processed"]);
            if (result["success"])
            {
                ret["processed"] += result["processed"];
            }
            else
            {
                ret["success"] = 0;
                ret["error"] = result["error"];
            }
        }
    }
    return ret;
}
