Items = {
	iron_sword = 
	{
		name = "Iron Sword",
		tag = "weapon",
		icon = "iron-sword",
		bonuses = {attack = 2},
		weapon = 
			{ 
				min_damage = 30,
				max_damage = 70,
				projectile_texture = "iron-sword-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 3.5,
				shot_sound = "sword-swing",
				pellet_count = 1,
				spread_degrees = 0
			},
		bag = "common",
	},

	desert_sword = 
	{
		name = "Forest Sword",
		tag = "weapon",
		icon = "desert-sword",
		bonuses = {attack = 5},
		weapon = 
			{ 
				min_damage = 40,
				max_damage = 80,
				projectile_texture = "desert-sword-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 5.5,
				shot_sound = "sword-swing",
				pellet_count = 1,
				spread_degrees = 0
			},
		bag = "common",
	},

	cactus_sword = 
	{
		name = "Cactus Sword",
		tag = "weapon",
		icon = "cactus-sword",
		bonuses = {vitality = 10},
		weapon = 
			{ 
				min_damage = 50,
				max_damage = 100,
				projectile_texture = "cactus-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 5.5,
				shot_sound = "sword-swing",
				pellet_count = 1,
				spread_degrees = 0
			},
		bag = "cactus",
	},

	widly = 
	{
		name = "Widly",
		tag = "weapon",
		icon = "widly",
		bonuses = {speed = 10},
		weapon = 
			{ 
				min_damage = 150,
				max_damage = 180,
				projectile_texture = "widly-bullet",
                projectile_speed = 300,
				shots_per_second = 2.0,
				range_tiles = 7.5,
				shot_sound = "sword-swing",
				pellet_count = 1,
				spread_degrees = 0
			},
		bag = "legendary",
	},

	catsino_sword = 
	{
		name = "Gambling Sword",
		tag = "weapon",
		icon = "catsino-sword",
		bonuses = {attack = 10},
		weapon = 
			{ 
				min_damage = 1,
				max_damage = 300,
				projectile_texture = "catsino-sword-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 5.5,
				shot_sound = "sword-swing",
				pellet_count = 1,
				spread_degrees = 0
			},
		bag = "legendary",
	},

	taiga_sword = 
	{
		name = "Taiga Sword",
		tag = "weapon",
		icon = "taiga-sword",
		bonuses = {defense = 5},
		weapon = 
			{ 
				min_damage = 40,
				max_damage = 80,
				projectile_texture = "taiga-sword-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 5.5,
				shot_sound = "sword-swing",
				pellet_count = 2,
				spread_degrees = 10.0
			},
		bag = "uncommon",
	},

	sawanna_sword = 
	{
		name = "Swamp Sword",
		tag = "weapon",
		icon = "sawanna-sword",
		bonuses = {vitality = 6},
		weapon = 
			{ 
				min_damage = 40,
				max_damage = 110,
				projectile_texture = "sawanna-sword-bullet",
                projectile_speed = 500,
				shots_per_second = 2.0,
				range_tiles = 5.5,
				shot_sound = "sword-swing",
				pellet_count = 3,
				spread_degrees = 12.0
			},
		bag = "epic",
	},

	golden_ring = 
	{ 
		name = "Golden Ring",
		tag = "ring",
		icon = "golden-ring",
        bonuses = { defense = 20 } ,
		bag = "legendary"
	},

	shield_of_war = 
	{ 
		name = "Shield Of War",
		tag = "special_ability",
        icon = "black-shield",
		bonuses = { defense = 15, attack = 10 },
		bag = "legendary",
		ability = "cone_shot",
		ability_stats = 
		{
			mana_cost = 100,
			shot_count = 5,
			shot_speed = 400,
			cooldown_seconds = 1,
			min_damage = 150,
			max_damage = 200,
			range_tiles = 2,
			texture = "black-shield-shot",
			cast_sound = ""
		}	
	},

	radial_spell = 
	{
		name = "Spell of pain",
		tag = "special_ability",
        icon = "radial-spell",
		bonuses = { wisdom = 30 },
		bag = "legendary",
		ability = "radial_burst",
		ability_stats = 
		{
			mana_cost = 100,
			shot_count = 30,
			shot_speed = 200,
			min_damage = 40,
			max_damage = 50,
			texture = "radial-spell-bullet",
			cast_sound = ""
		}
	},

	mefedron_ability = 
	{
		name = "Chudy Twarog (mefedron z targowka)",
		tag = "special_ability",
        icon = "mefedron",
		bonuses = { defense = 20, attack = 40 },
		bag = "mefedron",
		ability = "kryska",
		ability_stats = 
		{
			buff_seconds = 6,
			buff = 
			{ 
				dexterity = 80,
				speed = 50
			},
			cast_sound = "kryska-sound"
		}
	},

	taco_ability = 
	{
		name = "Taco",
		tag = "special_ability",
        icon = "taco",
		bonuses = { defense = 10, attack = 30 },
		bag = "legendary",
		ability = "kryska",
		ability_stats = 
		{
			mana_cost = 400,
			buff_seconds = 6,
			cooldown_seconds = 15.0,
			buff = 
			{ 
				vitality = 2000,
				speed = 50
			},
			cast_sound = "taco-eat"
		}
	},

	desert_shield = 
	{ 
		name = "Forest Shield",
		tag = "special_ability",
        icon = "desert-shield",
		bonuses = { speed = 10},
		bag = "common",
		ability = "cone_shot",
		ability_stats = 
		{
			mana_cost = 100,
			shot_count = 2,
			shot_speed = 400,
			cooldown_seconds = 1,
			min_damage = 60,
			max_damage = 80,
			range_tiles = 3,
			texture = "desert-shield-shot"
		}	
	},

	taiga_shield = 
	{ 
		name = "Taiga Shield",
		tag = "special_ability",
        icon = "taiga-shield",
		bonuses = { dexterity = 10},
		bag = "uncommon",
		ability = "cone_shot",
		ability_stats = 
		{
			mana_cost = 100,
			shot_count = 3,
			shot_speed = 400,
			cooldown_seconds = 1,
			min_damage = 90,
			max_damage = 120,
			range_tiles = 3,
			texture = "taiga-shield-shot"
		}	
	},

	sawanna_shield = 
	{ 
		name = "Swamp Shield",
		tag = "special_ability",
        icon = "sawanna-shield",
		bonuses = { wisdom = 5, vitality = 5},
		bag = "epic",
		ability = "cone_shot",
		ability_stats = 
		{
			mana_cost = 100,
			shot_count = 4,
			shot_speed = 400,
			cooldown_seconds = 1,
			min_damage = 110,
			max_damage = 140,
			range_tiles = 3,
			texture = "desert-shield-shot"
		}	
	},


	black_helm = 
	{ 
		name = "Black Helm",
		tag = "helm",
		icon = "black-helm",
        bonuses = { dexterity = 40 },
		bag = "legendary"
	},

	desert_helm = 
	{ 
		name = "Forest Helm",
		tag = "helm",
		icon = "desert-helm",
        bonuses = { dexterity = 5, defense = 3 },
		bag = "common"
	},

	cactus_helm = 
	{ 
		name = "Cactus Helm",
		tag = "helm",
		icon = "cactus-helm",
        bonuses = { vitality = 8, defense = 4 },
		bag = "cactus"
	},

	taco_helm = 
	{ 
		name = "Taco hat",
		tag = "helm",
		icon = "taco-helm",
        bonuses = { vitality = 25},
		bag = "legendary"
	},

	taiga_helm = 
	{ 
		name = "Taiga Helm",
		tag = "helm",
		icon = "taiga-helm",
        bonuses = { dexterity = 8, defense = 6 },
		bag = "uncommon"
	},

	sawanna_helm = 
	{ 
		name = "Swamp Helm",
		tag = "helm",
		icon = "sawanna-helm",
        bonuses = { dexterity = 10, defense = 8, vitality = 10 },
		bag = "epic"
	},

	black_chest = 
	{ 
		name = "Black Chest",
		tag = "chest",
		icon = "black-chest",
        bonuses = { defense = 60 },
		bag = "legendary"
	},

	desert_chest = 
	{ 
		name = "Forest Chest",
		tag = "chest",
		icon = "desert-chest",
        bonuses = { defense = 5 },
		bag = "common"
	},

	cactus_chest = 
	{ 
		name = "Cactus Chest",
		tag = "chest",
		icon = "cactus-chest",
        bonuses = { vitality = 15 },
		bag = "cactus"
	},

	taiga_chest = 
	{ 
		name = "Taiga Chest",
		tag = "chest",
		icon = "taiga-chest",
        bonuses = { defense = 10 },
		bag = "uncommon"
	},

	sawanna_chest = 
	{ 
		name = "Swamp Chest",
		tag = "chest",
		icon = "sawanna-chest",
        bonuses = { defense = 20 },
		bag = "epic"
	},

	black_legs = 
	{ 
		name = "Black Legs",
		tag = "legs",
		icon = "black-legs",
        bonuses = { vitality = 40, speed = 5 },
		bag = "legendary"
	},

	desert_legs = 
	{ 
		name = "Forest Legs",
		tag = "legs",
		icon = "desert-legs",
        bonuses = { dexterity = 2, speed = 2 },
		bag = "common"
	},

	cactus_legs = 
	{ 
		name = "Cactus Legs",
		tag = "legs",
		icon = "cactus-legs",
        bonuses = { dexterity = 3, speed = 3 },
		bag = "cactus"
	},

	taiga_legs = 
	{ 
		name = "Taiga Legs",
		tag = "legs",
		icon = "taiga-legs",
        bonuses = { dexterity = 4, speed = 4 },
		bag = "uncommon"
	},

	sawanna_legs = 
	{ 
		name = "Swamp Legs",
		tag = "legs",
		icon = "sawanna-legs",
        bonuses = { dexterity = 10, speed = 10 },
		bag = "epic"
	},

	black_boots = 
	{ 
		name = "Black Boots",
		tag = "feet",
		icon = "black-boots",
        bonuses = { wisdom = 10, speed = 25 },
		bag = "legendary"
	},

	desert_boots = 
	{ 
		name = "Forest Boots",
		tag = "feet",
		icon = "desert-boots",
        bonuses = { wisdom = 2, speed = 2 },
		bag = "common"
	},

	cactus_boots = 
	{ 
		name = "Cactus Boots",
		tag = "feet",
		icon = "cactus-boots",
        bonuses = { wisdom = 4, dexterity = 4 },
		bag = "cactus"
	},

	taiga_boots = 
	{ 
		name = "Taiga Boots",
		tag = "feet",
		icon = "taiga-boots",
        bonuses = { wisdom = 6, speed = 4 },
		bag = "uncommon"
	},

	sawanna_boots = 
	{ 
		name = "Swamp Boots",
		tag = "feet",
		icon = "sawanna-boots",
        bonuses = { wisdom = 10, speed = 6 },
		bag = "epic"
	},
	
	golden_amulet = 
	{ 
		name = "Golden Amulet",
		tag = "amulet",
		icon = "golden-amulet",
        bonuses = { defense = 3, vitality = 3, attack = 3, wisdom = 3, speed = 3, dexterity = 3 },
		bag = "epic"
	},

	horse_trinket = 
	{ 
		name = "Horse Trinket",
		tag = "trinket",
		icon = "horse-trinket",
        bonuses = { defense = 5, vitality = 5, attack = 5, wisdom = 5, speed = 5, dexterity = 5 },
		bag = "legendary"
	},

}
