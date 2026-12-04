//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Arcane Confluence");
    addSpecification("source", "mage");
    addSpecification("description", "A convergence of arcane forces amplifies all abilities.");

    addPrerequisite("level",
        (["type": "level", "guild": "mage", "value": 29]));
    addPrerequisite("/guilds/mage/arcane-theory/superior-attunement.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Arcane Bolt": 25,
        "Force Burst": 25,
        "Mana Strike": 25,
        "Arcane Explosion": 25,
        "Force Shatter": 25,
        "Mana Surge": 25,
        "Arcane Lance": 25,
        "Arcane Torrent": 25,
        "Mana Storm": 25,
        "Arcane Annihilation": 25,
        "Alter Form": 25,
        "Warp Flesh": 25,
        "Transmute Matter": 25,
        "Reshape Body": 25,
        "Flesh Contortion": 25,
        "Matter Shift": 25,
        "Body Warp": 25,
        "Cellular Disruption": 25,
        "Total Transformation": 25,
        "Final Reckoning": 25,
        "Arcane Drain": 25,
        "Force Redirection": 25,
        "Vital Siphon": 25,
        "Energy Absorption": 25,
        "Force Inversion": 25,
        "Life Tap": 25,
        "Arcane Void": 25,
        "Force Collapse": 25,
        "Essence Drain": 25,
        "Total Drain": 25,
        "Psychic Lance": 25,
        "Thought Shatter": 25,
        "Psionic Bolt": 25,
        "Mind Rend": 25,
        "Neural Shatter": 25,
        "Psionic Surge": 25,
        "Mindstorm": 25,
        "Psychic Collapse": 25,
        "Neural Annihilation": 25,
        "Total Mind Collapse": 25,
        "Arcane Sight": 25,
        "Reveal Weakness": 25,
        "Foresight Bolt": 25,
        "Expose Vulnerability": 25,
        "Prescient Strike": 25,
        "Oracle Bolt": 25,
        "True Sight Blast": 25,
        "Destiny Strike": 25,
        "Unveiled Doom": 25,
        "Total Revelation": 25,
        "Keen Strike": 25,
        "Dulled Senses": 25,
        "Perceptive Bolt": 25,
        "Blinding Surge": 25,
        "Sensory Disruption": 25,
        "Heightened Bolt": 25,
        "Overload Senses": 25,
        "Perception Rend": 25,
        "Sensory Annihilation": 25,
        "Total Sensory Collapse": 25,
    ]));
    addSpecification("affected research type", "percentage");
}