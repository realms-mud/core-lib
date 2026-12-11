//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string getComponentDisplayName(string componentIdentifier)
{
    string ret = "Unbuilt";
    if (stringp(componentIdentifier))
    {
        string parsed = "";
        if (sscanf(componentIdentifier, "unbuilt %s", parsed) != 1)
        {
            mapping component =
                getService("vehicle")->queryComponent(componentIdentifier);
            ret = mappingp(component) && member(component, "display name") ?
                component["display name"] : componentIdentifier;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildSlotEntries(mapping slots,
    mapping currentComponents, int counter)
{
    mapping ret = ([]);
    string *slotOrder = sort_array(m_indices(slots), (: $1 > $2 :));
    foreach (string slot in slotOrder)
    {
        string componentClass = slots[slot];
        if (componentClass != "henchman")
        {
            string component = member(currentComponents, slot) ?
                currentComponents[slot] : "empty";
            ret[to_string(counter++)] = ([
                "name": sprintf("%-23s",
                    sprintf("Upgrade %s", capitalize(slot))),
                "type": "slot",
                "slot": slot,
                "class": componentClass,
                "status": getComponentDisplayName(component),
                "description": sprintf("Upgrade or install components in "
                    "the %s slot.\n", slot),
                "canShow": 1
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string formatMaterialsDisplay(mapping component)
{
    string ret = "";
    if (member(component, "crafting materials"))
    {
        string *materials = ({});
        foreach (string material, int quantity
            in component["crafting materials"])
        {
            materials += ({ sprintf("%s: %d", material, quantity) });
        }
        ret = " [" + implode(materials, ", ") + "]";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping componentInstallEntry(object user, string slot,
    string componentName, mapping component)
{
    string materials = formatMaterialsDisplay(component);
    int canInstall = member(component, "prerequisites") ?
        checkPrerequisites(user, component["prerequisites"]) : 1;
    return ([
        "name": componentName + materials,
        "type": "install",
        "component": componentName,
        "slot": slot,
        "crafting materials": member(component, "crafting materials") ?
            component["crafting materials"] : ([]),
        "description": sprintf("%s\n\nStructure: %d\n"
            "Protection: %d\nWeight: %d\n%s",
            component["description"] || "No description available.",
            component["structure"] || 0,
            component["protection"] || 0,
            component["weight"] || 0,
            materials != "" ? sprintf("Materials: %s\n", materials[2..]) :
                ""),
        "canShow": canInstall
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildComponentInstallEntries(object user,
    string slotType, int counter)
{
    mapping ret = ([]);
    string *available =
        getService("vehicle")->queryComponentsByClass(slotType);
    foreach (string name in available)
    {
        mapping component = getService("vehicle")->queryComponent(name);
        if (sizeof(component))
        {
            ret[to_string(counter++)] =
                componentInstallEntry(user, slotType, name, component);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getEnhancementMenu(object user, object vehicle,
    string slotType)
{
    mapping ret = ([]);
    if (objectp(user) && objectp(vehicle))
    {
        string type = vehicle->query("vehicle type");
        mapping blueprint =
            getService("vehicle")->queryVehicleBlueprint(type);
        mapping slots = blueprint["slots"] || ([]);
        ret = buildSlotEntries(slots, vehicle->getComponents(), 1);
        int counter = sizeof(ret) + 1;
        ret[to_string(counter++)] = ([
            "name": sprintf("%-23s", "Manage Crew"),
            "type": "crew",
            "description": "Assign or reassign crew to "
                "henchman positions on this vehicle.\n",
            "canShow": 1
        ]);
        if (stringp(slotType))
        {
            ret += buildComponentInstallEntries(user, slotType, counter);
        }
    }
    return ret;
}
