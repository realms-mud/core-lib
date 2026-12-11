//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask mapping componentMaterialRequirements(mapping component)
{
    mapping ret = ([ "materials": ([]), "require all": 0 ]);
    if (member(component, "construction") &&
        mappingp(component["construction"]) &&
        member(component["construction"], "materials"))
    {
        ret["materials"] = component["construction"]["materials"];
        ret["require all"] = 1;
    }
    else if (member(component, "crafting materials"))
    {
        ret["materials"] = component["crafting materials"];
    }
    if (!mappingp(ret["materials"]))
    {
        ret["materials"] = ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validSelectedConstructionMaterial(object user,
    string section, string material, mapping requirements)
{
    int ret = 0;
    if (member(requirements, section) && stringp(material))
    {
        mapping materialData = getService("materials")->
            getMaterialData(material);
        mixed allowed = requirements[section];
        string *types = mappingp(allowed) ? m_indices(allowed) :
            (intp(allowed) ? ({ section }) : ({}));
        ret = mappingp(materialData) && sizeof(materialData) &&
            member(materialData, "class") &&
            member(types, materialData["class"]) >= 0 &&
            (!member(materialData, "prerequisites") ||
                checkPrerequisites(user, materialData["prerequisites"]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int allRequiredMaterialsSelected(mapping requirements,
    mapping selectedMaterials)
{
    int ret = 1;
    foreach (string section in m_indices(requirements))
    {
        if (!member(selectedMaterials, section))
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validateComponentMaterials(object user,
    mapping component, mapping selectedMaterials)
{
    mapping materialData = componentMaterialRequirements(component);
    mapping requirements = materialData["materials"];
    int ret = mappingp(selectedMaterials);
    if (ret)
    {
        foreach (string section in m_indices(selectedMaterials))
        {
            if (!validSelectedConstructionMaterial(user, section,
                selectedMaterials[section], requirements))
            {
                ret = 0;
            }
        }
        if (materialData["require all"])
        {
            ret &&= allRequiredMaterialsSelected(requirements,
                selectedMaterials);
        }
        else if (sizeof(selectedMaterials) &&
            sizeof(selectedMaterials) != sizeof(requirements))
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping vehicleMaterialRequirements(mapping component,
    mapping selectedMaterials)
{
    mapping ret = ([]);
    if (mappingp(component) && mappingp(selectedMaterials) &&
        mappingp(component["crafting materials"]))
    {
        foreach (string section, int quantity
            in component["crafting materials"])
        {
            if (quantity > 0 && stringp(selectedMaterials[section]))
            {
                string material = selectedMaterials[section];
                ret[material] = member(ret, material) ?
                    ret[material] + quantity : quantity;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping availableVehicleMaterials(object user)
{
    mapping ret = ([]);
    object *inventory = filter(deep_inventory(user),
        (: objectp($1) &&
            member(inherit_list($1), "/lib/items/material.c") > -1 :));
    foreach (object item in inventory)
    {
        string material = item->query("blueprint");
        int quantity = item->query("quantity");
        if (stringp(material) && intp(quantity) && quantity > 0)
        {
            ret[material] = member(ret, material) ?
                ret[material] + quantity : quantity;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasVehicleMaterials(object user, mapping requirements)
{
    int ret = objectp(user) && mappingp(requirements);
    if (ret)
    {
        mapping available = availableVehicleMaterials(user);
        foreach (string material, int quantity in requirements)
        {
            ret &&= intp(quantity) && quantity > 0 &&
                member(available, material) &&
                available[material] >= quantity;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int consumeVehicleMaterial(object user, string material,
    int quantity)
{
    int remaining = quantity;
    object *inventory = filter(deep_inventory(user),
        (: objectp($1) &&
            member(inherit_list($1), "/lib/items/material.c") > -1 &&
            $1->query("blueprint") == $2 :), material);
    foreach (object item in inventory)
    {
        if (remaining > 0)
        {
            int stack = item->query("quantity");
            if (stack > 0)
            {
                int used = (stack < remaining) ? stack : remaining;
                remaining -= used;
                if (stack == used)
                {
                    destruct(item);
                }
                else
                {
                    item->set("quantity", stack - used);
                }
            }
        }
    }
    return remaining == 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int consumeVehicleMaterials(object user,
    mapping requirements)
{
    int ret = hasVehicleMaterials(user, requirements);
    if (ret)
    {
        foreach (string material, int quantity in requirements)
        {
            ret &&= consumeVehicleMaterial(user, material, quantity);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping componentWorkerRequirements(mapping component)
{
    mapping ret = ([]);
    if (member(component, "construction") &&
        mappingp(component["construction"]) &&
        member(component["construction"], "workers"))
    {
        ret = component["construction"]["workers"];
    }
    return mappingp(ret) ? ret : ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validAssignedConstructionWorker(object worker,
    string workerName, string workerType,
    mapping localWorkers)
{
    return objectp(worker) && member(localWorkers, workerName) &&
        localWorkers[workerName] == worker &&
        worker->activity() == "idle" &&
        lower_case(worker->query("type") || worker->Title() || "") ==
            lower_case(workerType);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validConstructionWorkerAssignments(
    mapping assignedWorkers, mapping localWorkers, string workerType,
    int quantity)
{
    int ret = member(assignedWorkers, workerType) &&
        mappingp(assignedWorkers[workerType]) &&
        sizeof(assignedWorkers[workerType]) == quantity;
    if (ret)
    {
        foreach (string workerName, mapping assignment
            in assignedWorkers[workerType])
        {
            object worker = mappingp(assignment) ?
                assignment["object"] : 0;
            if (!validAssignedConstructionWorker(worker, workerName,
                workerType, localWorkers))
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validateConstructionWorkers(object user,
    object vehicle, mapping component, mapping assignedWorkers)
{
    int ret = mappingp(assignedWorkers);
    mapping requirements = componentWorkerRequirements(component);
    if (!sizeof(requirements))
    {
        ret &&= !sizeof(assignedWorkers);
    }
    else
    {
        mapping localWorkers =
            user->getHenchmenAtLocation(vehicle->getLocation());
        foreach (string workerType, int quantity in requirements)
        {
            ret &&= validConstructionWorkerAssignments(assignedWorkers,
                localWorkers, workerType, quantity);
        }
        foreach (string workerType in m_indices(assignedWorkers))
        {
            if (!member(requirements, workerType))
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping componentInstallContext(object user, object vehicle,
    string slot, string componentName, mapping materials, mapping workers)
{
    mapping component =
        getService("vehicle")->queryComponent(componentName);
    string vehicleType = vehicle->query("vehicle type");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint(vehicleType);
    mapping slots = mappingp(blueprint) && member(blueprint, "slots") ?
        blueprint["slots"] : ([]);
    mapping pending = vehicle->query("pending construction") || ([]);
    mapping requirements = vehicleMaterialRequirements(component, materials);
    int valid = mappingp(component) && sizeof(component) &&
        member(slots, slot) && slots[slot] == component["class"] &&
        member(getService("vehicle")->queryValidComponentsForVehicle(
            vehicleType), componentName) > -1 &&
        (!member(component, "prerequisites") ||
            checkPrerequisites(user, component["prerequisites"])) &&
        !member(pending, slot) &&
        validateComponentMaterials(user, component, materials) &&
        hasVehicleMaterials(user, requirements) &&
        validateConstructionWorkers(user, vehicle, component, workers);
    return ([
        "valid": valid,
        "component": component,
        "pending": pending,
        "requirements": requirements
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyVehicleComponentInstall(object user, object vehicle,
    string slot, string componentName, mapping selectedMaterials,
    mapping materials, mapping context)
{
    int ret = 0;
    mapping component = context["component"];
    mapping requirements = context["requirements"];
    mapping pending = context["pending"];
    int duration = mappingp(component["construction"]) &&
        member(component["construction"], "duration") ?
        component["construction"]["duration"] : 0;
    if (duration > 0)
    {
        pending[slot] = ([
            "component": componentName,
            "construction started": time(),
            "construction completion": time() + duration,
            "materials": materials + ([]),
            "workers": mappingp(context["workers"]) ?
                context["workers"] + ([]) : ([])
        ]);
        if (consumeVehicleMaterials(user, requirements))
        {
            vehicle->set("pending construction", pending);
            ret = 1;
        }
    }
    else if (vehicle->installComponent(slot, componentName))
    {
        ret = consumeVehicleMaterials(user, requirements);
        if (ret && mappingp(selectedMaterials) && sizeof(selectedMaterials))
        {
            vehicle->setComponentMaterials(slot, selectedMaterials);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int installVehicleComponent(object user,
    object vehicle, string slot, string componentName,
    mapping selectedMaterials, mapping assignedWorkers)
{
    int ret = 0;
    mapping materials = mappingp(selectedMaterials) ?
        selectedMaterials : ([]);
    mapping workers = mappingp(assignedWorkers) ?
        assignedWorkers : ([]);
    if (objectp(user) && objectp(vehicle) && stringp(slot) &&
        stringp(componentName) &&
        vehicleBelongsToUserAtLocation(user, vehicle,
            vehicle->getLocation()))
    {
        mapping context = componentInstallContext(user, vehicle, slot,
            componentName, materials, workers);
        context["workers"] = workers;
        if (context["valid"])
        {
            ret = applyVehicleComponentInstall(user, vehicle, slot,
                componentName, selectedMaterials, materials, context);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int completePendingComponent(object vehicle, string slot,
    mapping pending)
{
    int ret = 0;
    mapping data = pending[slot];
    if (mappingp(data) && member(data, "construction completion") &&
        time() >= data["construction completion"] &&
        vehicle->installComponent(slot, data["component"]))
    {
        if (mappingp(data["materials"]) && sizeof(data["materials"]))
        {
            vehicle->setComponentMaterials(slot, data["materials"]);
        }
        m_delete(pending, slot);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int checkVehicleConstruction(object vehicle)
{
    int ret = 0;
    if (objectp(vehicle))
    {
        mapping pending = vehicle->query("pending construction");
        if (mappingp(pending) && sizeof(pending))
        {
            foreach (string slot in m_indices(pending))
            {
                ret += completePendingComponent(vehicle, slot, pending);
            }
            vehicle->set("pending construction", pending);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getConstructionStatus(object vehicle)
{
    mapping ret = ([]);
    if (objectp(vehicle))
    {
        mapping pending = vehicle->query("pending construction");
        if (mappingp(pending) && sizeof(pending))
        {
            foreach (string slot, mapping data in pending)
            {
                if (mappingp(data) &&
                    member(data, "construction completion"))
                {
                    int remaining =
                        data["construction completion"] - time();
                    ret[slot] = ([
                        "component": data["component"],
                        "time remaining": remaining > 0 ? remaining : 0,
                        "complete": remaining <= 0
                    ]);
                }
            }
        }
    }
    return ret;
}
