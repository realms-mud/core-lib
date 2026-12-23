//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object DraftSelector;
object RestoredPlayer;
object *DraftWorkers = ({});
object *DraftMaterials = ({});

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    DraftSelector = 0;
    RestoredPlayer = 0;
    DraftWorkers = ({});
    DraftMaterials = ({});
    Selector = clone_object("/lib/modules/domains/buildComponentSelector.c");
    Selector.setLocation("argalach castle");
    Selector.setConstructionData((["type": "keep", "name": "stone keep"]));

    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("bob");
    Player.addCommands();
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");
    Player.addPlayerHolding("argalach castle");

    move_object(Selector, Player);
}

/////////////////////////////////////////////////////////////////////////////
private int startDomainUpgrade(string location, string element, string upgrade,
    mapping componentData)
{
    return getService("domain")->startDomainUpgrade(Player,
        Player->getDomainHoldingsForService(), location, element, upgrade,
        componentData);
}

/////////////////////////////////////////////////////////////////////////////
private void completeDomainStorehouseForConstruction(mapping inventory)
{
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    if (!mappingp(holding["upgrades"]))
    {
        holding["upgrades"] = ([]);
    }
    holding["upgrades"]["storage northwest castle building"] = ([
        "name": "Storehouse",
        "construction completion": time(),
        "selected sections": ([
            "storage floorplan": ([ "selection": "warehouse" ])
        ])
    ]);
    holding["storehouse"] = ([ "inventory": inventory + ([]) ]);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(DraftSelector))
    {
        destruct(DraftSelector);
    }
    if (objectp(RestoredPlayer))
    {
        destruct(RestoredPlayer);
    }
    foreach (object worker in DraftWorkers)
    {
        if (objectp(worker))
        {
            destruct(worker);
        }
    }
    foreach (object material in DraftMaterials)
    {
        if (objectp(material))
        {
            destruct(material);
        }
    }
    destruct(Selector);
    destruct(Player);
}

/////////////////////////////////////////////////////////////////////////////
void TopLevelMenuWithoutAnyPrereqsMetDisplaysCorrectly()
{
    Selector.initiateSelector(Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:                                                                         \n"
        "+=======+                       ......            .........            ......   \n"
        "| +---+ |                       .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Completion time: 1000            . ?.    .    ........ ........    .    .? .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Central Stone Tower:             .       ..    ...         ...    ..       .    \n"
        "    <select>                     .        . ..                 .. .        .    \n"
        "Main Stone Keep:                ....      . ?.    .........    .? .      ....   \n"
        "    <select>                    .  .      . ..    .       .    .. .      .  .   \n"
        "Stone Battlement:               .  .     ...      .       .      ...     .  .   \n"
        "    <select>                    .  .     ...      .       .      ...     .  .   \n"
        "                                .  .      . ..    .........    .. .      .  .   \n"
        "Needed workers:                 ....      . ?.                 .? .      ....   \n"
        "    Architect         -  0/1     .        . ..                 .. .        .    \n"
        "    Blacksmith        -  0/1     .       ..    ...         ...    ..       .    \n"
        "    Carpenter         -  0/3     . ..    .     .?.         .?.     .    .. .    \n"
        "    Foreman           -  0/1     . ?.    .    ........ ........    .    .? .    \n"
        "    Stonemason        -  0/10    . ..    ......      ...      ......    .. .    \n"
        "                                ..    ...                           ...    ..   \n"
        "                                .     .?.         .........         .?.     .   \n"
        "Select building options for:    .    ..............       ..............    .   \n"
        "[1] - Central Stone Tower       ......            .........            ......   \n"
        "[2] - Main Stone Keep                                                           \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysSectionMenu()
{
    Selector.initiateSelector(Player);
    command("1", Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can select the materials to construct with and style of\n"
        "central stone tower to build for your stone keep project at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Building Sections:                               \n"
        "        | +---+ |                Central Stone Tower: <Make Selection>        \n"
        "        | |   | |                Main Stone Keep: <Not Selected Yet>          \n"
        "        | +---+ |                Stone Battlement: <Not Selected Yet>         \n"
        "        +=======+            \n"
        "\n"
        "[1]  - Select Metal           none     [2]  - Select Stone           none     \n"
        "[3]  - Select Textile         N/A      [4]  - Select Wood            none     \n"
        "[5]  - Hexagonal Stone Tower           [6]  - Magi Stone Tower                \n"
        "[7]  - Octagonal Stone Tower           [8]  - Round Stone Tower               \n"
        "[9]  - Square Stone Tower              [10] - Stone Bergfriede                \n"
        "[11] - Stone Bretasche                 [12] - Stone Observatory               \n"
        "[13] - Begin Construction     N/A      [14] - Exit Section Menu               \n"
        "You must select a number from 1 to 14.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void TypedTroopProvidersAreEnabledInSectionMenu()
{
    object service = getService("domain");
    string *sections = ({
        "stone tower", "stone tower second level", "wooden tower",
        "wooden tower second level", "stone keep", "wooden keep",
        "stone battlement", "wooden battlement", "stone wall",
        "wooden wall", "stone building", "wooden building"
    });
    int optionsChecked = 0;

    foreach (string section in sections)
    {
        mapping sectionData = ([
            "selected section": section,
            "selected materials": ([]),
            section: ([])
        ]);
        mapping menu = service->getBuildSectionMenu(Player,
            "argalach castle", sectionData);

        foreach (string optionId, mapping option in menu)
        {
            mapping report =
                service->getTroopProviderGrantReport(option["type"]);
            if (mappingp(report))
            {
                optionsChecked++;
                ExpectTrue(report["complete"]);
                ExpectFalse(option["is disabled"]);
            }
        }
    }
    ExpectTrue(optionsChecked > 0);
}

/////////////////////////////////////////////////////////////////////////////
void SectionUpdatedWhenSelected()
{
    Selector.initiateSelector(Player);
    command("1", Player);
    command("10", Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can select the materials to construct with and style of\n"
        "central stone tower to build for your stone keep project at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Building Sections:                               \n"
        "        | +---+ |                Central Stone Tower: Stone Bergfriede        \n"
        "        | |   | |                Main Stone Keep: <Not Selected Yet>          \n"
        "        | +---+ |                Stone Battlement: <Not Selected Yet>         \n"
        "        +=======+            \n"
        "\n"
        "[1]  - Select Metal           none     [2]  - Select Stone           none     \n"
        "[3]  - Select Textile         none     [4]  - Select Wood            none     \n"
        "[5]  - Hexagonal Stone Tower           [6]  - Magi Stone Tower                \n"
        "[7]  - Octagonal Stone Tower           [8]  - Round Stone Tower               \n"
        "[9]  - Square Stone Tower              [10] - Stone Bergfriede            (*) \n"
        "[11] - Stone Bretasche                 [12] - Stone Observatory               \n"
        "[13] - Begin Construction     N/A      [14] - Exit Section Menu               \n"
        "You must select a number from 1 to 14.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysMaterialsMenu()
{
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftStone.c"));

    object material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 100);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 250);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/marble.c");
    material.set("quantity", 500);
    move_object(material, Player);

    Player.addSkillPoints(500);
    Player.advanceSkill("stonemasonry", 10);

    Selector.initiateSelector(Player);
    command("1", Player);
    command("2", Player);

    ExpectEq("Building Projects - Select Material:\n"
        "From this menu, you can select the type of stone to construct with for your\n"
        "central stone tower of your stone keep project at Argalach Castle.\n"
        "\n"
        "    [1]  - Alabaster           (M)      [2]  - Andesite            (M)  \n"
        "    [3]  - Basalt              (M)      [4]  - Boninite            (M)  \n"
        "    [5]  - Brick               (P,M)    [6]  - Chalk               (M)  \n"
        "    [7]  - Chert               (M)      [8]  - Claystone           (M)  \n"
        "    [9]  - Coal                (M)      [10] - Concrete            (P,M)\n"
        "    [11] - Diorite             (M)      [12] - Dolomite            (M)  \n"
        "    [13] - Flint               (M)      [14] - Gneiss              (M)  \n"
        "    [15] - Granite                      [16] - Lazurite            (M)  \n"
        "    [17] - Limestone           (M)      [18] - Marble              (P)  \n"
        "    [19] - Obsidian            (P,M)    [20] - Quartzite           (P,M)\n"
        "    [21] - Sandstone           (M)      [22] - Scoria              (P,M)\n"
        "    [23] - Shale               (M)      [24] - Slate               (M)  \n"
        "    [25] - Stone               (M)      [26] - Travertine          (M)  \n"
        "    [27] - Tuff                (M)      [28] - Exit Material Menu       \n"
        "You must select a number from 1 to 28.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n"
        "P denotes unrealized prerequisites.\n"
        "M denotes that proper quantities of the material requirements are missing.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CanSelectMaterialForComponent()
{
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftStone.c"));

    object material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 100);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 250);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/marble.c");
    material.set("quantity", 500);
    move_object(material, Player);

    Player.addSkillPoints(500);
    Player.advanceSkill("stonemasonry", 10);

    Selector.initiateSelector(Player);
    command("1", Player);
    command("2", Player);
    command("15", Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can select the materials to construct with and style of\n"
        "central stone tower to build for your stone keep project at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Building Sections:                               \n"
        "        | +---+ |                Central Stone Tower: <Make Selection>        \n"
        "        | |   | |                Main Stone Keep: <Not Selected Yet>          \n"
        "        | +---+ |                Stone Battlement: <Not Selected Yet>         \n"
        "        +=======+            \n"
        "\n"
        "[1]  - Select Metal           none     [2]  - Select Stone           granite  \n"
        "[3]  - Select Textile         N/A      [4]  - Select Wood            none     \n"
        "[5]  - Hexagonal Stone Tower           [6]  - Magi Stone Tower                \n"
        "[7]  - Octagonal Stone Tower           [8]  - Round Stone Tower               \n"
        "[9]  - Square Stone Tower              [10] - Stone Bergfriede                \n"
        "[11] - Stone Bretasche                 [12] - Stone Observatory               \n"
        "[13] - Begin Construction     N/A      [14] - Exit Section Menu               \n"
        "You must select a number from 1 to 14.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CannotSelectMaterialsWithFailedPrerequisiteCheck()
{
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftStone.c"));

    object material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 100);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 250);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/marble.c");
    material.set("quantity", 500);
    move_object(material, Player);

    Player.addSkillPoints(500);
    Player.advanceSkill("stonemasonry", 10);

    Selector.initiateSelector(Player);
    command("1", Player);
    command("2", Player);
    command("18", Player);

    ExpectEq("Building Projects - Select Material:\n"
        "From this menu, you can select the type of stone to construct with for your\n"
        "central stone tower of your stone keep project at Argalach Castle.\n"
        "\n"
        "    [1]  - Alabaster           (M)      [2]  - Andesite            (M)  \n"
        "    [3]  - Basalt              (M)      [4]  - Boninite            (M)  \n"
        "    [5]  - Brick               (P,M)    [6]  - Chalk               (M)  \n"
        "    [7]  - Chert               (M)      [8]  - Claystone           (M)  \n"
        "    [9]  - Coal                (M)      [10] - Concrete            (P,M)\n"
        "    [11] - Diorite             (M)      [12] - Dolomite            (M)  \n"
        "    [13] - Flint               (M)      [14] - Gneiss              (M)  \n"
        "    [15] - Granite                      [16] - Lazurite            (M)  \n"
        "    [17] - Limestone           (M)      [18] - Marble              (P)  \n"
        "    [19] - Obsidian            (P,M)    [20] - Quartzite           (P,M)\n"
        "    [21] - Sandstone           (M)      [22] - Scoria              (P,M)\n"
        "    [23] - Shale               (M)      [24] - Slate               (M)  \n"
        "    [25] - Stone               (M)      [26] - Travertine          (M)  \n"
        "    [27] - Tuff                (M)      [28] - Exit Material Menu       \n"
        "You must select a number from 1 to 28.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n"
        "P denotes unrealized prerequisites.\n"
        "M denotes that proper quantities of the material requirements are missing.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CannotSelectMaterialsWithFailedMaterialsCheck()
{
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftStone.c"));

    object material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 100);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 250);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/marble.c");
    material.set("quantity", 500);
    move_object(material, Player);

    Player.addSkillPoints(500);
    Player.advanceSkill("stonemasonry", 10);

    Selector.initiateSelector(Player);
    command("1", Player);
    command("2", Player);
    command("1", Player);

    ExpectEq("Building Projects - Select Material:\n"
        "From this menu, you can select the type of stone to construct with for your\n"
        "central stone tower of your stone keep project at Argalach Castle.\n"
        "\n"
        "    [1]  - Alabaster           (M)      [2]  - Andesite            (M)  \n"
        "    [3]  - Basalt              (M)      [4]  - Boninite            (M)  \n"
        "    [5]  - Brick               (P,M)    [6]  - Chalk               (M)  \n"
        "    [7]  - Chert               (M)      [8]  - Claystone           (M)  \n"
        "    [9]  - Coal                (M)      [10] - Concrete            (P,M)\n"
        "    [11] - Diorite             (M)      [12] - Dolomite            (M)  \n"
        "    [13] - Flint               (M)      [14] - Gneiss              (M)  \n"
        "    [15] - Granite                      [16] - Lazurite            (M)  \n"
        "    [17] - Limestone           (M)      [18] - Marble              (P)  \n"
        "    [19] - Obsidian            (P,M)    [20] - Quartzite           (P,M)\n"
        "    [21] - Sandstone           (M)      [22] - Scoria              (P,M)\n"
        "    [23] - Shale               (M)      [24] - Slate               (M)  \n"
        "    [25] - Stone               (M)      [26] - Travertine          (M)  \n"
        "    [27] - Tuff                (M)      [28] - Exit Material Menu       \n"
        "You must select a number from 1 to 28.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n"
        "P denotes unrealized prerequisites.\n"
        "M denotes that proper quantities of the material requirements are missing.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysNonStandardMaterials()
{
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftStone.c"));
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftClay.c"));
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftGems.c"));
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/craftConcrete.c"));
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/useClaysAsStone.c"));
    ExpectTrue(Player.initiateResearch("/lib/instances/research/crafting/materials/useCrystalsAsStone.c"));

    object material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 100);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/granite.c");
    material.set("quantity", 250);
    move_object(material, Player);

    material = clone_object("/lib/instances/items/materials/stone/marble.c");
    material.set("quantity", 500);
    move_object(material, Player);

    Player.addSkillPoints(500);
    Player.advanceSkill("stonemasonry", 10);

    Selector.initiateSelector(Player);
    command("1", Player);
    command("2", Player);
    command("1", Player);

    ExpectEq("Building Projects - Select Material:\n"
        "From this menu, you can select the type of stone to construct with for your\n"
        "central stone tower of your stone keep project at Argalach Castle.\n"
        "\n"
        "    [1]  - Agate               (P,M)    [2]  - Alabaster           (M)  \n"
        "    [3]  - Amber               (P,M)    [4]  - Amethyst            (P,M)\n"
        "    [5]  - Andesite            (M)      [6]  - Aquamarine          (P,M)\n"
        "    [7]  - Asurluin            (P,M)    [8]  - Basalt              (M)  \n"
        "    [9]  - Bloodstone          (P,M)    [10] - Boninite            (M)  \n"
        "    [11] - Brick               (P,M)    [12] - Ceramic slip        (P,M)\n"
        "    [13] - Chalk               (M)      [14] - Chert               (M)  \n"
        "    [15] - Citrine             (P,M)    [16] - Claystone           (M)  \n"
        "    [17] - Coal                (M)      [18] - Concrete            (P,M)\n"
        "    [19] - Crystal             (P,M)    [20] - Diamond             (P,M)\n"
        "    [21] - Diorite             (M)      [22] - Dolomite            (M)  \n"
        "    [23] - Durluin             (P,M)    [24] - Earthenware         (P,M)\n"
        "    [25] - Emerald             (P,M)    [26] - Flint               (M)  \n"
        "    [27] - Florite             (P,M)    [28] - Garnet              (P,M)\n"
        "    [29] - Gneiss              (M)      [30] - Granite                  \n"
        "    [31] - Gwyrluin            (P,M)    [32] - Jade                (P,M)\n"
        "    [33] - Kaolin              (P,M)    [34] - Kirluin             (P,M)\n"
        "    [35] - Lazurite            (M)      [36] - Limestone           (M)  \n"
        "    [37] - Magical crystal     (P,M)    [38] - Magical ice         (P,M)\n"
        "    [39] - Marble              (P)      [40] - Marnluin            (P,M)\n"
        "    [41] - Melynuin            (P,M)    [42] - Obsidian            (P,M)\n"
        "    [43] - Onyx                (P,M)    [44] - Opal                (P,M)\n"
        "    [45] - Plaster             (P,M)    [46] - Pyrite              (P,M)\n"
        "    [47] - Quartz              (P,M)    [48] - Quartzite           (P,M)\n"
        "    [49] - Rhudluin            (P,M)    [50] - Ruby                (P,M)\n"
        "    [51] - Sandstone           (M)      [52] - Sapphire            (P,M)\n"
        "    [53] - Scoria              (P,M)    [54] - Shale               (M)  \n"
        "    [55] - Slate               (M)      [56] - Stone               (M)  \n"
        "    [57] - Stoneware           (P,M)    [58] - Terra cotta         (P,M)\n"
        "    [59] - Topaz               (P,M)    [60] - Travertine          (M)  \n"
        "    [61] - Trynluin            (P,M)    [62] - Tuff                (M)  \n"
        "    [63] - Turquoise           (P,M)    [64] - Exit Material Menu       \n"
        "You must select a number from 1 to 64.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n"
        "P denotes unrealized prerequisites.\n"
        "M denotes that proper quantities of the material requirements are missing.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysWorkerMenu()
{
    Selector.initiateSelector(Player);
    command("4", Player);

    ExpectEq("Building Projects - Assign Workers:\n"
        "From this menu, you can select the workers who will be executing your Stone\n"
        "Keep project in your holdings at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Needed workers:                                  \n"
        "        | +---+ |                Architect         -  0/1                     \n"
        "        | |   | |                Blacksmith        -  0/1                     \n"
        "        | +---+ |                Carpenter         -  0/3                     \n"
        "        +=======+                Foreman           -  0/1                     \n"
        "                                 Stonemason        -  0/10                    \n"
        "\n"
        "[1] - Auto-Select Workers \n"
        "[2] - Select Architects   \n"
        "[3] - Select Blacksmiths  \n"
        "[4] - Select Carpenters   \n"
        "[5] - Select Foremen      \n"
        "[6] - Select Stonemasons  \n"
        "[7] - Confirm Selected Workers\n"
        "[8] - Exit Building Menu  \n"
        "You must select a number from 1 to 8.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysWorkerSelectionMenu()
{
    Selector.initiateSelector(Player);
    command("4", Player);
    command("2", Player);

    ExpectEq("Building Projects - Assign Workers:\n"
        "From this menu, you can select the architects who will be executing your\n"
        "project in your holdings at Argalach Castle.\n"
        "\nArchitects selected: 0 of 1.\n\n"
        "[1] - Hire Apprentice ($25000) low $  [2] - Hire Journeyman ($225000)low $  \n"
        "[3] - Confirm Selections       N/A    [4] - Exit Building Menu              \n"
        "You must select a number from 1 to 4.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n"
        "You have 1 worker left to assign.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void WorkerDisplayIsUpdatedOnAssignmentMenu()
{
    Player.addMoney(125000);
    Selector.initiateSelector(Player);
    command("4", Player);
    command("2", Player);
    command("1", Player);
    command("4", Player);

    ExpectEq("Building Projects - Assign Workers:\n"
        "From this menu, you can select the workers who will be executing your Stone\n"
        "Keep project in your holdings at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Needed workers:                                  \n"
        "        | +---+ |                Architect         -  1/1                     \n"
        "        | |   | |                Blacksmith        -  0/1                     \n"
        "        | +---+ |                Carpenter         -  0/3                     \n"
        "        +=======+                Foreman           -  0/1                     \n"
        "                                 Stonemason        -  0/10                    \n"
        "\n"
        "[1] - Auto-Select Workers \n"
        "[2] - Select Architects   \n"
        "[3] - Select Blacksmiths  \n"
        "[4] - Select Carpenters   \n"
        "[5] - Select Foremen      \n"
        "[6] - Select Stonemasons  \n"
        "[7] - Confirm Selected Workers\n"
        "[8] - Exit Building Menu  \n"
        "You must select a number from 1 to 8.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void WorkerDisplayIsUpdatedOnTopLevel()
{
    object workerSelector = 
        clone_object("/lib/modules/domains/workCrewSelector.c");

    workerSelector.setConstructionData(([ 
        "assigned workers": ([
            "architect": ([ 
                "A Aladain": ([ 
                ]), 
            ]),
            "blacksmith": ([ 
                "B Aladain": ([ 
                ]), 
            ]),
            "carpenter": ([ 
                "Oredh Aladain": ([ 
                ]), 
                "Bob Aladain": ([ 
                ]), 
            ]),
            "stonemason": ([ 
                "C Aladain": ([ 
                ]), 
                "D Aladain": ([ 
                ]), 
                "E Aladain": ([ 
                ]), 
                "F Aladain": ([ 
                ]), 
                "G Aladain": ([ 
                ]), 
            ]),
        ]),
    ]));

    Selector.initiateSelector(Player);
    Selector.onSelectorCompleted(workerSelector);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:                                                                         \n"
        "+=======+                       ......            .........            ......   \n"
        "| +---+ |                       .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Completion time: 1000            . ?.    .    ........ ........    .    .? .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Central Stone Tower:             .       ..    ...         ...    ..       .    \n"
        "    <select>                     .        . ..                 .. .        .    \n"
        "Main Stone Keep:                ....      . ?.    .........    .? .      ....   \n"
        "    <select>                    .  .      . ..    .       .    .. .      .  .   \n"
        "Stone Battlement:               .  .     ...      .       .      ...     .  .   \n"
        "    <select>                    .  .     ...      .       .      ...     .  .   \n"
        "                                .  .      . ..    .........    .. .      .  .   \n"
        "Needed workers:                 ....      . ?.                 .? .      ....   \n"
        "    Architect         -  1/1     .        . ..                 .. .        .    \n"
        "    Blacksmith        -  1/1     .       ..    ...         ...    ..       .    \n"
        "    Carpenter         -  2/3     . ..    .     .?.         .?.     .    .. .    \n"
        "    Foreman           -  0/1     . ?.    .    ........ ........    .    .? .    \n"
        "    Stonemason        -  5/10    . ..    ......      ...      ......    .. .    \n"
        "                                ..    ...                           ...    ..   \n"
        "                                .     .?.         .........         .?.     .   \n"
        "Select building options for:    .    ..............       ..............    .   \n"
        "[1] - Central Stone Tower       ......            .........            ......   \n"
        "[2] - Main Stone Keep                                                           \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void SectionDisplayIsUpdatedOnTopLevel()
{
    object sectionSelector = 
        clone_object("/lib/modules/domains/sectionSelector.c");

    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Stone Observatory",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "central stone tower");

    Selector.initiateSelector(Player);
    Selector.onSelectorCompleted(sectionSelector);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:   Units:                                                                \n"
        "+=======+  7 Henchmen           ......            .........            ......   \n"
        "| +---+ |  3 Knights            .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Effects:                         . ?.    .    ........ ........    .    .? .    \n"
        "+3   to defend air attack        . ..    .     .?.         .?.     .    .. .    \n"
        "+6   to defend ground attack     .       ..    ...         ...    ..       .    \n"
        "+350 to structure                .        . ..                 .. .        .    \n"
        "Completion time: 1500           ....      . ?.    .........    .? .      ....   \n"
        "                                .  .      . ..    .       .    .. .      .  .   \n"
        "Central Stone Tower:            .  .     ...      .       .      ...     .  .   \n"
        "    Stone Observatory           .  .     ...      .       .      ...     .  .   \n"
        "Main Stone Keep:                .  .      . ..    .........    .. .      .  .   \n"
        "    <select>                    ....      . ?.                 .? .      ....   \n"
        "Stone Battlement:                .        . ..                 .. .        .    \n"
        "    <select>                     .       ..    ...         ...    ..       .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Needed workers:                  . ?.    .    ........ ........    .    .? .    \n"
        "    Architect         -  0/1     . ..    ......      ...      ......    .. .    \n"
        "    Blacksmith        -  0/1    ..    ...                           ...    ..   \n"
        "    Carpenter         -  0/3    .     .?.         .........         .?.     .   \n"
        "    Foreman           -  0/1    .    ..............       ..............    .   \n"
        "    Stonemason        -  0/10   ......            .........            ......   \n"
        "                                                                                \n"
        "Select building options for: \n"
        "[1] - Central Stone Tower    \n"
        "[2] - Main Stone Keep        \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void SectionDisplayIsUpdatedOnSectionMenu()
{
    object sectionSelector = 
        clone_object("/lib/modules/domains/sectionSelector.c");

    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Stone Observatory",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "central stone tower");

    Selector.initiateSelector(Player);
    Selector.onSelectorCompleted(sectionSelector);

    command("2", Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can select the materials to construct with and style of\n"
        "main stone keep to build for your stone keep project at Argalach Castle.\n"
        "\n"
        "Layout: +=======+            Building Sections:                               \n"
        "        | +---+ |                Central Stone Tower: Stone Observatory       \n"
        "        | |   | |                Main Stone Keep: <Make Selection>            \n"
        "        | +---+ |                Stone Battlement: <Not Selected Yet>         \n"
        "        +=======+            \n"
        "\n"
        "[1]  - Select Metal           none     [2]  - Select Stone           none     \n"
        "[3]  - Select Textile         N/A      [4]  - Select Wood            none     \n"
        "[5]  - Large Hexagonal Sto...          [6]  - Large Octagonal Sto...          \n"
        "[7]  - Large Round Stone Keep          [8]  - Large Square Stone ...          \n"
        "[9]  - Simple Hexagonal St...          [10] - Simple Octagonal St...          \n"
        "[11] - Simple Round Stone ...          [12] - Simple Square Stone...          \n"
        "[13] - Tall Hexagonal Ston...          [14] - Tall Octagonal Ston...          \n"
        "[15] - Tall Round Stone Keep           [16] - Tall Square Stone Keep          \n"
        "[17] - Begin Construction     N/A      [18] - Exit Section Menu               \n"
        "You must select a number from 1 to 18.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}
/////////////////////////////////////////////////////////////////////////////
void CompletionTimeIsUpdated()
{
    object workerSelector =
        clone_object("/lib/modules/domains/workCrewSelector.c");

    workerSelector.setConstructionData(([
        "assigned workers":([
            "carpenter":([
                "Arnalt Arator": ([ 
                    "benefits": ([ 
                        "duration": -5,
                        "traits": ({ 
                            "/lib/instances/traits/domains/apprentice-carpenter.c",
                            "/lib/instances/traits/personas/fighters/swordsman.c"
                        }),
                        "structure": -5,
                        "level": "low end worker",
                        "materials": -5,
                        "units": -5,
                        "combat": -5,
                        "skills": ([ 
                            "primary": 2,
                            "wood crafting": 1
                        ]),
                    "description": "M: -5%, D: -5%, C: -5%, U: -5%, S: -5%"
                    ]),
                    "object": "/lib/realizations/henchman#344",
                    "level": "low end worker"
                ]),
                "Marik Argalen": ([ 
                    "benefits": ([ 
                        "duration": 17,
                        "traits": ({
                           "/lib/instances/traits/domains/master-carpenter.c",
                         "/lib/instances/traits/personas/fighters/swordsman.c"
                        }),
                        "structure": 15,
                        "level": "elite worker",
                        "materials": 17,
                        "units": 10,
                        "combat": 10,
                        "skills": ([
                            "primary": 25,
                            "wood crafting": 20
                        ]),
                        "description": "M: +17%, D: +17%, C: +10%, U: +10%, S: +15%"
                    ]),
                    "object": "/lib/realizations/henchman#337",
                    "level": "elite worker"
                ]),
                "Royce Eralkidh": ([
                    "benefits": ([
                        "duration": 0,
                        "traits": ({ 
                            "/lib/instances/traits/domains/journeyman-carpenter.c",
                            "/lib/instances/traits/personas/fighters/swordsman.c"
                        }),
                        "structure": 0,
                        "level": "average worker",
                        "materials": 0,
                        "units": 0,
                        "combat": 0,
                        "skills": ([
                            "primary": 10,
                            "wood crafting": 5
                        ]),
                    "description": "No bonuses or penalties"
                    ]),
                    "object": "/lib/realizations/henchman#330",
                    "level": "average worker"
                ])
            ])
        ])
    ]));

    Selector.initiateSelector(Player);
    Selector.onSelectorCompleted(workerSelector);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:                                                                         \n"
        "+=======+                       ......            .........            ......   \n"
        "| +---+ |                       .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Completion time: 960             . ?.    .    ........ ........    .    .? .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Central Stone Tower:             .       ..    ...         ...    ..       .    \n"
        "    <select>                     .        . ..                 .. .        .    \n"
        "Main Stone Keep:                ....      . ?.    .........    .? .      ....   \n"
        "    <select>                    .  .      . ..    .       .    .. .      .  .   \n"
        "Stone Battlement:               .  .     ...      .       .      ...     .  .   \n"
        "    <select>                    .  .     ...      .       .      ...     .  .   \n"
        "                                .  .      . ..    .........    .. .      .  .   \n"
        "Needed workers:                 ....      . ?.                 .? .      ....   \n"
        "    Architect         -  0/1     .        . ..                 .. .        .    \n"
        "    Blacksmith        -  0/1     .       ..    ...         ...    ..       .    \n"
        "    Carpenter         -  3/3     . ..    .     .?.         .?.     .    .. .    \n"
        "    Foreman           -  0/1     . ?.    .    ........ ........    .    .? .    \n"
        "    Stonemason        -  0/10    . ..    ......      ...      ......    .. .    \n"
        "                                ..    ...                           ...    ..   \n"
        "                                .     .?.         .........         .?.     .   \n"
        "Select building options for:    .    ..............       ..............    .   \n"
        "[1] - Central Stone Tower       ......            .........            ......   \n"
        "[2] - Main Stone Keep                                                           \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());

    object sectionSelector = 
        clone_object("/lib/modules/domains/sectionSelector.c");

    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Stone Observatory",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "central stone tower");

    Selector.onSelectorCompleted(sectionSelector);
    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:   Units:                                                                \n"
        "+=======+  7 Henchmen           ......            .........            ......   \n"
        "| +---+ |  3 Knights            .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Effects:                         . ?.    .    ........ ........    .    .? .    \n"
        "+3   to defend air attack        . ..    .     .?.         .?.     .    .. .    \n"
        "+6   to defend ground attack     .       ..    ...         ...    ..       .    \n"
        "+350 to structure                .        . ..                 .. .        .    \n"
        "Completion time: 1440           ....      . ?.    .........    .? .      ....   \n"
        "                                .  .      . ..    .       .    .. .      .  .   \n"
        "Central Stone Tower:            .  .     ...      .       .      ...     .  .   \n"
        "    Stone Observatory           .  .     ...      .       .      ...     .  .   \n"
        "Main Stone Keep:                .  .      . ..    .........    .. .      .  .   \n"
        "    <select>                    ....      . ?.                 .? .      ....   \n"
        "Stone Battlement:                .        . ..                 .. .        .    \n"
        "    <select>                     .       ..    ...         ...    ..       .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Needed workers:                  . ?.    .    ........ ........    .    .? .    \n"
        "    Architect         -  0/1     . ..    ......      ...      ......    .. .    \n"
        "    Blacksmith        -  0/1    ..    ...                           ...    ..   \n"
        "    Carpenter         -  3/3    .     .?.         .........         .?.     .   \n"
        "    Foreman           -  0/1    .    ..............       ..............    .   \n"
        "    Stonemason        -  0/10   ......            .........            ......   \n"
        "                                                                                \n"
        "Select building options for: \n"
        "[1] - Central Stone Tower    \n"
        "[2] - Main Stone Keep        \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void CancelClearsSectionSelection()
{
    Selector.initiateSelector(Player);
    command("1", Player);
    command("10", Player);
    command("14", Player);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:                                                                         \n"
        "+=======+                       ......            .........            ......   \n"
        "| +---+ |                       .    ..............       ..............    .   \n"
        "| |   | |                       .     .?.         .........         .?.     .   \n"
        "| +---+ |                       ..    ...                           ...    ..   \n"
        "+=======+                        . ..    ......      ...      ......    .. .    \n"
        "Completion time: 1000            . ?.    .    ........ ........    .    .? .    \n"
        "                                 . ..    .     .?.         .?.     .    .. .    \n"
        "Central Stone Tower:             .       ..    ...         ...    ..       .    \n"
        "    <select>                     .        . ..                 .. .        .    \n"
        "Main Stone Keep:                ....      . ?.    .........    .? .      ....   \n"
        "    <select>                    .  .      . ..    .       .    .. .      .  .   \n"
        "Stone Battlement:               .  .     ...      .       .      ...     .  .   \n"
        "    <select>                    .  .     ...      .       .      ...     .  .   \n"
        "                                .  .      . ..    .........    .. .      .  .   \n"
        "Needed workers:                 ....      . ?.                 .? .      ....   \n"
        "    Architect         -  0/1     .        . ..                 .. .        .    \n"
        "    Blacksmith        -  0/1     .       ..    ...         ...    ..       .    \n"
        "    Carpenter         -  0/3     . ..    .     .?.         .?.     .    .. .    \n"
        "    Foreman           -  0/1     . ?.    .    ........ ........    .    .? .    \n"
        "    Stonemason        -  0/10    . ..    ......      ...      ......    .. .    \n"
        "                                ..    ...                           ...    ..   \n"
        "                                .     .?.         .........         .?.     .   \n"
        "Select building options for:    .    ..............       ..............    .   \n"
        "[1] - Central Stone Tower       ......            .........            ......   \n"
        "[2] - Main Stone Keep                                                           \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void DisplayBenefitsFromBuilding()
{
    object sectionSelector = 
        clone_object("/lib/modules/domains/sectionSelector.c");

    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Stone Bergfriede",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "central stone tower");

    Selector.initiateSelector(Player);
    Selector.onSelectorCompleted(sectionSelector);

    sectionSelector =
        clone_object("/lib/modules/domains/sectionSelector.c");
    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Machicolationed Stone Battlement",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "stone battlement");
    Selector.onSelectorCompleted(sectionSelector);

    sectionSelector =
        clone_object("/lib/modules/domains/sectionSelector.c");
    sectionSelector.setDetails(
        ([
            "main stone keep": ([ 
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 400
            ]),
            "stone battlement": ([ 
                "metal": 5,
                "wood": 25,
                "stone": 75
            ]),
            "central stone tower": ([
                "metal": 10,
                "textile": 0,
                "wood": 50,
                "stone": 300
            ]),
            "chosen section": "Large Octagonal Stone Keep",
            "selected materials": ([ 
                "metal": "iron",
                "wood": "pine",
                "textile": "linen",
                "stone": "granite"
            ]),
        ]),
        "stone keep", "main stone keep");
    Selector.onSelectorCompleted(sectionSelector);

    ExpectEq("Building Projects - Stone Keep:\n"
        "From this menu, you can initiate, modify, or abort projects in your holdings\n"
        "at Argalach Castle.\n\n"
        "Layout:   Units:                                                                \n"
        "+=======+ 25 Archers            ......            .........            ......   \n"
        "| +---+ |  5 Bombadiers         .    ..............       ..............    .   \n"
        "| |   | |  9 Henchmen           .     .?.         .........         .?.     .   \n"
        "| +---+ | 20 Knights            ..    ...                           ...    ..   \n"
        "+=======+ 40 Men-at-arms         . ..    ......      ...      ......    .. .    \n"
        "          35 Spearmen            . ?.    .    ........ ........    .    .? .    \n"
        "          35 Swordsmen           . ..    .     .?.         .?.     .    .. .    \n"
        "Effects:                         .       ..    ...         ...    ..       .    \n"
        "+2   to air attack               .        . ..                 .. .        .    \n"
        "+10  to defend air attack       ....      . ?.    .........    .? .      ....   \n"
        "+18  to defend ground attack    .  .      . ..    .       .    .. .      .  .   \n"
        "+925 to structure               .  .     ...      .       .      ...     .  .   \n"
        "Completion time: 2100           .  .     ...      .       .      ...     .  .   \n"
        "                                .  .      . ..    .........    .. .      .  .   \n"
        "Central Stone Tower:            ....      . ?.                 .? .      ....   \n"
        "    Stone Bergfriede             .        . ..                 .. .        .    \n"
        "Main Stone Keep:                 .       ..    ...         ...    ..       .    \n"
        "    Large Octagonal Stone ...    . ..    .     .?.         .?.     .    .. .    \n"
        "Stone Battlement:                . ?.    .    ........ ........    .    .? .    \n"
        "    Machicolationed Stone ...    . ..    ......      ...      ......    .. .    \n"
        "                                ..    ...                           ...    ..   \n"
        "Needed workers:                 .     .?.         .........         .?.     .   \n"
        "    Architect         -  0/1    .    ..............       ..............    .   \n"
        "    Blacksmith        -  0/1    ......            .........            ......   \n"
        "    Carpenter         -  0/3                                                    \n"
        "    Foreman           -  0/1 \n"
        "    Stonemason        -  0/10\n"
        "Select building options for: \n"
        "[1] - Central Stone Tower    \n"
        "[2] - Main Stone Keep        \n"
        "[3] - Stone Battlement       \n"
        "[4] - Select Workers         \n"
        "[5] - Create Building        N/A\n"
        "[6] - Exit Building Menu     \n"
        "You must select a number from 1 to 6.\n"
        "Type 'exit' if you do not wish to make a selection at this time.\n"
        "For details on a given choice, type 'describe X' (or '? X') where\n"
        "X is the option about which you would like further details.\n",
        Player.caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
private mapping completeBuildDraftForLocation(string location)
{
    mapping selectedMaterials = ([
        "stone": "granite",
        "wood": "pine",
        "metal": "iron"
    ]);
    mapping selectedSections = ([
        "central stone tower": ([
            "selection": "Octagonal Stone Tower",
            "materials": selectedMaterials + ([])
        ]),
        "main stone keep": ([
            "selection": "Simple Octagonal Stone Keep",
            "materials": selectedMaterials + ([])
        ]),
        "stone battlement": ([
            "selection": "Simple Stone Battlement",
            "materials": selectedMaterials + ([])
        ])
    ]);
    mapping assignedWorkers = ([]);
    string *workerTypes = ({
        "stonemason", "carpenter", "foreman", "blacksmith", "architect"
    });
    int *workerCounts = ({ 10, 3, 1, 1, 1 });
    object service = getService("domain");
    string researchTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string buildingResearch =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    string keepResearch =
        "/lib/instances/research/domains/construction/keeps/buildKeep.c";

    if (!Player->isResearched(buildingResearch))
    {
        Player->addResearchTree(researchTree);
        Player->initiateResearch(buildingResearch);
    }
    if (!Player->isResearched(keepResearch))
    {
        Player->initiateResearch(keepResearch);
    }

    for (int i = 0; i < sizeof(workerTypes); i++)
    {
        mapping workers = ([]);
        for (int workerNumber = 0; workerNumber < workerCounts[i];
            workerNumber++)
        {
            mapping workerData = service->getRandomHenchman(
                workerTypes[i], "apprentice", 1, 100);
            object worker = Player.addHenchman(location, workerData);
            DraftWorkers += ({ worker });
            workers[sprintf("%s %d", workerTypes[i], workerNumber)] = ([
                "object": worker,
                "benefits": ([
                    "description": "",
                    "duration": 10
                ]),
                "level": "low end worker"
            ]);
        }
        assignedWorkers[workerTypes[i]] = workers;
    }

    string *materialPaths = ({
        "/lib/instances/items/materials/stone/granite.c",
        "/lib/instances/items/materials/wood/pine.c",
        "/lib/instances/items/materials/metal/iron.c"
    });
    int *materialQuantities = ({ 1000, 200, 50 });
    for (int i = 0; i < sizeof(materialPaths); i++)
    {
        object material = clone_object(materialPaths[i]);
        material->set("quantity", materialQuantities[i]);
        move_object(material, Player);
        DraftMaterials += ({ material });
    }

    return ([
        "type": "keep",
        "name": "stone keep",
        "selected sections": selectedSections,
        "assigned workers": assignedWorkers
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping completeBuildDraft()
{
    mapping ret = completeBuildDraftForLocation("argalach castle");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void BasicBuildingResearchIsRequiredAtConstructionCommit()
{
    mapping draft = completeBuildDraft();
    string researchTree =
        "/lib/instances/research/domains/domainStewardship.c";
    string buildingResearch =
        "/lib/instances/research/domains/construction/basicBuilding.c";
    string keepResearch =
        "/lib/instances/research/domains/construction/keeps/buildKeep.c";

    Player->removeResearchBySource("domains");
    ExpectFalse(Player->isResearched(buildingResearch));
    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft),
        "The construction service must reject an unresearched commit");
    ExpectFalse(member(Player->getPendingDomainProjects("argalach castle"),
        "keep"));

    ExpectTrue(Player->addResearchTree(researchTree));
    ExpectTrue(Player->initiateResearch(buildingResearch));
    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft),
        "Basic Building alone must not authorize keep construction");
    ExpectTrue(Player->initiateResearch(keepResearch));
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));
}

/////////////////////////////////////////////////////////////////////////////
private mapping getMaterialInventory()
{
    mapping ret = ([]);
    foreach (object item in deep_inventory(Player))
    {
        if (objectp(item) &&
            member(inherit_list(item), "/lib/items/material.c") > -1)
        {
            string blueprint = item->query("blueprint");
            int quantity = item->query("quantity");
            if (stringp(blueprint) && intp(quantity) && quantity > 0)
            {
                ret[blueprint] = member(ret, blueprint) ?
                    ret[blueprint] + quantity : quantity;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void CreateBuildingEligibilityReflectsCompletedDraft()
{
    object service = getService("domain");
    mapping incompleteDraft = (["type": "keep", "name": "stone keep"]);

    mapping menu = service->getBuildComponentMenu(Player,
        "argalach castle", incompleteDraft);
    ExpectTrue(menu["5"]["is disabled"]);

    mapping completeDraft = completeBuildDraft();
    menu = service->getBuildComponentMenu(Player,
        "argalach castle", completeDraft);

    ExpectFalse(menu["5"]["is disabled"]);
}

/////////////////////////////////////////////////////////////////////////////
void BuildConfirmationForwardsDraftAndReportsResult()
{
    mapping completeDraft = completeBuildDraft();
    mapping initialMaterials = getMaterialInventory();
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(completeDraft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    string quote = Player.caughtMessage();
    command("5", Player);

    mapping built =
        Player->getPendingDomainProjects("argalach castle")["keep"];
    int quotedDuration = 0;
    foreach (string line in explode(quote, "\n"))
    {
        sscanf(line, "Completion time: %d", quotedDuration);
    }

    ExpectTrue(mappingp(built));
    ExpectTrue(mappingp(built["required materials"]));
    foreach (string material, int required
        in built["required materials"])
    {
        ExpectEq(initialMaterials[material] - required,
            getMaterialInventory()[material]);
    }
    ExpectEq("Octagonal Stone Tower",
        built["selected sections"]["central stone tower"]["selection"]);
    ExpectEq(10, sizeof(built["assigned workers"]["stonemason"]));
    ExpectTrue(quotedDuration > 0);
    ExpectEq(quotedDuration, built["construction duration"]);
    ExpectEq(built["construction started"] + quotedDuration,
        built["construction completion"]);
    ExpectTrue(sizeof(regexp(({ implode(Player->caughtMessages(), "") }),
        "Construction of Stone Keep has started")) > 0);
    ExpectFalse(member(Player->getDomainUpgrades("argalach castle"), "keep"));

    object administration = clone_object(
        "/lib/modules/domains/administrationSelector.c");
    administration->setLocation("argalach castle");
    move_object(administration, Player);
    administration->initiateSelector(Player);
    command("1", Player);
    string projectStatus = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Projects in progress: 1", projectStatus);
    ExpectSubStringMatch("stone keep: [0-9]+ seconds until completion",
        projectStatus);
    ExpectSubStringMatch("Cancel Stone Keep", projectStatus);
    command("3", Player);
}

/////////////////////////////////////////////////////////////////////////////
void CancellingPendingProjectReleasesWorkersWithoutRefundingMaterials()
{
    mapping draft = completeBuildDraft();
    mapping initialMaterials = getMaterialInventory();
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    string workerType = m_indices(project["assigned workers"])[0];
    string workerId =
        m_indices(project["assigned workers"][workerType])[0];
    object worker = Player->getHenchmanById(workerId);

    ExpectEq("pending project", worker->activity());
    ExpectTrue(getService("domain")->cancelDomainProject(Player,
        "argalach castle", "keep"));
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectEq("idle", worker->activity());

    foreach (string material, int required in project["required materials"])
    {
        ExpectEq(initialMaterials[material] - required,
            getMaterialInventory()[material]);
    }
}

/////////////////////////////////////////////////////////////////////////////
void AdministrationMenuCancelsPendingProject()
{
    mapping draft = completeBuildDraft();
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));

    object administration = clone_object(
        "/lib/modules/domains/administrationSelector.c");
    administration->setLocation("argalach castle");
    move_object(administration, Player);
    administration->initiateSelector(Player);
    ExpectSubStringMatch("Cancel Stone Keep",
        implode(Player->caughtMessages(), "\n"));

    command("2", Player);
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectSubStringMatch("Consumed materials were not refunded",
        implode(Player->caughtMessages(), "\n"));
    destruct(administration);
}

/////////////////////////////////////////////////////////////////////////////
void FailedProjectCancellationRestoresProjectAndWorkerReservation()
{
    mapping draft = completeBuildDraft();
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));
    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    string workerType = m_indices(project["assigned workers"])[0];
    string workerId =
        m_indices(project["assigned workers"][workerType])[0];
    object worker = Player->getHenchmanById(workerId);

    Player->failDomainProjectPersistenceForTest(1);
    ExpectFalse(getService("domain")->cancelDomainProject(Player,
        "argalach castle", "keep"));
    ExpectTrue(mappingp(Player->getPendingDomainProjects(
        "argalach castle")["keep"]));
    ExpectEq("pending project", worker->activity());
    ExpectTrue(Player->domainProjectStartNeedsReconnect());
    Player->resetPlayerSaveOutcomeForTest();
}

/////////////////////////////////////////////////////////////////////////////
void BuildCommitAcceptsTypedTroopProvider()
{
    mapping draft = completeBuildDraft();
    mapping selectedMaterials =
        draft["selected sections"]["central stone tower"]["materials"];
    draft["type"] = "northwest castle tower";
    draft["name"] = "basic northwest castle tower";
    draft["selected sections"] = ([
        "stone tower": ([
            "selection": "Simple Square Stone Tower",
            "materials": selectedMaterials + ([])
        ]),
        "stone battlement": ([
            "selection": "Simple Stone Battlement",
            "materials": selectedMaterials + ([])
        ])
    ]);
    object service = getService("domain");
    int canBuildTypedDraft = service->canBuildComponent(Player,
        "argalach castle", "northwest castle tower",
        "basic northwest castle tower", draft);

    ExpectTrue(canBuildTypedDraft);
}

/////////////////////////////////////////////////////////////////////////////
void BuildCommitRejectsMissingMaterialsWithoutReservingWorkers()
{
    mapping draft = completeBuildDraft();
    object worker = draft["assigned workers"]["stonemason"]
        [m_indices(draft["assigned workers"]["stonemason"])[0]]["object"];
    mapping initialMaterials = getMaterialInventory();

    DraftMaterials[0]->set("quantity", 0);

    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectEq("idle", worker->activity());
    ExpectEq(initialMaterials["pine"], getMaterialInventory()["pine"]);
    ExpectEq(initialMaterials["iron"], getMaterialInventory()["iron"]);
}

/////////////////////////////////////////////////////////////////////////////
void FailedDomainProjectSaveRestoresMaterialsAndReleasesWorkers()
{
    mapping draft = completeBuildDraft();
    object worker = draft["assigned workers"]["stonemason"]
        [m_indices(draft["assigned workers"]["stonemason"])[0]]["object"];
    mapping initialMaterials = getMaterialInventory();

    Player->failDomainProjectPersistenceForTest(1);

    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectEq("idle", worker->activity());
    ExpectEq(initialMaterials["pine"], getMaterialInventory()["pine"]);
    ExpectEq(initialMaterials["iron"], getMaterialInventory()["iron"]);
    ExpectTrue(Player->domainProjectStartNeedsReconnect());

    Player->resetPlayerSaveOutcomeForTest();
}

/////////////////////////////////////////////////////////////////////////////
void ConstructionConsumesDomainStorehouseMaterialsAlongsidePersonalStock()
{
    mapping draft = completeBuildDraft();
    completeDomainStorehouseForConstruction((["granite": 1000]));
    DraftMaterials[0]->set("quantity", 0);
    mapping personalBefore = getMaterialInventory();

    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    mapping inventory = getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"];
    int graniteRequired = project["required materials"]["granite"];
    int personalGranite = member(personalBefore, "granite") ?
        personalBefore["granite"] : 0;
    int graniteFromStorehouse = graniteRequired > personalGranite ?
        graniteRequired - personalGranite : 0;
    int graniteRemaining = member(inventory, "granite") ?
        inventory["granite"] : 0;
    ExpectEq(1000 - graniteFromStorehouse, graniteRemaining);
    mapping personalAfter = getMaterialInventory();
    foreach (string material, int required in project["required materials"])
    {
        int available = member(personalBefore, material) ?
            personalBefore[material] : 0;
        int consumed = available < required ? available : required;
        int expected = available - consumed;
        int remaining = member(personalAfter, material) ?
            personalAfter[material] : 0;
        ExpectEq(expected, remaining,
            sprintf("Construction personal stock for %s", material));
    }
}

/////////////////////////////////////////////////////////////////////////////
void FailedConstructionSaveRestoresDomainStorehouseMaterials()
{
    mapping draft = completeBuildDraft();
    completeDomainStorehouseForConstruction((["granite": 1000]));
    DraftMaterials[0]->set("quantity", 0);
    Player->failDomainProjectPersistenceForTest(1);

    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));

    mapping inventory = getService("domain")->getDomainStorehouse(Player,
        "argalach castle")["inventory"];
    ExpectEq(1000, inventory["granite"]);
    ExpectFalse(member(Player->getPendingDomainProjects(
        "argalach castle"), "keep"));
    ExpectTrue(Player->domainProjectStartNeedsReconnect());
    Player->resetPlayerSaveOutcomeForTest();
}

/////////////////////////////////////////////////////////////////////////////
void RemovingProjectWorkerClearsItsPendingAssignmentReference()
{
    mapping draft = completeBuildDraft();
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    string workerType = m_indices(project["assigned workers"])[0];
    mapping workers = project["assigned workers"][workerType];
    string rosterId = m_indices(workers)[0];
    object worker = Player->getHenchmanById(rosterId);

    ExpectTrue(objectp(worker));
    ExpectTrue(mappingp(worker->dutyAssignment()));
    ExpectTrue(getService("domain")->removeHenchmanForPlayer(Player,
        worker->location(), rosterId));
    project = Player->getPendingDomainProjects(
        "argalach castle")["keep"];
    ExpectFalse(member(project["assigned workers"][workerType], rosterId));
    ExpectFalse(worker->dutyAssignment());
}

/////////////////////////////////////////////////////////////////////////////
void ReplacementConstructionKeepsPreviousUpgradeAndRejectsSecondProject()
{
    Player.seedDomainUpgradeForTest("argalach castle", "keep",
        "wooden keep");
    mapping draft = completeBuildDraft();
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    command("5", Player);

    mapping committed = Player.getDomainUpgrades("argalach castle");
    mapping pending = Player.getPendingDomainProjects("argalach castle");
    ExpectEq("wooden keep", committed["keep"]["name"]);
    ExpectEq("stone keep", pending["keep"]["name"]);
    ExpectFalse(startDomainUpgrade("argalach castle", "keep",
        "stone keep", draft));
    ExpectEq("stone keep",
        Player.getPendingDomainProjects("argalach castle")["keep"]["name"]);
}

/////////////////////////////////////////////////////////////////////////////
void ReplacementRetiresItsStationedUnitsAndPreservesDeployedUnits()
{
    Player.seedDomainUpgradeForTest("argalach castle", "keep",
        "Tall Square Stone Keep");
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    ExpectTrue(Player.seedDomainUnitForTest("argalach castle",
        "keep-knights-stationed", "knight", provider, 3));
    ExpectTrue(Player.seedDomainUnitForTest("argalach castle",
        "keep-knights-deployed", "knight", provider, 2));
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/troops/troops/basicTroops.c");
    ExpectTrue(Player.musterDomainUnit("argalach castle",
        "keep-knights-deployed", "expedition-1"));

    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", completeBuildDraft()));
    ExpectTrue(Player.makeDomainProjectDueForTest("argalach castle", "keep"));

    mapping roster = Player.getDomainUnitRoster("argalach castle");
    mapping stationed = roster["keep-knights-stationed"];
    mapping deployed = roster["keep-knights-deployed"];
    ExpectEq("unavailable", stationed["status"]);
    ExpectFalse(stationed["provider active"]);
    ExpectFalse(stationed["station"]);
    ExpectEq("mustered", deployed["status"]);
    ExpectFalse(deployed["provider active"]);
    ExpectEq("expedition-1", deployed["deployment"]);
    ExpectFalse(Player.addDomainUnit("argalach castle",
        "replacement-extra-unit", "knight", provider, 1));
    ExpectTrue(Player.recallDomainUnit("argalach castle",
        "keep-knights-deployed", "expedition-1"));

    roster = Player.getDomainUnitRoster("argalach castle");
    deployed = roster["keep-knights-deployed"];
    ExpectEq("unavailable", deployed["status"]);
    ExpectFalse(deployed["station"]);
    ExpectFalse(deployed["deployment"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueConstructionPromotesOnceAndIncrementsTopologyOnce()
{
    mapping draft = completeBuildDraft();
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    command("5", Player);

    ExpectEq(0, Player.getDomainTopologyRevision("argalach castle"));
    ExpectTrue(Player.makeDomainProjectDueForTest("argalach castle", "keep"));
    ExpectEq("stone keep",
        Player.getDomainUpgrades("argalach castle")["keep"]["name"]);
    ExpectEq(([]), Player.getPendingDomainProjects("argalach castle"));
    ExpectEq(1, Player.getDomainTopologyRevision("argalach castle"));

    getService("domain")->reconcilePendingDomainProjects(Player);
    ExpectEq(1, Player.getDomainTopologyRevision("argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void DueConstructionPatchesOccupiedGenericDomainRoomsImmediately()
{
    string location = "durthan castle";
    getService("environment");
    ExpectTrue(Player.addPlayerHolding(location));

    object region = Player.getDomainRegion(location);
    string *segments = region->getDomainSegmentKeys();
    mapping previousIcons = ([]);
    foreach (string segment in segments)
    {
        previousIcons[segment] =
            sprintf("%O", region->getDomainMapIcon(segment));
    }

    object occupiedRoom = region->getEnvironment("17x1");
    move_object(Player, occupiedRoom);
    mapping draft = completeBuildDraftForLocation(location);
    ExpectTrue(startDomainUpgrade(location, "keep", "stone keep", draft));
    ExpectTrue(Player.makeDomainProjectDueForTest(location, "keep"));

    int changedIcons = 0;
    foreach (string segment in segments)
    {
        if (previousIcons[segment] !=
            sprintf("%O", region->getDomainMapIcon(segment)))
        {
            changedIcons++;
        }
    }
    ExpectTrue(changedIcons > 0,
        "completion updates the cached domain map immediately");
    ExpectEq(occupiedRoom, region->getEnvironment("17x1"),
        "completion preserves the occupied room instance");
    ExpectEq(occupiedRoom, environment(Player),
        "completion does not move the occupant");
}

/////////////////////////////////////////////////////////////////////////////
void NewKeepConstructionGrantsItsCompleteTypedRoster()
{
    mapping draft = completeBuildDraft();
    draft["selected sections"]["main stone keep"]["selection"] =
        "Tall Square Stone Keep";
    draft["selected sections"]["main stone keep"]["materials"]["textile"] =
        "linen";
    object linen =
        clone_object("/lib/instances/items/materials/textile/linen.c");
    linen->set("quantity", 20);
    move_object(linen, Player);
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    command("5", Player);

    ExpectTrue(Player.makeDomainProjectDueForTest("argalach castle", "keep"));
    mapping roster = Player.getDomainUnitRoster("argalach castle");
    int totalStrength = 0;
    int keepUnitCount = 0;
    int archerStrength = 0;
    foreach (string unitId, mapping unit in roster)
    {
        if (mappingp(unit["home provider"]) &&
            unit["home provider"]["blueprint"] == "Tall Square Stone Keep")
        {
            totalStrength += unit["strength"];
            keepUnitCount++;
        }
        if (unit["troop type"] == "archer")
        {
            archerStrength += unit["strength"];
        }
    }

    ExpectEq(100, totalStrength);
    ExpectEq(5, keepUnitCount);
    ExpectEq(20, archerStrength);
    ExpectEq(7, sizeof(roster));
    ExpectEq(([]), Player.getDomainUnitProviderGrantIssues("argalach castle"));
    getService("domain")->reconcilePendingDomainProjects(Player);

    roster = Player.getDomainUnitRoster("argalach castle");
    totalStrength = 0;
    keepUnitCount = 0;
    archerStrength = 0;
    foreach (string unitId, mapping unit in roster)
    {
        if (mappingp(unit["home provider"]) &&
            unit["home provider"]["blueprint"] == "Tall Square Stone Keep")
        {
            totalStrength += unit["strength"];
            keepUnitCount++;
        }
        if (unit["troop type"] == "archer")
        {
            archerStrength += unit["strength"];
        }
    }
    ExpectEq(100, totalStrength);
    ExpectEq(5, keepUnitCount);
    ExpectEq(20, archerStrength);
    ExpectEq(7, sizeof(roster));
}

/////////////////////////////////////////////////////////////////////////////
void NewKeepConstructionGrantsTypedBattlementArchers()
{
    mapping draft = completeBuildDraft();
    draft["selected sections"]["stone battlement"]["selection"] =
        "Simple Stone Battlement";
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    command("5", Player);

    ExpectTrue(Player.makeDomainProjectDueForTest("argalach castle", "keep"));
    mapping roster = Player.getDomainUnitRoster("argalach castle");
    int archerStrength = 0;
    int archerCount = 0;
    foreach (string unitId, mapping unit in roster)
    {
        if (unit["troop type"] == "archer")
        {
            archerStrength += unit["strength"];
            archerCount++;
        }
    }
    ExpectEq(20, archerStrength);
    ExpectEq(1, archerCount);
    ExpectEq(([]), Player.getDomainUnitProviderGrantIssues("argalach castle"));
}

/////////////////////////////////////////////////////////////////////////////
void TrebuchetPlatformConstructionRegistersFixedEmplacementOnly()
{
    mapping draft = completeBuildDraft();
    mapping selectedMaterials =
        draft["selected sections"]["central stone tower"]["materials"];
    selectedMaterials["textile"] = "linen";
    draft["type"] = "northwest castle tower";
    draft["name"] = "trebuchet northwest castle tower";
    draft["selected sections"] = ([
        "stone tower": ([
            "selection": "Simple Square Stone Tower",
            "materials": selectedMaterials + ([])
        ]),
        "stone tower second level": ([
            "selection": "Simple Square Stone Tower 2",
            "materials": selectedMaterials + ([])
        ]),
        "trebuchet platform": ([
            "selection": "Trebuchet Platform",
            "materials": selectedMaterials + ([])
        ]),
        "stone battlement": ([
            "selection": "Simple Stone Battlement",
            "materials": selectedMaterials + ([])
        ])
    ]);

    foreach (string workerType in ({ "carpenter", "engineer" }))
    {
        int additionalWorkers = workerType == "carpenter" ? 2 : 3;
        if (!mappingp(draft["assigned workers"][workerType]))
        {
            draft["assigned workers"][workerType] = ([]);
        }
        for (int index = 0; index < additionalWorkers; index++)
        {
            mapping workerData = getService("domain")->getRandomHenchman(
                workerType, "apprentice", 1, 100);
            object worker = Player.addHenchman("argalach castle",
                workerData);
            DraftWorkers += ({ worker });
            draft["assigned workers"][workerType][
                sprintf("%s extra %d", workerType, index)] = ([
                    "object": worker,
                    "benefits": ([
                        "description": "",
                        "duration": 10
                    ]),
                    "level": "low end worker"
                ]);
        }
    }

    object pine = clone_object(
        "/lib/instances/items/materials/wood/pine.c");
    pine->set("quantity", 100);
    move_object(pine, Player);
    DraftMaterials += ({ pine });

    object iron = clone_object(
        "/lib/instances/items/materials/metal/iron.c");
    iron->set("quantity", 30);
    move_object(iron, Player);
    DraftMaterials += ({ iron });

    object linen = clone_object(
        "/lib/instances/items/materials/textile/linen.c");
    linen->set("quantity", 10);
    move_object(linen, Player);
    DraftMaterials += ({ linen });

    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);
    DraftSelector->initiateSelector(Player);
    command("6", Player);

    mapping project = Player->getPendingDomainProjects(
        "argalach castle")["northwest castle tower"];
    ExpectTrue(mappingp(project));
    ExpectEq("Trebuchet Platform",
        project["selected sections"]["trebuchet platform"]["selection"]);
    ExpectTrue(Player.makeDomainProjectDueForTest("argalach castle",
        "northwest castle tower"));

    mapping upgrades = Player->getDomainUpgrades("argalach castle");
    mapping roster = Player->getDomainUnitRosterForService(
        "argalach castle");
    mapping providerGrants = roster["provider grants"];
    int fixedPlatformRegistered = 0;
    int mobileTrebuchetCreated = 0;

    ExpectEq("trebuchet northwest castle tower",
        upgrades["northwest castle tower"]["name"]);
    ExpectEq("fixed", getService("domain")
        ->getFixedEmplacementBlueprint("Trebuchet Platform")["type"]);
    foreach (string constructionId, mapping provider in providerGrants)
    {
        if (provider["blueprint"] == "Trebuchet Platform")
        {
            fixedPlatformRegistered = 1;
            ExpectEq("northwest castle tower", provider["section"]);
            ExpectEq("argalach castle", provider["holding"]);
        }
    }
    foreach (string unitId, mapping unit in roster["units"])
    {
        if (unit["troop type"] == "trebuchet" ||
            (mappingp(unit["home provider"]) &&
                unit["home provider"]["blueprint"] == "Trebuchet Platform"))
        {
            mobileTrebuchetCreated = 1;
        }
    }
    ExpectTrue(fixedPlatformRegistered);
    ExpectFalse(mobileTrebuchetCreated);
}

/////////////////////////////////////////////////////////////////////////////
void PendingConstructionSurvivesDomainsSnapshotAndRestore()
{
    mapping draft = completeBuildDraft();
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(draft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    command("5", Player);

    mapping pending = Player.getPendingDomainProjects("argalach castle");
    mapping snapshot = Player.snapshotDomainsForTest();
    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer.restoreDomainsForTest(snapshot);

    ExpectEq(pending,
        RestoredPlayer.getPendingDomainProjects("argalach castle"));
    pending["keep"]["construction completion"] = 0;
    ExpectTrue(Player.getPendingDomainProjects("argalach castle")
        ["keep"]["construction completion"] > time());
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDueConstructionCompletesOnRestoreAndReplaysOnce()
{
    ExpectTrue(startDomainUpgrade("argalach castle", "keep",
        "stone keep", completeBuildDraft()));

    mapping snapshot = Player.snapshotDomainsForTest();
    snapshot["holdings"] = snapshot["holdings"] + ([]);
    snapshot["holdings"]["argalach castle"] =
        snapshot["holdings"]["argalach castle"] + ([]);
    snapshot["holdings"]["argalach castle"]["pending projects"] =
        snapshot["holdings"]["argalach castle"]["pending projects"] + ([]);
    snapshot["holdings"]["argalach castle"]["pending projects"]["keep"] =
        snapshot["holdings"]["argalach castle"]["pending projects"]["keep"]
            + ([]);
    snapshot["holdings"]["argalach castle"]["pending projects"]["keep"]
        ["construction completion"] = time() - 1;

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer.restoreDomainsForTest(snapshot);

    mapping upgrades =
        RestoredPlayer.getDomainUpgrades("argalach castle");
    mapping roster = RestoredPlayer.getDomainUnitRoster("argalach castle");
    ExpectEq("stone keep", upgrades["keep"]["name"]);
    ExpectEq(([]),
        RestoredPlayer.getPendingDomainProjects("argalach castle"));
    ExpectEq(1,
        RestoredPlayer.getDomainTopologyRevision("argalach castle"));
    ExpectTrue(sizeof(roster) > 0);

    snapshot = RestoredPlayer.snapshotDomainsForTest();
    destruct(RestoredPlayer);
    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer.restoreDomainsForTest(snapshot);

    ExpectEq("stone keep",
        RestoredPlayer.getDomainUpgrades("argalach castle")["keep"]["name"]);
    ExpectEq(([]),
        RestoredPlayer.getPendingDomainProjects("argalach castle"));
    ExpectEq(1,
        RestoredPlayer.getDomainTopologyRevision("argalach castle"));
    ExpectEq(sizeof(roster),
        sizeof(RestoredPlayer.getDomainUnitRoster("argalach castle")));
}

/////////////////////////////////////////////////////////////////////////////
void BuildConfirmationRejectsStaleDraft()
{
    mapping completeDraft = completeBuildDraft();
    DraftSelector = clone_object(
        "/lib/modules/domains/buildComponentSelector.c");
    DraftSelector->setLocation("argalach castle");
    DraftSelector->setConstructionData(completeDraft);
    move_object(DraftSelector, Player);

    DraftSelector->initiateSelector(Player);
    destruct(DraftMaterials[0]);
    DraftMaterials[0] = 0;
    command("5", Player);

    ExpectFalse(member(Player->getDomainUpgrades("argalach castle"), "keep"));
    ExpectTrue(sizeof(regexp(({ implode(Player->caughtMessages(), "") }),
        "Construction could not be started")) > 0);
}

/////////////////////////////////////////////////////////////////////////////
void AbortingWorkerDraftDoesNotHireTemporaryWorker()
{
    Player->Money(100000);
    object workerSelector =
        clone_object("/lib/modules/domains/workerSelector.c");
    workerSelector->setLocation("argalach castle");
    workerSelector->setWorkerType("stonemason");
    workerSelector->setQuantityNeeded(1);
    workerSelector->setDuration(10);
    move_object(workerSelector, Player);

    workerSelector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(1, sizeof(workerSelector->Selections()));
    ExpectEq(0, sizeof(Player->getHenchmen("stonemason")));
    command("exit", Player);

    ExpectEq(0, sizeof(Player->getHenchmen("stonemason")));
    destruct(workerSelector);
}
