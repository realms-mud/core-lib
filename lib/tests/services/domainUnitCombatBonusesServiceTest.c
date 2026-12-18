//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object DomainService;
object Room;
object AttackingOwner;
object AttackingUnit;
object DefendingOwner;
object DefendingUnit;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    string attackerName = sprintf("combat%d%d", time(),
        random(1000000000));
    string defenderName = sprintf("combat%d%d", time(),
        random(1000000000));

    DomainService = getService("domain");
    Room = clone_object("/lib/environment/environment.c");

    AttackingOwner = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    AttackingOwner.Name(attackerName);
    AttackingOwner.Gender("male");
    AttackingUnit = clone_object(
        "/lib/tests/support/tactical-combat/testKnight.c");
    AttackingUnit.set("unit leader", attackerName);

    DefendingOwner = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    DefendingOwner.Name(defenderName);
    DefendingOwner.Gender("female");
    DefendingUnit = clone_object(
        "/lib/tests/support/tactical-combat/testArcher.c");
    DefendingUnit.set("unit leader", defenderName);

    move_object(AttackingOwner, Room);
    move_object(AttackingUnit, Room);
    move_object(DefendingOwner, Room);
    move_object(DefendingUnit, Room);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(AttackingOwner);
    destruct(AttackingUnit);
    destruct(DefendingOwner);
    destruct(DefendingUnit);
    destruct(Room);
}

/////////////////////////////////////////////////////////////////////////////
void OwnerCombatBonusesOnlyAffectTheirOwnUnit()
{
    ExpectEq(1.0, DomainService->getAttackBonus(
        AttackingUnit, DefendingUnit));

    AttackingOwner.addTrait(
        "/lib/instances/traits/educational/tactician.c");

    ExpectEq(1.04, DomainService->getAttackBonus(
        AttackingUnit, DefendingUnit));
    ExpectEq(0.96, DomainService->getAttackBonus(
        DefendingUnit, AttackingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void OwnerAttackBonusAffectsUnitCombat()
{
    int baseAttack = AttackingUnit.getAttack(DefendingUnit);
    int baseDefense = AttackingUnit.getDefense(DefendingUnit);

    AttackingOwner.addTrait(
        "/lib/instances/traits/educational/tactician.c");

    ExpectEq(to_int(baseAttack * 1.04),
        AttackingUnit.getAttack(DefendingUnit));
    ExpectEq(to_int(baseDefense * 1.04),
        AttackingUnit.getDefense(DefendingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void InfantryResearchBonusesAreReachableAndAffectUnitCombat()
{
    string domainTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string troops =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    string infantryRoot =
        "/lib/instances/research/domains/troops/combat/infantry/root.c";
    string infantryTree =
        "/lib/instances/research/domains/troops/combat/infantry.c";
    string attack =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-attack.c";
    string damage =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-damage.c";
    string defense =
        "/lib/instances/research/domains/troops/combat/infantry/"
        "infantry-defense.c";

    AttackingUnit.set("troop type", "spearman");
    DefendingUnit.set("troop type", "archer");
    AttackingOwner->addResearchPoints(10);
    ExpectTrue(member(AttackingOwner->availableResearchTrees(),
        domainTree) > -1);
    ExpectTrue(AttackingOwner->addResearchTree(domainTree));
    ExpectTrue(AttackingOwner->initiateResearch(troops));
    ExpectTrue(AttackingOwner->canResearch(infantryRoot));
    ExpectTrue(AttackingOwner->initiateResearch(infantryRoot));
    ExpectTrue(AttackingOwner->isResearched(infantryRoot));

    object tree = getService("research")->researchTree(infantryTree);
    ExpectTrue(objectp(tree));
    if (objectp(tree))
    {
        ExpectTrue(member(tree->getResearchPaths(), attack) > -1);
        ExpectTrue(member(tree->getResearchPaths(), damage) > -1);
        ExpectTrue(member(tree->getResearchPaths(), defense) > -1);
    }
    ExpectTrue(AttackingOwner->canResearch(attack));
    ExpectTrue(AttackingOwner->canResearch(damage));
    ExpectTrue(AttackingOwner->canResearch(defense));
    ExpectEq(0.0, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "cavalry", "attack"));
    ExpectEq(0.0, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "mage", "defense"));
    ExpectEq(0.0, DomainService->getOwnerCombatBonusForDomainUnit(
        DefendingOwner, "spearman", "attack"));

    AttackingUnit.set("ground attack", 499);
    DefendingUnit.set("ground attack", 0);
    DefendingUnit.set("defense", 0);
    AttackingUnit.set("unit skill", 0);
    DefendingUnit.set("unit skill", 0);

    AttackingUnit.attackUnit("archers");
    ExpectEq(5, DefendingUnit.query("troop count"));
    DefendingUnit.set("troop count", 10);
    AttackingUnit.set("unit skill", 0);
    DefendingUnit.set("unit skill", 0);

    ExpectTrue(AttackingOwner->canResearch(damage));
    ExpectTrue(AttackingOwner->initiateResearch(damage));
    ExpectEq(1.01, DomainService->getDamageBonus(
        AttackingUnit, DefendingUnit));
    AttackingUnit.attackUnit("archers");
    ExpectEq(5, DefendingUnit.query("troop count"));

    AttackingUnit.set("troop count", 10);
    DefendingUnit.set("troop count", 10);
    AttackingUnit.set("unit skill", 0);
    DefendingUnit.set("unit skill", 0);
    int baseAttack = AttackingUnit.getAttack(DefendingUnit);
    ExpectTrue(AttackingOwner->canResearch(attack));
    ExpectTrue(AttackingOwner->initiateResearch(attack));
    ExpectEq(to_int(baseAttack * 1.01),
        AttackingUnit.getAttack(DefendingUnit));

    int baseDefense = AttackingUnit.getDefense(DefendingUnit);
    ExpectTrue(AttackingOwner->canResearch(defense));
    ExpectTrue(AttackingOwner->initiateResearch(defense));
    ExpectEq(to_int(baseDefense * 1.01),
        AttackingUnit.getDefense(DefendingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void CavalryResearchIsReachableAndScopedToCavalry()
{
    string domainTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string troops =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    string cavalryRoot =
        "/lib/instances/research/domains/troops/combat/cavalry/root.c";
    string cavalryTree =
        "/lib/instances/research/domains/troops/combat/cavalry.c";
    string fortificationTree =
        "/lib/instances/research/domains/troops/combat/fortifications.c";
    string attack =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-attack.c";
    string damage =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-damage.c";
    string defense =
        "/lib/instances/research/domains/troops/combat/cavalry/"
        "cavalry-defense.c";
    object tree = 0;

    AttackingUnit.set("troop type", "cavalry");
    DefendingUnit.set("troop type", "archer");
    AttackingOwner->addResearchPoints(10);
    ExpectFalse(member(AttackingOwner->availableResearchTrees(),
        cavalryTree) > -1);
    ExpectFalse(member(AttackingOwner->availableResearchTrees(),
        fortificationTree) > -1);
    ExpectTrue(AttackingOwner->addResearchTree(domainTree));
    ExpectTrue(AttackingOwner->initiateResearch(troops));
    ExpectTrue(member(AttackingOwner->availableResearchTrees(),
        cavalryTree) > -1);
    ExpectTrue(member(AttackingOwner->availableResearchTrees(),
        fortificationTree) > -1);
    ExpectTrue(AttackingOwner->canResearch(cavalryRoot));
    ExpectTrue(AttackingOwner->initiateResearch(cavalryRoot));
    ExpectTrue(AttackingOwner->isResearched(cavalryRoot));

    tree = getService("research")->researchTree(cavalryTree);
    ExpectTrue(objectp(tree));
    if (objectp(tree))
    {
        ExpectTrue(member(tree->getResearchPaths(), attack) > -1);
        ExpectTrue(member(tree->getResearchPaths(), damage) > -1);
        ExpectTrue(member(tree->getResearchPaths(), defense) > -1);
    }
    ExpectTrue(AttackingOwner->canResearch(attack));
    ExpectTrue(AttackingOwner->canResearch(damage));
    ExpectTrue(AttackingOwner->canResearch(defense));
    ExpectTrue(AttackingOwner->initiateResearch(attack));
    ExpectTrue(AttackingOwner->initiateResearch(damage));
    ExpectTrue(AttackingOwner->initiateResearch(defense));

    ExpectEq(0.01, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "cavalry", "attack"));
    ExpectEq(0.01, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "heavy cavalry", "damage"));
    ExpectEq(0.01, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "light cavalry", "defense"));
    ExpectEq(0.0, DomainService->getOwnerCombatBonusForDomainUnit(
        AttackingOwner, "archer", "attack"));
    ExpectEq(0.0, DomainService->getOwnerCombatBonusForDomainUnit(
        DefendingOwner, "cavalry", "attack"));
    ExpectEq(1.01, DomainService->getAttackBonus(
        AttackingUnit, DefendingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void CommanderCombatBonusesApplyToTheirUnit()
{
    AttackingOwner.addPlayerHolding("argalach castle");
    object commander = AttackingOwner.addHenchman("argalach castle", ([
        "name": "Commander",
        "type": "soldier",
        "persona": "mage",
        "level": 10,
        "activity": "idle",
        "traits": ({ "/lib/instances/traits/educational/tactician.c" })
    ]));
    AttackingUnit.set("commander name", "Commander");

    ExpectTrue(objectp(commander));
    ExpectEq(1.04, DomainService->getDefenseBonus(
        AttackingUnit, DefendingUnit));
    ExpectEq(0.96, DomainService->getDefenseBonus(
        DefendingUnit, AttackingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void OwnerDamageBonusesOnlyAffectTheirOwnUnit()
{
    AttackingOwner.addTrait(
        "/lib/instances/traits/racial/deityTouchedElf.c");

    ExpectEq(1.01, DomainService->getDamageBonus(
        AttackingUnit, DefendingUnit));
    ExpectEq(0.99, DomainService->getDamageBonus(
        DefendingUnit, AttackingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void OwnerDamageBonusAffectsUnitCasualties()
{
    AttackingUnit.set("ground attack", 985);
    AttackingOwner.addTrait(
        "/lib/instances/traits/racial/deityTouchedElf.c");

    AttackingUnit.attackUnit("archers");

    ExpectEq(1, DefendingUnit.query("troop count"));
}

/////////////////////////////////////////////////////////////////////////////
void MissingAndUnrelatedBonusSourcesLeaveCombatOutputUnchanged()
{
    AttackingOwner.addTrait(
        "/lib/instances/traits/personality/disciplined-warrior.c");

    ExpectEq(1.0, DomainService->getAttackBonus(
        AttackingUnit, DefendingUnit));
    ExpectEq(1.0, DomainService->getDamageBonus(
        AttackingUnit, DefendingUnit));
    ExpectEq(1.0, DomainService->getAttackBonus(
        DefendingUnit, AttackingUnit));
}

/////////////////////////////////////////////////////////////////////////////
void HealthRemainsUnchangedWithoutPercentageBasedUnitBonusSource()
{
    AttackingOwner.addTrait(
        "/lib/instances/traits/educational/tactician.c");

    ExpectEq(1.0, DomainService->getHealthBonus(
        AttackingUnit, DefendingUnit));
}
