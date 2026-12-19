//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Resource;
object Player;
object Environment;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");

    Environment = clone_object("/lib/tests/support/environment/harvestRoom.c");
    move_object(Player, Environment);

    Resource = clone_object("/lib/environment/harvestableResource.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Resource);
    destruct(Player);
    destruct(Environment);
}

/////////////////////////////////////////////////////////////////////////////
void SettingInvalidResourceFileThrowsError()
{
    string error = catch (Resource.setup("alder", 25, 
        "/lib/environment/environment.c", "description", ({ "tree" })); nolog);

    ExpectEq("*EnvironmentalElement: The resource "
        "\"/lib/environment/environment.c\" must exist and be clonable.\n", 
        error);
}

/////////////////////////////////////////////////////////////////////////////
void CanSetUpHarvestableResource()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n", 
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceBySeason()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestBySeason("autumn");

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when the season is autumn.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CrewProductionScheduleMatchesTheResourcesSeasonLimit()
{
    Resource.setup("ash", 25, "/lib/instances/items/materials/wood/ash.c",
        "ash wood", ({ "ash" }));
    Resource.limitHarvestBySeason("winter");
    Resource.enableCrewProductionWithSchedule("ash-coppice", "ash",
        "forester", ([
            "reserve": 25,
            "output per cycle": 1,
            "capacity": 4,
            "cycle seconds": 3600,
            "seasons": ({ "winter" })
        ]));

    mapping production = Resource.crewProductionConfiguration();
    ExpectTrue(mappingp(production) && sizeof(production));
    ExpectEq(({ "winter" }), production["seasons"]);
}

/////////////////////////////////////////////////////////////////////////////
void CrewProductionScheduleMustMatchTheResourcesSeasonLimit()
{
    Resource.setup("ash", 25, "/lib/instances/items/materials/wood/ash.c",
        "ash wood", ({ "ash" }));
    Resource.limitHarvestBySeason("winter");
    Resource.enableCrewProductionWithSchedule("ash-coppice", "ash",
        "forester", ([
            "reserve": 25,
            "output per cycle": 1,
            "capacity": 4,
            "cycle seconds": 3600,
            "seasons": ({ "summer" })
        ]));

    ExpectFalse(sizeof(Resource.crewProductionConfiguration()),
        "A schedule cannot automate a season the resource cannot be "
        "harvested in");
}

/////////////////////////////////////////////////////////////////////////////
void CrewProductionScheduleRejectsInvalidSeasons()
{
    string error = 0;
    Resource.setup("ash", 25, "/lib/instances/items/materials/wood/ash.c",
        "ash wood", ({ "ash" }));
    error = catch(Resource.enableCrewProductionWithSchedule(
        "ash-coppice", "ash", "forester", ([
            "reserve": 25,
            "output per cycle": 1,
            "capacity": 4,
            "cycle seconds": 3600,
            "seasons": ({ "harvest" })
        ])); nolog);

    ExpectSubStringMatch("Crew production seasons must be a non-empty list",
        error);
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceByMoonPhase()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestByMoonPhase("new moon");
    Resource.limitHarvestByMoonPhase("waxing crescent");
    Resource.limitHarvestByMoonPhase("waning crescent");

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when the moon phase is one of new moon, "
        "waning\ncrescent, or waxing crescent.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceByTimeOfDay()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestByTimeOfDay("noon");

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when the time of day is noon.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceByState()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestByState("exploited");

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when the environment state is exploited.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceBySkills()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestBySkill("forestry", 5);
    Resource.limitHarvestBySkill("agriculture", 3);

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when your agriculture skill is at least 3.\n"
        "This can only be harvested when your forestry skill is at least 5.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceByTool()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestByTool("axe");

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when you're using: axe.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void WeaponBlueprintToolNamesRequireTheExactEquippedBlueprint()
{
    Resource.setup("granite", 8,
        "/lib/instances/items/materials/stone/granite.c",
        "a coarse granite face", ({ }));
    Resource.limitHarvestByTool("pick axe");
    Resource.resetQuantity(Environment);

    Player->addSkillPoints(50);
    Player->advanceSkill("hammer", 5);
    object pickaxe = clone_object(
        "/lib/instances/items/weapons/hammers/pick-axe.c");
    move_object(pickaxe, Player);
    command("equip pick axe", Player);

    ExpectTrue(Player->isEquipped(pickaxe));
    ExpectTrue(Player->usingEquipmentMatching(([
        "blueprint": "pick axe"
    ])));
    ExpectTrue(Resource.isHarvestableResource("granite", Player,
        Environment, 0),
        "A pick axe blueprint satisfies the string tool requirement");
}

/////////////////////////////////////////////////////////////////////////////
void CanLimitHarvestableResourceByOneOfTools()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.limitHarvestByOneOfTools(({ "axe", "sword", "pole-arm" }));

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when you're using: axe, pole-arm, or sword.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceReturnsCorrectly()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    ExpectFalse(Resource.isHarvestableResource("yew", Player, Environment));
    ExpectFalse(Resource.isHarvestableResource("conifer", Player, Environment));
    ExpectFalse(Resource.isHarvestableResource("evergreen", Player, Environment));
    ExpectFalse(Resource.isHarvestableResource("yew tree", Player, Environment));
    ExpectFalse(Resource.isHarvestableResource("tree", Player, Environment));

    Resource.resetQuantity(Environment);

    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));
    ExpectTrue(Resource.isHarvestableResource("conifer", Player, Environment));
    ExpectTrue(Resource.isHarvestableResource("evergreen", Player, Environment));
    ExpectTrue(Resource.isHarvestableResource("yew tree", Player, Environment));
    ExpectTrue(Resource.isHarvestableResource("tree", Player, Environment));
    ExpectFalse(Resource.isHarvestableResource("weasel", Player, Environment));
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceReturnsCorrectlyWhenStateSet()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestByState("exploited");

    ExpectFalse(Resource.isHarvestableResource("yew", Player, Environment));

    Environment.currentState("exploited");
    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceReturnsCorrectlyWhenMoonPhaseSet()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestByMoonPhase("waxing crescent");

    ExpectFalse(Resource.isHarvestableResource("yew", Player, Environment));

    object Service = getService("environment");
    Service.setDay(2);

    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));

    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceReturnsCorrectlyWhenTimeOfDaySet()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestByTimeOfDay("noon");

    object Service = getService("environment");
    Service.timeOfDay("morning");

    ExpectFalse(Resource.isHarvestableResource("yew", Player, Environment));

    Service.timeOfDay("noon");
    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));

    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceReturnsCorrectlyWhenSeasonSet()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestBySeason("autumn");

    object Service = getService("environment");
    Service.setDay(20);

    ExpectFalse(Resource.isHarvestableResource("yew", Player, Environment));

    Service.setDay(260);
    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));

    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void IsHarvestableResourceNotAffectedByNonEnvironmentalLimitors()
{
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestBySeason("autumn");
    Resource.limitHarvestByOneOfTools(({ "axe", "sword", "pole-arm" }));
    Resource.limitHarvestBySkill("forestry", 5);

    object Service = getService("environment");
    Service.setDay(260);

    ExpectTrue(Resource.isHarvestableResource("yew", Player, Environment));

    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void HarvestResourceCorrectlyHarvestsResources()
{
    set_this_player(Player);
    Resource.setup("yew", 25, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.limitHarvestBySeason("autumn");
    Resource.limitHarvestByOneOfTools(({ "axe", "sword", "pole-arm" }));
    Resource.limitHarvestBySkill("forestry", 5);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 25 yew available for harvest.\n"
        "This can only be harvested when you're using: axe, pole-arm, or sword.\n"
        "This can only be harvested when the season is autumn.\n"
        "This can only be harvested when your forestry skill is at least 5.\n", 
        Resource.getHarvestStatistics(Environment, Player));

    ExpectFalse(Resource.harvestResource("yew", Player, Environment));

    object Service = getService("environment");
    Service.setDay(260);
    ExpectFalse(Resource.harvestResource("yew", Player, Environment));

    Player.addSkillPoints(20);
    Player.advanceSkill("forestry", 5);
    ExpectFalse(Resource.harvestResource("yew", Player, Environment));

    object axe = clone_object("/lib/instances/items/weapons/axes/axe.c");
    move_object(axe, Player);
    command("equip axe", Player);

    ExpectEq("/lib/instances/items/materials/wood/yew.c", 
        program_name(Resource.harvestResource("yew", Player, Environment)));

    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 24 yew available for harvest.\n"
        "This can only be harvested when you're using: axe, pole-arm, or sword.\n"
        "This can only be harvested when the season is autumn.\n"
        "This can only be harvested when your forestry skill is at least 5.\n",
        Resource.getHarvestStatistics(Environment, Player));
    destruct(Service);
}

/////////////////////////////////////////////////////////////////////////////
void CannotHarvestResourceWhenNoResourcesLeft()
{
    set_this_player(Player);

    Resource.setup("yew", 2, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    ExpectFalse(Resource.harvestResource("yew", Player, Environment));
    Resource.resetQuantity(Environment);

    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 2 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));

    object yew1 = Resource.harvestResource("yew", Player, Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There is 1 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));

    object yew2 = Resource.harvestResource("yew", Player, Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are currently no yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));
    
    ExpectEq("/lib/instances/items/materials/wood/yew.c", program_name(yew1));
    ExpectEq("/lib/instances/items/materials/wood/yew.c", program_name(yew2));
    ExpectNotEq(object_name(yew1), object_name(yew2));

    ExpectFalse(Resource.harvestResource("yew", Player, Environment));

}

/////////////////////////////////////////////////////////////////////////////
void ResetWillResetAvailableQuantity()
{
    Resource.setup("yew", 10, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);

    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 10 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));

    object yew1 = Resource.harvestResource("yew", Player, Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 9 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));

    Resource.resetQuantity(Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 10 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void EachEnvironmentHasUniqueInstanceOfResource()
{
    object environment = 
        clone_object("/lib/tests/support/environment/harvestRoom.c");

    Resource.setup("yew", 10, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    Resource.resetQuantity(environment);

    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 10 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 10 yew available for harvest.\n",
        Resource.getHarvestStatistics(environment, Player));

    object yew1 = Resource.harvestResource("yew", Player, Environment);
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 9 yew available for harvest.\n",
        Resource.getHarvestStatistics(Environment, Player));
    ExpectEq("Name: Yew\n"
        "Alias(es): conifer, evergreen, yew tree, tree\n"
        "There are 10 yew available for harvest.\n",
        Resource.getHarvestStatistics(environment, Player));
}

/////////////////////////////////////////////////////////////////////////////
void HarvestedDescriptionReturnsValueWhenSomethingHasBeenHarvested()
{
    Resource.setup("yew", 10, "/lib/instances/items/materials/wood/yew.c",
        "a heavily-forested stand of yew trees. Several trees remain",
        ({ "conifer", "evergreen", "yew tree", "tree" }));

    Resource.resetQuantity(Environment);
    ExpectFalse(Resource.harvestedDescription(Environment));

    object yew1 = Resource.harvestResource("yew", Player, Environment);
    ExpectEq("a heavily-forested stand of yew trees. Several trees remain", 
        Resource.harvestedDescription(Environment));

    Resource.resetQuantity(Environment);
    ExpectFalse(Resource.harvestedDescription(Environment));
}
