LootBags = {
    common    = { texture = "common-loot-bag",     rank = 1, lifetime_seconds = 30, drop_sound = "bag-drop" },
    cactus    = { texture = "cactus-loot-bag",     rank = 2, lifetime_seconds = 35, drop_sound = "bag-drop" },
    uncommon    = { texture = "uncommon-loot-bag",     rank = 3, lifetime_seconds = 40, drop_sound = "bag-drop" },
    epic      = { texture = "epic-loot-bag",    rank = 4, lifetime_seconds = 45, drop_sound = "bag-drop" },
    legendary = { texture = "legendary-gift", rank = 5, lifetime_seconds = 60, drop_sound = "bag-drop",
                  announce_image = "legendary-loot-banner", announce_seconds = 4, announce_scale = 8,
                  announce_sound = "legendary-aura" },
    mefedron  = { texture = "mefedron", rank = 6, lifetime_seconds = 200, drop_sound = "bag-drop",
                  announce_image = "mefedron-banner", announce_seconds = 4, announce_scale = 8,
                  announce_sound = "legendary-aura" },
    
}

LootTables = {
    goblin_boss = {
        { item = "golden_ring", chance = 0.15 },
        { item = "black_chest", chance = 0.15 },
        { item = "black_legs", chance = 0.15 },
        { item = "black_boots", chance = 0.15 },
        { item = "black_helm", chance = 0.15 },
        { item = "golden_amulet", chance = 0.15 },
        { item = "shield_of_war", chance = 0.15 },
        { item = "radial_spell", chance = 0.15 },
        { item = "horse_trinket", chance = 0.15 }
    },

    desert_goblin = {
        { item = "desert_sword", chance = 0.05 },
        { item = "desert_chest", chance = 0.05 },
        { item = "desert_legs", chance = 0.05 },
        { item = "desert_boots", chance = 0.05 },
        { item = "desert_helm", chance = 0.05 },
        { item = "desert_shield", chance = 0.05 },
        { item = "golden_amulet", chance = 0.005 },
        { item = "horse_trinket", chance = 0.005 }
    },

    cactus = {
        { item = "cactus_sword", chance = 0.05 },
        { item = "cactus_chest", chance = 0.05 },
        { item = "cactus_legs", chance = 0.05 },
        { item = "cactus_boots", chance = 0.05 },
        { item = "cactus_helm", chance = 0.05 }
    },

    taiga_goblin = {
        { item = "taiga_sword", chance = 0.05 },
        { item = "taiga_chest", chance = 0.05 },
        { item = "taiga_legs", chance = 0.05 },
        { item = "taiga_boots", chance = 0.05 },
        { item = "taiga_helm", chance = 0.05 },
        { item = "taiga_shield", chance = 0.05 },
        { item = "golden_amulet", chance = 0.01 },
        { item = "horse_trinket", chance = 0.01 }
    },

    sawanna_goblin = {
        { item = "sawanna_sword", chance = 0.05 },
        { item = "sawanna_chest", chance = 0.05 },
        { item = "sawanna_legs", chance = 0.05 },
        { item = "sawanna_boots", chance = 0.05 },
        { item = "sawanna_helm", chance = 0.05 },
        { item = "sawanna_shield", chance = 0.05 },
        { item = "golden_amulet", chance = 0.02 },
        { item = "horse_trinket", chance = 0.02 }
    },

    catsino_table = {
        { item = "catsino_sword", chance = 1.00 }
    },

    chudy_table = {
        { item = "mefedron_ability", chance = 1.00 }
    },

    redneck_table = {
        { item = "widly", chance = 1.00 }
    },

    cactus_boss_table = {
        { item = "taco_helm", chance = 1.00 },
        { item = "taco_ability", chance = 1.00 }
    },
}

LootSettings = { pickup_range_tiles = 2, default_bag = "common", blink_seconds = 5, bag_scale = 6, player_drop_bag = "common" }